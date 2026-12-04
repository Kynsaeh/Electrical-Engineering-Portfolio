// Dash brain: the ESP32 behind the 1937 Buick dash.
//
// Step 1: hear the VCU's CAN messages, decode them, work out where each needle should
// point, and print it all once a second.
// Step 2 (PRD milestone M1, this version): one X27 on the bench follows one gauge,
// through the DRV8908-Q1EVM (x27.h). The other gauges are still only printed.
//
// Board: classic ESP32 (ESP32-D0WD-V3 rev 3.1) clone dev board, CP2102,
//        MAC 58:2a:bd:d3:b9:e8, plus a 3.3 V CAN board powered from the 3V3 pin.
//   TXD on the CAN board <- GPIO21
//   RXD on the CAN board -> GPIO22 (straight wire)
//   DRV8908-Q1EVM J8: nSCS GPIO5, SCLK GPIO18, SDI GPIO23, SDO GPIO19, nSLEEP GPIO27,
//                     nFAULT GPIO26 (pins in x27.cpp)
//   Bench gear LEDs: P GPIO32, R GPIO25, N GPIO33, D GPIO13, each pin -> 330 ohm -> LED -> GND
//
// Messages, decoded from 01-Dash/Docs/Vendor-Docs/dynam-VCU+.dbc. This file was
// written from the DBC, not copied from the Fake-VCU code, so a mistake at one end
// can't hide the same mistake at the other.
//   102 VCU_state       every 50 ms   Dynam
//   200 DI_state        every 100 ms  Dynam
//   202 DI_temperature  every 100 ms  Dynam
//   310 Buick_battery   every 100 ms  ours (a VCU+ plugin sends it in the car)
//   500 VCU_error       no rate given Dynam (only for the warning lamp)
// All signals are Intel byte order (low byte first). value = raw * scale + offset.

#include <Arduino.h>
#include <math.h>
#include "driver/twai.h"
#include "x27.h"

constexpr gpio_num_t CAN_TX_PIN = GPIO_NUM_21;  // to TXD on the CAN board
constexpr gpio_num_t CAN_RX_PIN = GPIO_NUM_22;  // from RXD on the CAN board

// PRD FR-28 (proposed): a signal older than this is stale, and its needle goes to rest.
constexpr uint32_t STALE_MS = 500;

// PRD FR-35 (proposed): stale data isn't a warning in the first 2 s after key-on,
// while the VCU starts (FR-27). On the bench, power-up stands in for key-on.
constexpr uint32_t STARTUP_GRACE_MS = 2000;

// ---- Decoded signals ----

struct Signals {
  // 102 VCU_state
  float   pedalPct      = 0;
  uint8_t gear          = 0;   // VCU_gearActual: 1 P, 2 R, 3 N, 4 D, 0 invalid
  uint8_t vehicleState  = 0;   // VCU_vehicleState: 0 unknown, 1 off, 2 running, 3 driving, 4 charging
  // 200 DI_state
  int     rpm           = 0;
  float   torqueNm      = 0;
  float   packVolts     = 0;
  // 202 DI_temperature
  int     hsTempC       = 0;
  int     inletTempC    = 0;
  int     statorTempC   = 0;   // the Motor C gauge (FR-11)
  int     inverterTempC = 0;
  // 310 Buick_battery (ours)
  float   chargePct     = 0;   // the Charge gauge (FR-9)
  int     hottestCellC  = 0;   // the Battery C gauge (FR-13)
  // 500 VCU_error
  uint32_t errorMatrix  = 0;   // any bit set flashes the lamp (FR-35)
} sig;

// Intel byte order: low byte first.
uint16_t getU16(const uint8_t *d) { return (uint16_t)(d[0] | (d[1] << 8)); }
int16_t  getS16(const uint8_t *d) { return (int16_t)getU16(d); }

// 102 VCU_state, 2 bytes.
//   VCU_pedal         start bit 0,  8 bits, scale 0.5 %
//   VCU_gearActual    start bit 8,  3 bits  -> byte 1, bits 0-2
//   VCU_vehicleState  start bit 11, 3 bits  -> byte 1, bits 3-5
void decode102(const uint8_t *d) {
  sig.pedalPct     = d[0] * 0.5f;
  sig.gear         = d[1] & 0x07;
  sig.vehicleState = (d[1] >> 3) & 0x07;
}

// 200 DI_state, 6 bytes.
//   DI_rpm      start bit 0,  16 bits, signed,   scale 1 rpm
//   DI_torque   start bit 16, 16 bits, signed,   scale 0.1 Nm
//   DI_voltage  start bit 32, 16 bits, unsigned, scale 0.1 V
void decode200(const uint8_t *d) {
  sig.rpm       = getS16(&d[0]);
  sig.torqueNm  = getS16(&d[2]) * 0.1f;
  sig.packVolts = getU16(&d[4]) * 0.1f;
}

// 202 DI_temperature, 4 bytes, one byte each, scale 1, offset -40 C.
void decode202(const uint8_t *d) {
  sig.hsTempC       = d[0] - 40;
  sig.inletTempC    = d[1] - 40;
  sig.statorTempC   = d[2] - 40;
  sig.inverterTempC = d[3] - 40;
}

// 310 Buick_battery, ours, 2 bytes (layout chosen by the owner, 2026-11-12).
//   byte 0  usable charge %, scale 0.5 (raw 0-200 = 0-100 %)
//   byte 1  hottest cell C, scale 1, offset -40
void decode310(const uint8_t *d) {
  sig.chargePct    = d[0] * 0.5f;
  sig.hottestCellC = d[1] - 40;
}

// 500 VCU_error, 4 bytes.
//   VCU_errorMatrix  start bit 0, 32 bits, unsigned
// The DBC names bits 0 to 19 (8 is bmsCommError, for example). Reading its value
// table as bit numbers is our inference from the "ErrorBits" unit; Dynam doesn't say.
void decode500(const uint8_t *d) {
  sig.errorMatrix = (uint32_t)d[0] | ((uint32_t)d[1] << 8) | ((uint32_t)d[2] << 16) | ((uint32_t)d[3] << 24);
}

// ---- Per-message bookkeeping ----

struct Rx {
  uint32_t id;
  uint8_t  length;       // bytes the DBC says it carries
  uint32_t periodMs;     // DBC GenMsgCycleTime; 0 = the DBC gives none, so it's never stale
  void   (*decode)(const uint8_t *);
  bool     seen;         // received at least once since power-up
  uint32_t lastMs;       // millis() when the latest good one arrived
  uint16_t perSecond;    // arrivals since the last report
  uint16_t wrongLength;  // frames with this ID but the wrong length, since the last report
};

Rx rx102 = {102, 2, 50,  decode102};
Rx rx200 = {200, 6, 100, decode200};
Rx rx202 = {202, 4, 100, decode202};
Rx rx310 = {310, 2, 100, decode310};
Rx rx500 = {500, 4, 0,   decode500};
Rx *const messages[] = {&rx102, &rx200, &rx202, &rx310, &rx500};

uint32_t otherFrames = 0;  // frames this program doesn't use, since the last report

bool fresh(const Rx &r, uint32_t now) { return r.seen && now - r.lastMs <= STALE_MS; }

// Empties the receive queue, decoding every frame we know.
void receiveAll() {
  twai_message_t m;
  while (twai_receive(&m, 0) == ESP_OK) {
    if (m.extd || m.rtr) { otherFrames++; continue; }  // our messages are 11-bit data frames

    Rx *match = nullptr;
    for (Rx *r : messages) {
      if (r->id == m.identifier) match = r;
    }
    if (!match) { otherFrames++; continue; }
    if (m.data_length_code != match->length) { match->wrongLength++; continue; }

    match->decode(m.data);
    match->seen = true;
    match->lastMs = millis();
    match->perSecond++;
  }
}

// ---- Where each needle should point (printed; the bench motor follows one of them) ----

// FR-24: the gear needle shows P unless there's a live, valid gear with the car on.
// When it falls back to P, *why says the reason.
char gearNeedle(uint32_t now, const char **why) {
  *why = nullptr;
  if (!fresh(rx102, now))    { *why = "stale";   return 'P'; }
  if (sig.vehicleState == 1) { *why = "car off"; return 'P'; }
  switch (sig.gear) {
    case 1: return 'P';
    case 2: return 'R';
    case 3: return 'N';
    case 4: return 'D';
    default: *why = "gear invalid: fault"; return 'P';
  }
}

// Bench gear LEDs, one per gear. The lit one is the gear the needle shows (FR-24), so
// P lights when 102 is stale, the car is off or the gear is invalid. Bench only: in the
// car the gear is a needle (customer's option 1).
constexpr uint8_t GEAR_LED_PIN[4] = {32, 25, 33, 13};  // P red, R yellow, N white, D
constexpr char    GEAR_LED_NAME[4] = {'P', 'R', 'N', 'D'};

void setupGearLeds() {
  for (uint8_t pin : GEAR_LED_PIN) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }
}

void updateGearLeds(uint32_t now) {
  const char *why;
  char shown = gearNeedle(now, &why);
  for (int i = 0; i < 4; i++) digitalWrite(GEAR_LED_PIN[i], GEAR_LED_NAME[i] == shown ? HIGH : LOW);
}

// A small gauge. A live reading past either end of the scale is held at that end
// (FR-12). A stale signal sends the needle to rest at the bottom of the scale (FR-26, FR-28).
void printGauge(const char *name, bool live, float value, float lo, float hi, const char *unit) {
  if (!live) {
    Serial.printf("%s rest %.0f %s (stale)", name, lo, unit);
    return;
  }
  float shown = constrain(value, lo, hi);
  Serial.printf("%s %.1f %s", name, shown, unit);
  if (shown != value) Serial.print(" (held at end)");
}

// ---- The bench motor: one X27 follows one gauge (M1) ----

// FULL_SWEEP isn't a gauge: a bench test that swings the needle over the whole scale.
enum Gauge : uint8_t { MOTOR, CHARGE, BATTERY, GEAR, FULL_SWEEP };
const char *const GAUGE_NAME[] = {"Motor C", "Charge", "Battery C", "Gear", "full-scale sweep test (5 times)"};
Gauge benchGauge = GEAR;  // gear from power-up (owner, 2026-11-20); change it live with m, c, b or g

// BENCH PLACEHOLDERS, not measured: how far each needle swings on its own pivot hasn't
// been taken from the dials yet. These are calibration values (NFR-7).
constexpr float SPAN_DEG      = 90;  // bottom to top of every small-gauge scale
constexpr float MOTOR_60C_DEG = 45;  // FR-10: the 0-60 and 60-120 halves are mapped on their own

// FR-30 damping, as a time constant per gauge (proposed values, not in the PRD): the
// temperature needles move slowly like the originals; the gear needle only has the
// motor's own acceleration limit.
const float TAU_S[] = {2.0f, 1.0f, 2.0f, 0.0f, 0.0f};

constexpr uint32_t SWEEP_COUNT = 5;  // full-scale sweeps per f, then the needle stays at rest
uint32_t sweepStartMs = 0;

// Needle angle in degrees from rest, by the same rules as the printed needles:
// stale goes to rest at the bottom of the scale (FR-26, FR-28), past either end holds at
// that end (FR-12), and the gear needle shows P unless there's a live gear (FR-24).
float gaugeAngle(Gauge g, uint32_t now) {
  switch (g) {
    case MOTOR: {
      if (!fresh(rx202, now)) return 0;
      float t = constrain((float)sig.statorTempC, 0.0f, 120.0f);
      return t <= 60 ? t / 60 * MOTOR_60C_DEG : MOTOR_60C_DEG + (t - 60) / 60 * (SPAN_DEG - MOTOR_60C_DEG);
    }
    case CHARGE:
      if (!fresh(rx310, now)) return 0;
      return constrain(sig.chargePct, 0.0f, 100.0f) / 100 * SPAN_DEG;
    case BATTERY:
      if (!fresh(rx310, now)) return 0;
      return (constrain((float)sig.hottestCellC, -20.0f, 60.0f) + 20) / 80 * SPAN_DEG;
    case GEAR: {
      const char *why;
      // P R N D evenly from rest (P, at the top of the dash scale) to D (at the bottom), as a
      // shift lever reads (owner, 2026-12-04; PRD FR-23; placeholder angles). Until then it
      // was P N R D, with D at the top (owner, 2026-11-19).
      switch (gearNeedle(now, &why)) {
        case 'R': return SPAN_DEG / 3;
        case 'N': return SPAN_DEG * 2 / 3;
        case 'D': return SPAN_DEG;
        default:  return 0;
      }
    }
    case FULL_SWEEP: {  // 5 times: top of the scale, then rest, 1 s each, at the motor's full speed
      uint32_t k = (now - sweepStartMs) / 1000;
      return (k < 2 * SWEEP_COUNT && k % 2 == 0) ? SPAN_DEG : 0;
    }
  }
  return 0;
}

// FR-30: at least 50 updates a second. Until the motor is tracking, the damped angle
// stays at rest, so after homing the needle rises to its reading (FR-27).
float dampedDeg = 0;
void updateNeedle(uint32_t now) {
  static uint32_t lastMs = 0;
  if (now - lastMs < 20) return;
  float dt = (now - lastMs) / 1000.0f;
  lastMs = now;
  if (x27::currentState() != x27::State::Tracking) { dampedDeg = 0; return; }
  float want = gaugeAngle(benchGauge, now);
  float tau  = TAU_S[benchGauge];
  dampedDeg  = (tau > 0) ? dampedDeg + (want - dampedDeg) * (1 - expf(-dt / tau)) : want;
  x27::setTarget(dampedDeg);
}

// ---- Bench simulator: this board alone, nothing else on the bus ----
//
// Builds the messages a VCU would send and hands them to the same decoders and
// bookkeeping as received frames. That exercises decoding, the stale checks, the gauge
// maps, damping and the motor; only the CAN wire is skipped. Because the bytes are made
// here, it can't catch a layout mistake: the two-board test with the Fake VCU does that.
// Short sweeps, so the needle can be watched:
//   Motor C   -10 .. 130 C every 20 s   (past both ends of 0-120, to see the hold)
//   Charge    0 .. 100 % every 20 s
//   Battery C -30 .. 70 C every 20 s    (past both ends of -20..60)
//   Gear      P, R, N, D, then invalid, 2 s each (invalid shows P and flashes the lamp)
bool simOn = false;

float triangle(float tS, float periodS, float lo, float hi) {
  float phase = fmodf(tS, periodS) / periodS;  // 0 .. 1
  float up = phase < 0.5f ? phase * 2 : 2 - phase * 2;
  return lo + (hi - lo) * up;
}

uint8_t tempRaw(float c) { return (uint8_t)constrain(lroundf(c) + 40, 0L, 255L); }

void feed(Rx &r, const uint8_t *d) {
  r.decode(d);
  r.seen = true;
  r.lastMs = millis();
  r.perSecond++;
}

void simulate(uint32_t now) {
  static uint32_t last102 = 0, last100ms = 0;
  if (!simOn) return;
  float t = now / 1000.0f;
  if (now - last102 >= 50) {
    last102 = now;
    static const uint8_t GEARS[5] = {1, 2, 3, 4, 0};  // P R N D, then invalid
    uint8_t gear  = GEARS[(now / 2000) % 5];
    uint8_t state = (gear == 2 || gear == 4) ? 3 : 2;  // driving in R and D, running otherwise
    uint8_t d[2]  = {0, (uint8_t)(gear | (state << 3))};
    feed(rx102, d);
  }
  if (now - last100ms >= 100) {
    last100ms = now;
    float stator = triangle(t, 20, -10, 130);
    uint8_t d200[6] = {0};  // 0 rpm, 0 Nm, 0 V: no gauge uses them
    feed(rx200, d200);
    uint8_t d202[4] = {tempRaw(stator - 15), tempRaw(20), tempRaw(stator), tempRaw(stator - 10)};
    feed(rx202, d202);
    uint8_t d310[2] = {(uint8_t)lroundf(triangle(t, 20, 0, 100) / 0.5f), tempRaw(triangle(t, 20, -30, 70))};
    feed(rx310, d310);
  }
}

void help() {
  Serial.println("Bench motor follows: m Motor C, c Charge, b Battery C, g Gear. z homes it again, o turns it off.");
  Serial.println("f swings the needle to the top of the scale and back 5 times, 1 s each way (bench test, no CAN needed).");
  Serial.println("s turns the bench simulator on or off (this board makes its own messages).");
}

void readCommands() {
  while (Serial.available()) {
    char c = tolower(Serial.read());
    switch (c) {
      case 'm': benchGauge = MOTOR;   break;
      case 'c': benchGauge = CHARGE;  break;
      case 'b': benchGauge = BATTERY; break;
      case 'g': benchGauge = GEAR;    break;
      case 'f': benchGauge = FULL_SWEEP; sweepStartMs = millis(); break;
      case 'z': x27::home(); Serial.println("> z: homing again"); continue;
      case 'o': x27::off();  Serial.println("> o: motor off until z"); continue;
      case 's':
        simOn = !simOn;
        Serial.println(simOn ? "> s: simulator ON" : "> s: simulator OFF: messages go stale, needles ease to rest");
        continue;
      case '?': help(); continue;
      default:  continue;  // CR, LF, anything else
    }
    Serial.printf("> bench motor now follows %s\n", GAUGE_NAME[benchGauge]);
  }
}

// ---- Warnings: the BRIGHT LIGHTS lamp flashes (PRD FR-34, FR-35) ----

// In the car the key comes from the ignition input (PRD 7.2). The bench has none, so
// here the key counts as on unless a live 102 says the car is off.
bool keyOn(uint32_t now) { return !(fresh(rx102, now) && sig.vehicleState == 1); }

// The active warnings, comma-separated; empty means the lamp doesn't flash.
// Warning 4 in FR-35, the 12 V check, needs a divider from the 12 V supply to an
// analog pin. The bench has none, so it isn't here yet.
String warnings(uint32_t now) {
  String w;
  if (!keyOn(now)) return w;

  // 1. VCU fault: any bit set in the latest 500.
  if (rx500.seen && sig.errorMatrix != 0) {
    w += "VCU fault bits 0x";
    w += String(sig.errorMatrix, HEX);
    w += ", ";
  }
  // 2. Lost data: a message the dash uses is stale, once the start-up grace is over.
  if (now >= STARTUP_GRACE_MS) {
    for (Rx *r : messages) {
      if (r->periodMs > 0 && !fresh(*r, now)) {
        w += "stale ";
        w += r->id;
        w += ", ";
      }
    }
  }
  // 3. Gear fault: a live 102 with an invalid gear.
  if (fresh(rx102, now) && (sig.gear < 1 || sig.gear > 4)) w += "gear invalid, ";

  if (w.length()) w.remove(w.length() - 2);  // drop the last ", "
  return w;
}

// ---- Once-a-second report ----

const char *gearName(uint8_t g) {
  switch (g) { case 1: return "P"; case 2: return "R"; case 3: return "N"; case 4: return "D"; default: return "invalid"; }
}

const char *stateName(uint8_t s) {
  switch (s) { case 1: return "off"; case 2: return "running"; case 3: return "driving"; case 4: return "charging"; default: return "unknown"; }
}

// One line per message: its values if live, otherwise why not, then how many arrived.
void printMessage(const Rx &r, const char *name, uint32_t now, void (*values)()) {
  Serial.printf("%lu %-15s ", (unsigned long)r.id, name);
  if (!r.seen)                          Serial.print("never received");
  else if (r.periodMs && !fresh(r, now)) Serial.printf("STALE, last heard %lu ms ago", (unsigned long)(now - r.lastMs));
  else                                  values();
  if (r.periodMs) Serial.printf("  | %u/s (expect %lu)", r.perSecond, (unsigned long)(1000 / r.periodMs));
  else            Serial.printf("  | %u/s (no rate in the DBC)", r.perSecond);
  if (r.wrongLength) Serial.printf(", %u wrong length", r.wrongLength);
  Serial.println();
}

void report(uint32_t now) {
  twai_status_info_t s;
  twai_get_status_info(&s);
  const char *bus = s.state == TWAI_STATE_RUNNING    ? "running"
                  : s.state == TWAI_STATE_BUS_OFF    ? "BUS-OFF"
                  : s.state == TWAI_STATE_RECOVERING ? "recovering"
                                                     : "stopped";
  Serial.printf("\n--- t %lu s | CAN bus %s, rx errors %lu, bus errors %lu, missed %lu, other frames %lu ---\n",
                (unsigned long)(now / 1000), bus, (unsigned long)s.rx_error_counter,
                (unsigned long)s.bus_error_count, (unsigned long)s.rx_missed_count,
                (unsigned long)otherFrames);
  if (simOn) Serial.println("SIMULATOR ON: 102, 200, 202 and 310 below are made by this board (s turns it off)");

  printMessage(rx102, "VCU_state", now, [] {
    Serial.printf("gear %s, %s, pedal %.1f %%", gearName(sig.gear), stateName(sig.vehicleState), sig.pedalPct);
  });
  printMessage(rx200, "DI_state", now, [] {
    Serial.printf("%d rpm, %.1f Nm, %.1f V", sig.rpm, sig.torqueNm, sig.packVolts);
  });
  printMessage(rx202, "DI_temperature", now, [] {
    Serial.printf("hs %d, inlet %d, stator %d, inverter %d C",
                  sig.hsTempC, sig.inletTempC, sig.statorTempC, sig.inverterTempC);
  });
  printMessage(rx310, "Buick_battery", now, [] {
    Serial.printf("charge %.1f %%, hottest cell %d C", sig.chargePct, sig.hottestCellC);
  });
  printMessage(rx500, "VCU_error", now, [] {
    Serial.printf("error bits 0x%08lx", (unsigned long)sig.errorMatrix);
  });

  const char *why;
  char gear = gearNeedle(now, &why);
  Serial.printf("Needles: Gear %c", gear);
  if (why) Serial.printf(" (%s)", why);
  Serial.print(" | ");
  printGauge("Motor", fresh(rx202, now), sig.statorTempC, 0, 120, "C");
  Serial.print(" | ");
  printGauge("Charge", fresh(rx310, now), sig.chargePct, 0, 100, "%");
  Serial.print(" | ");
  printGauge("Battery", fresh(rx310, now), sig.hottestCellC, -20, 60, "C");
  Serial.println();

  // No high-beam input on the bench, so the lamp is either flashing or off.
  String w = warnings(now);
  if (w.length()) Serial.printf("Lamp: FLASHING (%s)\n", w.c_str());
  else            Serial.println("Lamp: no warning");

  x27::Status m = x27::status();
  Serial.printf("Bench motor: follows %s | %s", GAUGE_NAME[benchGauge], x27::stateName(m.state));
  if (m.state == x27::State::Tracking) Serial.printf(", needle %.1f deg (aim %.1f)", m.needleDeg, m.targetDeg);
  if (m.state == x27::State::Faulted)  Serial.printf(": %s, status byte 0x%02X, retry every 5 s", m.fault, m.lastStatus);
  Serial.printf(" | SPI writes %lu, bad replies %lu, worst step %lu us late | nFAULT %s\n",
                (unsigned long)m.writes, (unsigned long)m.badReplies, (unsigned long)m.worstLateUs,
                m.nFaultLow ? "LOW (FAULT)" : "high");

  for (Rx *r : messages) { r->perSecond = 0; r->wrongLength = 0; }
  otherFrames = 0;

  // If wiring trouble knocked the controller off the bus, try to get back on.
  if (s.state == TWAI_STATE_BUS_OFF) twai_initiate_recovery();
  else if (s.state == TWAI_STATE_STOPPED) twai_start();
}

// ---- Setup and main loop ----

void setup() {
  Serial.setTxBufferSize(4096);  // the report goes out in the background instead of stalling loop()
  Serial.begin(115200);
  delay(500);
  Serial.println();
  Serial.println("Dash brain: listening for 102, 200, 202, 310, 500");
  help();
  setupGearLeds();
  x27::begin();

  // Normal mode: this board acknowledges every frame it hears, as a real node does.
  twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT(CAN_TX_PIN, CAN_RX_PIN, TWAI_MODE_NORMAL);
  g.rx_queue_len = 32;
  twai_timing_config_t t = TWAI_TIMING_CONFIG_500KBITS();   // bench choice; confirm the car's rate with Dynam
  twai_filter_config_t f = TWAI_FILTER_CONFIG_ACCEPT_ALL(); // the IDs are sorted in software

  if (twai_driver_install(&g, &t, &f) != ESP_OK) {
    Serial.println("CAN driver install FAILED");
    while (true) delay(1000);
  }
  if (twai_start() != ESP_OK) {
    Serial.println("CAN start FAILED");
    while (true) delay(1000);
  }
  Serial.println("CAN started at 500 kbit/s");
}

uint32_t lastReportMs = 0;

void loop() {
  receiveAll();
  uint32_t now = millis();  // read after receiving, so no lastMs is newer than now
  readCommands();
  simulate(now);
  updateNeedle(now);
  updateGearLeds(now);
  x27::service(now);
  if (now - lastReportMs >= 1000) {
    lastReportMs = now;
    report(now);
  }
  delay(1);
}
