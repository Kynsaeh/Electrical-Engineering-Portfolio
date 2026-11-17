// X27 SPI test: bench only.
// ESP32 -> DRV8908-Q1EVM header J8 (the EVM's MSP430 held in reset) -> X27 stepper on OUT1-OUT4.
// Register facts from TI SLVSEC9C. Step table and direction from the COM7 bench runs, 2026-11-17.
//
// On boot it only checks the SPI link; nothing moves. Everything else is a serial command
// (type ? for the list). Every command that moves the motor ends with all outputs off.

#include <Arduino.h>
#include <SPI.h>
#include <math.h>
#include "driver/gpio.h"

// ---------- Pins: classic ESP32, VSPI ----------
constexpr int PIN_NSCS   = 5;   // J8.3 nSCS
constexpr int PIN_SCLK   = 18;  // J8.4 SCLK
constexpr int PIN_SDI    = 23;  // J8.5 SDI (ESP32 MOSI)
constexpr int PIN_SDO    = 19;  // J8.6 SDO (ESP32 MISO)
constexpr int PIN_NSLEEP = 27;  // J8.7 nSLEEP
constexpr int PIN_NFAULT = 26;  // J8.8 nFAULT: open drain, R16 10 k pull-up to 3.3 V on the EVM

// ---------- DRV8908-Q1 (SLVSEC9C) ----------
constexpr uint8_t REG_IC_STAT     = 0x00;
constexpr uint8_t REG_CONFIG_CTRL = 0x07;  // bits 6-4 IC_ID, bit 0 CLR_FLT (self-clearing)
constexpr uint8_t REG_OP_CTRL_1   = 0x08;  // HB1-HB4 high- and low-side enables
constexpr uint8_t REG_OLD_CTRL_1  = 0x1F;  // open-load detection disable bits
constexpr uint8_t CLR_FLT         = 0x01;
constexpr uint8_t OLD_OFF_HB1_4   = 0x0F;  // X27 coils sit at 0 mA in some states: OLD would trip
constexpr uint8_t IC_ID_DRV8908   = 0b010;
constexpr uint8_t IC_STAT_FAULTS  = 0x7E;  // register 00h: OTSD OTW OLD OCP UVLO OVP
// Status byte at the top of every SDO reply (Table 14): 1 1 OT OLD OCP UVLO OVP NPOR
constexpr uint8_t FRAME_FIXED     = 0xC0;
constexpr uint8_t FRAME_FAULTS    = 0x3E;

// 1 MHz suits jumper wires; the chip allows 5 MHz. Mode 1: the chip samples SDI on the falling edge.
SPISettings spiSettings(1000000, MSBFIRST, SPI_MODE1);

// ---------- X27 ----------
// One state = 1/3 deg at the shaft (6 states per 2 deg electrical period, 1:180 gear).
// A rising index turns the shaft counter-clockwise (owner observed, 2026-11-17).
constexpr uint8_t STATES[6]     = {0x66, 0x56, 0x95, 0x99, 0x59, 0x65};
constexpr int     STATES_PER_DEG = 3;
constexpr float   DEG_PER_STATE  = 1.0f / STATES_PER_DEG;
constexpr int     CW = +1, CCW = -1;

constexpr float ZERO_SPEED       = 100;   // deg/s into the stop (Juken zeroing: 150)
constexpr float ZERO_TRAVEL      = 320;   // deg, more than the full travel
constexpr float BACK_OFF         = 5;     // deg off the stop after zeroing (Juken: 5)
constexpr float MAX_FROM_STOP    = 300;   // deg; this clone's far stop is under ~306 (2026-11-17)
constexpr float START_STOP_SPEED = 200;   // deg/s, under Juken's 250
constexpr float SPEED_LIMIT      = 600;   // deg/s, Juken's maximum with acceleration
constexpr uint32_t DWELL_MS      = 200;   // pause at each end of a sweep

int  stateIdx  = 0;      // index into STATES of the state last written
long pos       = 0;      // states clockwise of the counter-clockwise stop
bool posKnown  = false;
bool awake     = false;  // nSLEEP high
bool ready     = false;  // faults cleared and OLD off since the last wake
bool energised = false;  // OP_CTRL_1 holds a step state

// Per-move bookkeeping, printed after each command.
uint32_t frames = 0, badFrames = 0, maxLateUs = 0;
uint8_t  faultStatus = 0;

// ---------- SPI ----------
uint16_t spiFrame(uint16_t word) {
  SPI.beginTransaction(spiSettings);
  digitalWrite(PIN_NSCS, LOW);
  uint16_t reply = SPI.transfer16(word);
  digitalWrite(PIN_NSCS, HIGH);
  SPI.endTransaction();
  return reply;
}

// Read: bit 14 set. The register value is the low byte of the reply.
uint16_t readReg(uint8_t addr) { return spiFrame(0x4000 | (uint16_t(addr & 0x3F) << 8)); }

// Write: the low byte of the reply is the register's value before this write.
uint16_t writeReg(uint8_t addr, uint8_t data) { return spiFrame((uint16_t(addr & 0x3F) << 8) | data); }

const char* nFaultText() { return digitalRead(PIN_NFAULT) ? "high (no fault)" : "LOW (FAULT)"; }

void printIcStat(uint8_t v) {
  Serial.printf("0x%02X", v);
  if (v & 0x40) Serial.print(" OTSD");
  if (v & 0x20) Serial.print(" OTW");
  if (v & 0x10) Serial.print(" OLD");
  if (v & 0x08) Serial.print(" OCP");
  if (v & 0x04) Serial.print(" UVLO");
  if (v & 0x02) Serial.print(" OVP");
  Serial.print((v & 0x01) ? " (NPOR=1" : " (NPOR=0: woke from reset, not cleared yet");
  Serial.print((v & IC_STAT_FAULTS) ? ", FAULT LATCHED)" : ", no faults latched)");
}

// ---------- Chip control ----------
void wake() {
  digitalWrite(PIN_NSLEEP, HIGH);
  delay(1);  // tWAKE is 200 us max
  awake = true;
  ready = energised = false;  // treat every wake as a cold start
}

void sleepChip() {
  if (awake) writeReg(REG_OP_CTRL_1, 0x00);
  digitalWrite(PIN_NSLEEP, LOW);
  awake = ready = energised = false;
}

void outputsOff() {
  if (awake) writeReg(REG_OP_CTRL_1, 0x00);
  energised = false;
}

// Milestone 1: read four registers and judge the link. Nothing moves.
bool linkCheck() {
  if (!awake) wake();
  uint16_t ic  = readReg(REG_IC_STAT);
  uint16_t cfg = readReg(REG_CONFIG_CTRL);
  uint16_t op  = readReg(REG_OP_CTRL_1);
  uint16_t old = readReg(REG_OLD_CTRL_1);
  Serial.printf("  IC_STAT     (00h): reply 0x%04X -> ", ic);  printIcStat(ic & 0xFF); Serial.println();
  Serial.printf("  CONFIG_CTRL (07h): reply 0x%04X -> IC_ID %u\n", cfg, (cfg >> 4) & 0x07);
  Serial.printf("  OP_CTRL_1   (08h): reply 0x%04X -> 0x%02X\n", op, op & 0xFF);
  Serial.printf("  OLD_CTRL_1  (1Fh): reply 0x%04X -> 0x%02X\n", old, old & 0xFF);
  Serial.printf("  nFAULT pin: %s\n", nFaultText());

  uint16_t r[4] = {ic, cfg, op, old};
  bool allOnes = true, allZeros = true, framesOk = true;
  for (uint16_t x : r) {
    allOnes  &= (x == 0xFFFF);
    allZeros &= (x == 0x0000);
    framesOk &= (((x >> 8) & FRAME_FIXED) == FRAME_FIXED);
  }
  uint8_t id = (cfg >> 4) & 0x07;
  if (allOnes) {
    Serial.println("  FAIL: every reply is 0xFFFF, so SDO never drives. Check VM is on, and J8.6 SDO->GPIO19,");
    Serial.println("        J8.3 nSCS->GPIO5, J8.4 SCLK->GPIO18, J8.7 nSLEEP->GPIO27, J8.1 GND->GND.");
  } else if (allZeros) {
    Serial.println("  FAIL: every reply is 0x0000. Something holds SDO low. Is the MSP430 held in reset");
    Serial.println("        (jumper J12.2 to J12.1, STATUS LED stopped)?");
  } else if (!framesOk) {
    Serial.println("  FAIL: a status byte's top two bits aren't 11, so frames are garbled.");
    Serial.println("        Check J8.4 SCLK->GPIO18 and J8.5 SDI->GPIO23, and keep the jumpers short.");
  } else if (id != IC_ID_DRV8908) {
    Serial.printf("  FAIL: IC_ID is %u, not 2 (DRV8908). 0 would mean a DRV8912 (same EVM board).\n", id);
  } else {
    Serial.println("  PASS: SPI link works, and the chip reports IC_ID 2 = DRV8908-Q1.");
    return true;
  }
  return false;
}

// Milestone 2 setup: clear faults and switch open-load detection off on HB1-HB4.
bool prepare() {
  if (!awake) wake();
  writeReg(REG_CONFIG_CTRL, CLR_FLT);
  writeReg(REG_OLD_CTRL_1, OLD_OFF_HB1_4);
  uint8_t old = readReg(REG_OLD_CTRL_1) & 0xFF;
  uint8_t ic  = readReg(REG_IC_STAT) & 0xFF;
  Serial.printf("  CLR_FLT sent, OLD_CTRL_1 read back 0x%02X, IC_STAT ", old);
  printIcStat(ic);
  Serial.printf(", nFAULT %s\n", nFaultText());
  ready = (old == OLD_OFF_HB1_4) && !(ic & IC_STAT_FAULTS);
  if (!ready) Serial.println("  FAIL: chip not ready (OLD_CTRL_1 didn't stick, or a fault is latched).");
  return ready;
}

void printResetHint() {
  Serial.println("  The DRV8908 reset itself (NPOR=0): its registers are back to defaults, so open-load");
  Serial.println("  detection is on again and the coils are off. nSLEEP or its 3.3 V dropped for a moment.");
  Serial.println("  Check: STATUS LED still off (reset jumper), D27->J8.7 lead, ESP32 seated, J7 supply leads.");
}

bool energise() {
  // A chip reset since the last command would leave OLD on: catch it before stepping.
  if (ready && !(readReg(REG_IC_STAT) & 0x01)) {
    Serial.println("  REFUSED:");
    printResetHint();
    ready = energised = false;
    posKnown = false;
    prepare();
    Serial.println("  Faults cleared and OLD set off again. Fix the cause, then send the command again.");
    return false;
  }
  if (!ready && !prepare()) return false;
  if (!energised) {
    writeReg(REG_OP_CTRL_1, STATES[stateIdx]);
    energised = true;
    delay(50);  // let the rotor settle on this state before stepping
  }
  return true;
}

// ---------- Motion ----------
enum class MoveResult { Done, Aborted, Fault, ChipReset, Mismatch };

// n states in one direction. Trapezoid: start and stop at START_STOP_SPEED (or vMax if lower),
// accelerate at accel deg/s^2 up to vMax. accel = 0 runs at vMax throughout.
// Each write's reply is checked: valid status byte, and the old value must be the previous state.
MoveResult move(long n, int dir, float vMax, float accel) {
  float v0 = fminf(START_STOP_SPEED, vMax);
  uint32_t t = micros();
  for (long k = 0; k < n; k++) {
    float v = vMax;
    if (accel > 0) {
      float up   = sqrtf(v0 * v0 + 2 * accel * (k * DEG_PER_STATE));
      float down = sqrtf(v0 * v0 + 2 * accel * ((n - 1 - k) * DEG_PER_STATE));
      v = fminf(vMax, fminf(up, down));
    }
    t += (uint32_t)(1e6f * DEG_PER_STATE / v);
    while ((int32_t)(micros() - t) < 0) { }
    uint32_t late = micros() - t;
    if (late > maxLateUs) maxLateUs = late;

    uint8_t prev = STATES[stateIdx];
    stateIdx = (dir == CW) ? (stateIdx + 5) % 6 : (stateIdx + 1) % 6;
    uint16_t reply = writeReg(REG_OP_CTRL_1, STATES[stateIdx]);
    pos += dir;
    frames++;

    uint8_t st = reply >> 8;
    bool frameOk = (st & FRAME_FIXED) == FRAME_FIXED;
    if (!frameOk) {
      badFrames++;  // garbled reply: count it, the next step's reply checks this write
    } else {
      faultStatus = st;
      if (!(st & 0x01))         return MoveResult::ChipReset;  // NPOR=0: registers lost
      if (st & FRAME_FAULTS)    return MoveResult::Fault;
      if ((reply & 0xFF) != prev) { badFrames++; return MoveResult::Mismatch; }
    }
    if (Serial.available()) return MoveResult::Aborted;
  }
  return MoveResult::Done;
}

void resetStats() { frames = badFrames = maxLateUs = 0; faultStatus = 0; }

void printStats() {
  Serial.printf("  SPI writes: %lu, bad replies: %lu. Worst step timing: %lu us late.\n",
                (unsigned long)frames, (unsigned long)badFrames, (unsigned long)maxLateUs);
}

// Any stop that isn't Done: outputs off, position lost.
void stopped(MoveResult r) {
  outputsOff();
  posKnown = false;
  if (r == MoveResult::Aborted) {
    while (Serial.available()) Serial.read();
    Serial.println("  STOPPED by a key press. Outputs off. Position lost: zero again with z.");
  } else if (r == MoveResult::ChipReset) {
    ready = false;
    Serial.printf("  STOPPED mid-move: reply status byte 0x%02X has NPOR=0.\n", faultStatus);
    printResetHint();
    Serial.printf("  Outputs off, nFAULT %s. Position lost. h clears faults and sets OLD off again.\n", nFaultText());
  } else if (r == MoveResult::Mismatch) {
    Serial.println("  STOPPED: OP_CTRL_1 didn't hold the last state written (SPI write lost or chip reset).");
    Serial.printf("  Outputs off, nFAULT %s. Position lost. r reads the registers; h sets up again.\n", nFaultText());
  } else {
    Serial.printf("  STOPPED: fault in the reply status byte 0x%02X (OT 20, OLD 10, OCP 08, UVLO 04, OVP 02).\n",
                  faultStatus);
    Serial.printf("  Outputs off, nFAULT %s. Read registers with r; h clears faults.\n", nFaultText());
  }
  printStats();
}

// ---------- Commands ----------
void cmdHold() {
  if (!prepare()) return;
  energised = false;
  energise();
  uint8_t ic = readReg(REG_IC_STAT) & 0xFF;
  Serial.printf("  Holding OP_CTRL_1 = 0x%02X. IC_STAT ", STATES[stateIdx]);
  printIcStat(ic);
  Serial.printf(", nFAULT %s.\n  Coils are on until you send o.\n", nFaultText());
}

void cmdZero(float speed) {
  speed = constrain(speed, 10.0f, 150.0f);
  if (!energise()) return;
  resetStats();
  posKnown = false;
  Serial.printf("  Zeroing: %.0f deg counter-clockwise at %.0f deg/s. It buzzes at the stop; that's expected.\n",
                ZERO_TRAVEL, speed);
  MoveResult r = move(lroundf(ZERO_TRAVEL * STATES_PER_DEG), CCW, speed, 0);
  if (r != MoveResult::Done) { stopped(r); return; }
  pos = 0;
  delay(DWELL_MS);
  r = move(lroundf(BACK_OFF * STATES_PER_DEG), CW, speed, 0);
  if (r != MoveResult::Done) { stopped(r); return; }
  posKnown = true;
  delay(DWELL_MS);
  outputsOff();
  Serial.printf("  Zeroed: %.1f deg clockwise of the stop. Outputs off.\n", pos * DEG_PER_STATE);
  Serial.println("  Mark where the flag sits now. Every sweep should bring it back to this mark.");
  Serial.printf("  nFAULT %s.\n", nFaultText());
  printStats();
}

void cmdSweep(float angle, float speed, int count, float accel) {
  if (!posKnown) { Serial.println("  Zero first: z"); return; }
  speed = constrain(speed, 10.0f, SPEED_LIMIT);
  accel = constrain(accel, 0.0f, 50000.0f);
  count = constrain(count, 1, 50);
  float room = MAX_FROM_STOP - pos * DEG_PER_STATE;
  if (angle > room) {
    Serial.printf("  %.0f deg would pass %.0f deg from the stop; cut to %.0f deg.\n", angle, MAX_FROM_STOP, room);
    angle = room;
  }
  if (angle < 1) { Serial.println("  Angle too small."); return; }
  if (!energise()) return;
  resetStats();
  long n = lroundf(angle * STATES_PER_DEG);
  Serial.printf("  Sweeping %d x %.0f deg clockwise and back: peak %.0f deg/s, start/stop %.0f deg/s, accel %.0f deg/s^2.\n",
                count, n * DEG_PER_STATE, speed, fminf(START_STOP_SPEED, speed), accel);
  Serial.println("  Any key stops it.");
  for (int i = 1; i <= count; i++) {
    uint32_t t0 = micros();
    MoveResult r = move(n, CW, speed, accel);
    uint32_t tOut = micros() - t0;
    if (r != MoveResult::Done) { stopped(r); return; }
    delay(DWELL_MS);
    t0 = micros();
    r = move(n, CCW, speed, accel);
    uint32_t tBack = micros() - t0;
    if (r != MoveResult::Done) { stopped(r); return; }
    bool faultPin = !digitalRead(PIN_NFAULT);
    Serial.printf("  Sweep %d/%d: out %.0f ms, back %.0f ms (average %.0f deg/s), nFAULT %s\n", i, count,
                  tOut / 1000.0f, tBack / 1000.0f, 2 * n * DEG_PER_STATE / ((tOut + tBack) / 1e6f), nFaultText());
    if (faultPin) {
      outputsOff();
      posKnown = false;
      Serial.print("  STOPPED: nFAULT went LOW. Outputs off. IC_STAT ");
      printIcStat(readReg(REG_IC_STAT) & 0xFF);
      Serial.println();
      printStats();
      return;
    }
    delay(DWELL_MS);
  }
  outputsOff();
  uint8_t ic = readReg(REG_IC_STAT) & 0xFF;
  Serial.print("  Done. Outputs off. IC_STAT ");
  printIcStat(ic);
  Serial.println();
  printStats();
  Serial.println("  Is the flag back on the mark? Off the mark (or buzzing at either stop) = missed steps.");
}

void help() {
  Serial.println("Commands (type, then Enter):");
  Serial.println("  r                 read IC_STAT, CONFIG_CTRL, OP_CTRL_1, OLD_CTRL_1 and nFAULT");
  Serial.println("  h                 clear faults, OLD off on HB1-HB4, hold state 0x66 (coils on)");
  Serial.println("  o                 outputs off (OP_CTRL_1 = 0x00)");
  Serial.println("  z [speed]         zero into the counter-clockwise stop (default 100 deg/s), back off 5 deg");
  Serial.println("  s [deg] [speed] [count] [accel]");
  Serial.println("                    sweep clockwise and back; defaults 270 deg, 250 deg/s, 3 times,");
  Serial.println("                    3000 deg/s^2; speed capped at 600, never past 300 deg from the stop");
  Serial.println("  x                 outputs off and nSLEEP low (chip asleep)");
  Serial.println("  ?                 this list");
}

void runCommand(char* line) {
  Serial.printf("\n> %s\n", line);
  float v[4];
  int nv = 0;
  char* p = line + 1;
  while (nv < 4) {
    char* end;
    float x = strtof(p, &end);
    if (end == p) break;
    v[nv++] = x;
    p = end;
  }
  switch (tolower(line[0])) {
    case 'r': linkCheck(); break;
    case 'h': cmdHold(); break;
    case 'o': outputsOff(); Serial.println("  Outputs off."); break;
    case 'z': cmdZero(nv > 0 ? v[0] : ZERO_SPEED); break;
    case 's': cmdSweep(nv > 0 ? v[0] : 270, nv > 1 ? v[1] : 250, nv > 2 ? (int)v[2] : 3, nv > 3 ? v[3] : 3000); break;
    case 'x': sleepChip(); Serial.println("  Outputs off, chip asleep. r wakes it."); break;
    case '?': help(); break;
    default:  Serial.println("  Unknown command. ? lists them.");
  }
}

void setup() {
  pinMode(PIN_NSCS, OUTPUT);
  digitalWrite(PIN_NSCS, HIGH);
  pinMode(PIN_NSLEEP, OUTPUT);
  digitalWrite(PIN_NSLEEP, LOW);
  pinMode(PIN_NFAULT, INPUT);  // the EVM has the pull-up
  Serial.begin(115200);
  delay(500);
  SPI.begin(PIN_SCLK, PIN_SDO, PIN_SDI, -1);  // chip select is driven by hand
  gpio_set_pull_mode((gpio_num_t)PIN_SDO, GPIO_PULLUP_ONLY);  // no chip -> 0xFFFF, not noise

  Serial.println();
  Serial.println("X27 SPI test: ESP32 -> DRV8908-Q1EVM J8 -> X27 on OUT1-OUT4 (MSP430 held in reset).");
  Serial.println("Step 1, SPI link check. Nothing moves.");
  linkCheck();
  help();
}

void loop() {
  static char line[64];
  static int len = 0;
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\r' || c == '\n') {
      if (len == 0) continue;
      line[len] = '\0';
      len = 0;
      delay(20);                                // the LF after a CR arrives a moment later:
      while (Serial.available()) Serial.read();  // drop it so it can't abort a move
      runCommand(line);
    } else if (len < (int)sizeof(line) - 1) {
      line[len++] = c;
    }
  }
}
