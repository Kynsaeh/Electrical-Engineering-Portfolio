// X27 on a DRV8908-Q1, see x27.h. Register facts from TI SLVSEC9C; the step table,
// direction and speeds from the X27-SPI-Test bench runs, 2026-11-17.

#include "x27.h"
#include <SPI.h>
#include <math.h>
#include "driver/gpio.h"
#include "esp_timer.h"

namespace x27 {
namespace {

// ---------- Pins: classic ESP32, VSPI, wired to the DRV8908-Q1EVM header J8 ----------
constexpr int PIN_NSCS   = 5;   // J8.3 nSCS
constexpr int PIN_SCLK   = 18;  // J8.4 SCLK
constexpr int PIN_SDI    = 23;  // J8.5 SDI (ESP32 MOSI)
constexpr int PIN_SDO    = 19;  // J8.6 SDO (ESP32 MISO)
constexpr int PIN_NSLEEP = 27;  // J8.7 nSLEEP
constexpr int PIN_NFAULT = 26;  // J8.8 nFAULT: open drain, 10 k pull-up to 3.3 V on the EVM

// ---------- DRV8908-Q1 (SLVSEC9C) ----------
constexpr uint8_t REG_IC_STAT     = 0x00;
constexpr uint8_t REG_CONFIG_CTRL = 0x07;  // bits 6-4 IC_ID, bit 0 CLR_FLT (self-clearing)
constexpr uint8_t REG_OP_CTRL_1   = 0x08;  // HB1-HB4 high- and low-side enables
constexpr uint8_t REG_OLD_CTRL_1  = 0x1F;  // open-load detection disable bits
constexpr uint8_t CLR_FLT         = 0x01;
constexpr uint8_t OLD_OFF_HB1_4   = 0x0F;  // X27 coils sit at 0 mA in some states: OLD would trip
constexpr uint8_t IC_ID_DRV8908   = 0b010;
constexpr uint8_t IC_STAT_FAULTS  = 0x7E;  // register 00h: OTSD OTW OLD OCP UVLO OVP
// Status byte at the top of every SDO reply: 1 1 OT OLD OCP UVLO OVP NPOR
constexpr uint8_t FRAME_FIXED     = 0xC0;
constexpr uint8_t FRAME_FAULTS    = 0x3E;

// 1 MHz suits jumper wires; the chip allows 5 MHz. Mode 1: the chip samples SDI on the falling edge.
SPISettings spiSettings(1000000, MSBFIRST, SPI_MODE1);

// ---------- X27 ----------
// One state = 1/3 deg at the shaft. A rising index turns the shaft counter-clockwise.
constexpr uint8_t STATES[6]    = {0x66, 0x56, 0x95, 0x99, 0x59, 0x65};
constexpr float STATES_PER_DEG = 3;

// Positions count states clockwise of the counter-clockwise stop.
constexpr long REST          = 5 * 3;    // zero mark, 5 deg off the stop (Juken: 5)
constexpr long MAX_FROM_STOP = 300 * 3;  // the bench clone's far stop is under ~306 deg
constexpr long HOME_TRAVEL   = 320 * 3;  // more than the full travel

// Speeds in states/s, all run on the bench: homing 100 deg/s, start/stop 200 deg/s
// (under Juken's 250), peak 400 deg/s at 3000 deg/s^2 (flag back on the mark).
constexpr float HOME_SPEED = 100 * 3;
constexpr float V_START    = 200 * 3;
constexpr float V_MAX      = 400 * 3;
constexpr float ACCEL      = 3000 * 3;  // states/s^2

constexpr uint32_t SETTLE_US     = 50000;   // rotor settles on the first state before homing
constexpr uint32_t HOME_DWELL_US = 200000;  // pause at the stop before backing off
constexpr uint32_t IDLE_POLL_US  = 2000;    // standing still: look at the target this often
constexpr uint32_t RETRY_MS      = 5000;

esp_timer_handle_t timer;

// Shared between the timer task (core 0) and loop() (core 1). 32-bit aligned, so each
// read or write is atomic. loop() only touches the SPI bus while the state is Off or
// Faulted, when the timer task leaves it alone.
volatile State    state       = State::Off;
volatile long     pos         = 0;
volatile long     target      = REST;
volatile bool     homeRequest = false;
volatile bool     offRequest  = false;
volatile uint32_t writes = 0, badReplies = 0, worstLateUs = 0;
volatile uint8_t  lastStatus  = 0;
volatile uint32_t faultMs     = 0;
const char *volatile fault    = nullptr;

// Timer task only (prepare() also resets lastWritten, while the timer task is idle).
int     stateIdx    = 0;   // index into STATES of the state last written
uint8_t lastWritten = 0;   // OP_CTRL_1 as last written: the next write's reply must echo it
float   v           = 0;   // states/s for the next step, 0 when standing
int     dir         = 0;   // +1 clockwise, -1 counter-clockwise
long    homeLeft    = 0;
int64_t due         = 0;   // when this tick was meant to run (us)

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

// ---------- Chip set-up (loop side) ----------
bool linkCheck() {
  uint16_t ic  = readReg(REG_IC_STAT);
  uint16_t cfg = readReg(REG_CONFIG_CTRL);
  uint8_t  id  = (cfg >> 4) & 0x07;
  Serial.printf("X27: DRV8908 link check: IC_STAT reply 0x%04X, CONFIG_CTRL reply 0x%04X (IC_ID %u). ", ic, cfg, id);
  if (ic == 0xFFFF && cfg == 0xFFFF) {
    Serial.println("FAIL: SDO never drives. Check VM on J7 and the J8 leads (SDO->GPIO19, nSCS->GPIO5).");
  } else if (ic == 0x0000 && cfg == 0x0000) {
    Serial.println("FAIL: SDO held low. Is the EVM's MSP430 held in reset (J12.2 to J12.1)?");
  } else if (((ic >> 8) & FRAME_FIXED) != FRAME_FIXED || ((cfg >> 8) & FRAME_FIXED) != FRAME_FIXED) {
    Serial.println("FAIL: garbled frames. Check SCLK->GPIO18 and SDI->GPIO23.");
  } else if (id != IC_ID_DRV8908) {
    Serial.println("FAIL: IC_ID isn't 2 (DRV8908).");
  } else {
    Serial.println("PASS.");
    return true;
  }
  return false;
}

// Outputs off, faults cleared, open-load detection off on HB1-HB4. Only while Off or Faulted.
bool prepare() {
  writeReg(REG_OP_CTRL_1, 0x00);
  lastWritten = 0;
  writeReg(REG_CONFIG_CTRL, CLR_FLT);
  writeReg(REG_OLD_CTRL_1, OLD_OFF_HB1_4);
  uint8_t old = readReg(REG_OLD_CTRL_1) & 0xFF;
  uint8_t ic  = readReg(REG_IC_STAT) & 0xFF;
  bool ok = (old == OLD_OFF_HB1_4) && !(ic & IC_STAT_FAULTS) && (ic & 0x01);
  if (!ok) Serial.printf("X27: chip not ready: OLD_CTRL_1 0x%02X (want 0x0F), IC_STAT 0x%02X\n", old, ic);
  return ok;
}

// From Off or Faulted: set the chip up and hand over to the timer task.
bool start() {
  if (!prepare()) return false;
  fault = nullptr;
  homeRequest = false;
  offRequest  = false;
  state = State::Starting;
  return true;
}

// ---------- Timer task ----------
// Any failed check: outputs off, position lost, retried later from loop().
bool failed(const char *why) {
  writeReg(REG_OP_CTRL_1, 0x00);
  lastWritten = 0;
  v = 0;
  fault = why;
  faultMs = millis();
  state = State::Faulted;
  return false;
}

// Writes one step state and checks the reply, as X27-SPI-Test does.
bool writeChecked(uint8_t value) {
  uint16_t reply = writeReg(REG_OP_CTRL_1, value);
  writes = writes + 1;
  uint8_t expected = lastWritten;
  lastWritten = value;
  uint8_t st = reply >> 8;
  if ((st & FRAME_FIXED) != FRAME_FIXED) { badReplies = badReplies + 1; return true; }  // garbled: the next reply checks this write
  lastStatus = st;
  if (!(st & 0x01))         return failed("chip reset (NPOR=0): registers back to defaults");
  if (st & FRAME_FAULTS)    return failed("fault bit in the reply status byte");
  if ((reply & 0xFF) != expected) { badReplies = badReplies + 1; return failed("OP_CTRL_1 didn't hold the last state (write lost)"); }
  return true;
}

bool step(int d) {
  stateIdx = (d > 0) ? (stateIdx + 5) % 6 : (stateIdx + 1) % 6;
  return writeChecked(STATES[stateIdx]);
}

// Follows the target with a trapezoid: start and stop at V_START, accelerate at ACCEL
// up to V_MAX, and slow down in time to stop on the target. Returns us to the next tick.
uint32_t track() {
  long d = target - pos;
  if (v == 0) {
    if (d == 0) return IDLE_POLL_US;
    dir = (d > 0) ? 1 : -1;
    v = V_START;
  } else {
    bool toward = (d > 0 && dir > 0) || (d < 0 && dir < 0);
    if (!toward && v <= V_START) { v = 0; return IDLE_POLL_US; }  // on the target, or it moved behind us
    float vUp       = fminf(V_MAX, sqrtf(v * v + 2 * ACCEL));
    float stopAfter = (vUp * vUp - V_START * V_START) / (2 * ACCEL);  // states to slow down from vUp
    if (!toward || stopAfter > labs(d) - 1) v = sqrtf(fmaxf(v * v - 2 * ACCEL, V_START * V_START));
    else                                     v = vUp;
  }
  if (!step(dir)) return IDLE_POLL_US;
  pos += dir;
  return (uint32_t)(1e6f / v);
}

uint32_t run() {
  if (offRequest) {
    offRequest  = false;
    homeRequest = false;
    writeReg(REG_OP_CTRL_1, 0x00);
    lastWritten = 0;
    v = 0;
    state = State::Off;
    return IDLE_POLL_US;
  }
  switch (state) {
    case State::Starting:  // energise the last state, let the rotor settle, then home
      if (!writeChecked(STATES[stateIdx])) return IDLE_POLL_US;
      v = 0;
      homeLeft = HOME_TRAVEL;
      state = State::Homing;
      return SETTLE_US;
    case State::Homing:
      if (homeLeft == 0) {  // at the stop: the needle is there, whatever the count says
        pos = 0;
        state = State::Tracking;
        return HOME_DWELL_US;
      }
      if (!step(-1)) return IDLE_POLL_US;
      homeLeft--;
      return (uint32_t)(1e6f / HOME_SPEED);
    case State::Tracking:
      if (homeRequest) {
        homeRequest = false;
        v = 0;
        homeLeft = HOME_TRAVEL;
        state = State::Homing;
        return HOME_DWELL_US;
      }
      return track();
    default:  // Off, Faulted: loop() owns the chip
      return IDLE_POLL_US;
  }
}

void tick(void *) {
  int64_t now = esp_timer_get_time();
  int64_t late = now - due;
  if (late > (int64_t)worstLateUs) worstLateUs = (uint32_t)late;
  due += run();
  if (due < now) due = now;  // never try to catch up with a burst of steps
  esp_timer_start_once(timer, (uint64_t)(due - now));
}

}  // namespace

// ---------- Public ----------
void begin() {
  pinMode(PIN_NSCS, OUTPUT);
  digitalWrite(PIN_NSCS, HIGH);
  pinMode(PIN_NFAULT, INPUT);  // the EVM has the pull-up
  SPI.begin(PIN_SCLK, PIN_SDO, PIN_SDI, -1);  // chip select is driven by hand
  gpio_set_pull_mode((gpio_num_t)PIN_SDO, GPIO_PULLUP_ONLY);  // no chip -> 0xFFFF, not noise
  pinMode(PIN_NSLEEP, OUTPUT);
  digitalWrite(PIN_NSLEEP, HIGH);
  delay(1);  // tWAKE is 200 us max; every wake is a cold start

  if (linkCheck() && start()) {
    Serial.println("X27: homing into the stop (it buzzes there; that's expected).");
  } else {
    fault = "set-up failed (see the boot messages)";
    faultMs = millis();
    state = State::Faulted;
  }

  esp_timer_create_args_t args = {};
  args.callback        = &tick;
  args.dispatch_method = ESP_TIMER_TASK;
  args.name            = "x27";
  esp_timer_create(&args, &timer);
  due = esp_timer_get_time() + IDLE_POLL_US;
  esp_timer_start_once(timer, IDLE_POLL_US);
}

void setTarget(float degFromRest) {
  long t = REST + lroundf(degFromRest * STATES_PER_DEG);
  target = constrain(t, REST, MAX_FROM_STOP);
}

void home() {
  State s = state;
  if (s == State::Off || s == State::Faulted) {
    if (start()) Serial.println("X27: homing.");
  } else {
    homeRequest = true;
  }
}

void off() { offRequest = true; }

void service(uint32_t nowMs) {
  if (state == State::Faulted && nowMs - faultMs >= RETRY_MS) {
    Serial.printf("X27: retrying after: %s\n", fault ? fault : "fault");
    if (start()) Serial.println("X27: set up again; homing.");
    else         faultMs = nowMs;
  }
}

Status status() {
  Status s;
  s.state       = state;
  s.needleDeg   = (s.state == State::Tracking) ? (pos - REST) / STATES_PER_DEG : NAN;
  s.targetDeg   = (target - REST) / STATES_PER_DEG;
  s.writes      = writes;
  s.badReplies  = badReplies;
  s.worstLateUs = worstLateUs;
  worstLateUs   = 0;
  s.lastStatus  = lastStatus;
  s.fault       = fault;
  s.nFaultLow   = !digitalRead(PIN_NFAULT);
  return s;
}

State currentState() { return state; }

const char *stateName(State s) {
  switch (s) {
    case State::Off:      return "off";
    case State::Faulted:  return "FAULTED";
    case State::Starting: return "starting";
    case State::Homing:   return "homing";
    case State::Tracking: return "tracking";
  }
  return "?";
}

}  // namespace x27
