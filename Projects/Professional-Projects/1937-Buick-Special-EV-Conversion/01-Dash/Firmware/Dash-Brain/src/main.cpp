// Dash brain: the ESP32 behind the 1937 Buick dash.
//
// Step 1 (this program): hear the VCU's CAN messages, decode them, work out where
// each needle should point, and print it all once a second. No motors yet: the
// X27 steppers and the DRV8908 board haven't arrived.
//
// Board: classic ESP32 (ESP32-D0WD-V3 rev 3.1) clone dev board, CP2102,
//        MAC 58:2a:bd:d3:b9:e8, plus a TJA1050 CAN board powered from the 5V pin.
//   TXD on the CAN board <- GPIO21
//   RXD on the CAN board -> 10k -> GPIO22, with 10k + 2k + 1k from GPIO22 to GND
//                           (the 5 V logic high divided down to about 2.8 V)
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
#include "driver/twai.h"

constexpr gpio_num_t CAN_TX_PIN = GPIO_NUM_21;  // to TXD on the CAN board
constexpr gpio_num_t CAN_RX_PIN = GPIO_NUM_22;  // from RXD, through the divider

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

// ---- Where each needle should point (no motors yet, so it's only printed) ----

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

  for (Rx *r : messages) { r->perSecond = 0; r->wrongLength = 0; }
  otherFrames = 0;

  // If wiring trouble knocked the controller off the bus, try to get back on.
  if (s.state == TWAI_STATE_BUS_OFF) twai_initiate_recovery();
  else if (s.state == TWAI_STATE_STOPPED) twai_start();
}

// ---- Setup and main loop ----

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println();
  Serial.println("Dash brain: listening for 102, 200, 202, 310, 500");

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
  if (now - lastReportMs >= 1000) {
    lastReportMs = now;
    report(now);
  }
  delay(1);
}
