// Fake VCU: pretends to be the Dynam VCU+ so the dash can be tested on the bench.
//
// Board: ESP32-WROOM-32D dev board + TJA1050 CAN board.
//   TXD on the CAN board <- GPIO21 (straight wire)
//   RXD on the CAN board -> 10k/20k divider -> GPIO22 (5 V down to 3.3 V)
//   Gear buttons (GEAR_FROM_BUTTONS): P GPIO32, R GPIO33, N GPIO25, D GPIO13,
//     each a momentary push button from the pin to GND (internal pull-ups, no resistors)
//
// Sends five messages:
//   102 VCU_state       every 50 ms   (Dynam DBC)
//   200 DI_state        every 100 ms  (Dynam DBC)
//   202 DI_temperature  every 100 ms  (Dynam DBC)
//   300 BMS_info        every 100 ms  (Dynam DBC; the dash doesn't use it, the real VCU+ sends it)
//   310 Buick_battery   every 100 ms  (ours: a VCU+ plugin sends it in the car)
//
// Dynam's layouts are copied by hand from 01-Dash/Docs/Vendor-Docs/dynam-VCU+.dbc.
// All signals are Intel byte order (low byte first). raw = (value - offset) / scale.
//
// The values move through a repeating drive cycle, so every gauge sweeps its
// whole range, a bit past each end, plus an "unknown gear" phase. With
// GEAR_FROM_BUTTONS, the gear comes from four push buttons instead.

#include <Arduino.h>
#include <math.h>
#include "driver/twai.h"

constexpr gpio_num_t CAN_TX_PIN = GPIO_NUM_21;  // to TXD on the CAN board
constexpr gpio_num_t CAN_RX_PIN = GPIO_NUM_22;  // from RXD, through the divider

// true:  one board alone on the bench. No-ACK mode: nobody has to reply
//        "got it", and the board hears each of its own messages back.
// false: the dash-reader board is on the bus and acknowledges the messages.
constexpr bool SELF_TEST = true;

// true:  bench gear test. The gear comes from four push buttons, one per gear, and
//        the car sits "running" with the motor stopped. Temperatures and the battery
//        still sweep.
// false: the gear follows the 40 s drive cycle in updateScenario().
constexpr bool GEAR_FROM_BUTTONS = true;

// ---- What the fake VCU pretends the car is doing (set by updateScenario) ----
uint8_t     gear          = 1;      // VCU_gearActual: 1 P, 2 R, 3 N, 4 D, 0 invalid
uint8_t     vehicleState  = 2;      // VCU_vehicleState: 0 unknown, 1 off, 2 running, 3 driving, 4 charging
float       pedalPct      = 0;      // VCU_pedal, %
int         rpm           = 0;      // DI_rpm (negative in reverse)
float       torqueNm      = 0;      // DI_torque (negative = regen)
float       packVolts     = 380;    // DI_voltage
int         hsTempC       = 25;     // DI_hsTemp
int         inletTempC    = 25;     // DI_inletTemp
int         statorTempC   = 25;     // DI_statorTemp: the Motor °C gauge
int         inverterTempC = 25;     // DI_inverterTemp
float       battVolts     = 380;    // BMS_battV: pack voltage from the BMS
float       cellMinVolts  = 3.90;   // BMS_cellMin: lowest cell
float       cellMaxVolts  = 3.92;   // BMS_cellMax: highest cell
uint8_t     precharge     = 2;      // BMS_precharge: 0 unknown, 1 waiting, 2 done, 3 fail
float       chargePct     = 50;     // ours, 310: usable state of charge (Charge gauge)
int         hottestCellC  = 20;     // ours, 310: hottest cell (Battery °C gauge)
const char *phaseName     = "park";

// ---- Gear buttons (GEAR_FROM_BUTTONS) ----

// One momentary push button per gear (Omron B3F style: springs back when let go),
// each from its pin to GND. The internal pull-up holds the pin high, so a held button
// reads low. The last button pressed sets the gear, like a push-button selector.
// Pressing two or more at once sends gear 0 (invalid) until the next single press;
// the dash should then show P and flash the lamp (FR-24, FR-34). It starts in P.
constexpr uint8_t BUTTON_PIN[4] = {32, 33, 25, 13};  // P, R, N, D
constexpr uint32_t DEBOUNCE_MS  = 30;                 // a pin must hold still this long
bool    buttonDown[4] = {};                           // debounced: true = held
uint8_t buttonGear    = 1;                            // 1 P, 2 R, 3 N, 4 D, 0 invalid

void readButtons(uint32_t now) {
  static bool     raw[4]       = {};
  static uint32_t changedMs[4] = {};
  bool pressed[4] = {};  // went down on this pass
  int  held = 0;
  for (int i = 0; i < 4; i++) {
    bool r = digitalRead(BUTTON_PIN[i]) == LOW;
    if (r != raw[i]) {
      raw[i] = r;
      changedMs[i] = now;
    } else if (now - changedMs[i] >= DEBOUNCE_MS && r != buttonDown[i]) {
      buttonDown[i] = r;
      pressed[i]    = r;
    }
    held += buttonDown[i];
  }
  if (held >= 2) { buttonGear = 0; return; }
  for (int i = 0; i < 4; i++) {
    if (pressed[i]) buttonGear = i + 1;
  }
}

// ---- The drive cycle ----

// Goes lo -> hi -> lo once every periodS seconds.
float triangle(float tS, float periodS, float lo, float hi) {
  float phase = fmodf(tS, periodS) / periodS;                   // 0 .. 1
  float upDown = phase < 0.5f ? phase * 2.0f : (1.0f - phase) * 2.0f;  // 0 .. 1 .. 0
  return lo + (hi - lo) * upDown;
}

// A 40 s loop of gear and motor phases, plus slower sweeps for the
// temperatures and the battery. The periods differ (40, 60, 70, 80 s), so
// the combinations keep changing.
void updateScenario(uint32_t nowMs) {
  float t = nowMs / 1000.0f;
  float c = fmodf(t, 40.0f);  // seconds into the 40 s drive cycle

  if (c < 4) {                       // 0-4 s: parked, ready
    phaseName = "park";    gear = 1; vehicleState = 2;
    pedalPct = 0; rpm = 0; torqueNm = 0;
  } else if (c < 10) {               // 4-10 s: back out slowly
    phaseName = "reverse"; gear = 2; vehicleState = 3;
    pedalPct = triangle(c - 4, 6, 0, 30);
    rpm      = -(int)triangle(c - 4, 6, 0, 1500);
    torqueNm = -pedalPct * 4;
  } else if (c < 12) {               // 10-12 s: neutral
    phaseName = "neutral"; gear = 3; vehicleState = 2;
    pedalPct = 0; rpm = 0; torqueNm = 0;
  } else if (c < 32) {               // 12-32 s: accelerate to 16000 rpm, then regen back down
    phaseName = "drive";   gear = 4; vehicleState = 3;
    float d = c - 12;                // 0 .. 20
    rpm = (int)triangle(d, 20, 0, 16000);
    if (d < 10) { pedalPct = triangle(d, 20, 0, 100); torqueNm = pedalPct * 4; }   // up to 400 Nm
    else        { pedalPct = 0;                       torqueNm = -100; }           // regen
  } else if (c < 36) {               // 32-36 s: parked and charging
    phaseName = "charging"; gear = 1; vehicleState = 4;
    pedalPct = 0; rpm = 0; torqueNm = 0;
  } else {                           // 36-40 s: gear signal invalid (dash should show P, OQ-19)
    phaseName = "gear invalid"; gear = 0; vehicleState = 0;
    pedalPct = 0; rpm = 0; torqueNm = 0;
  }

  // Bench gear test: the buttons set the gear. The car stays "running" whatever the
  // gear, so only the gear signal changes, and an invalid gear is a fault, not "off".
  if (GEAR_FROM_BUTTONS) {
    phaseName = "gear from buttons";
    gear = buttonGear; vehicleState = 2;
    pedalPct = 0; rpm = 0; torqueNm = 0;
  }

  packVolts = 380.0f - torqueNm * 0.08f;  // sags under load, rises on regen

  // Motor °C gauge is 0-120 °C: sweep -10 .. 130 to check both ends.
  statorTempC   = (int)lroundf(triangle(t, 60, -10, 130));
  inverterTempC = statorTempC - 10;
  hsTempC       = statorTempC - 15;
  inletTempC    = 20 + (statorTempC - 20) / 3;

  // Charge gauge is 0-100 %. Battery °C gauge is -20 .. 60 °C: sweep -30 .. 70.
  chargePct    = triangle(t, 80, 0, 100);
  hottestCellC = (int)lroundf(triangle(t, 70, -30, 70));

  // 300 BMS_info: test values only, not tied to a real cell count. The pack
  // voltage follows DI_voltage (after pre-charge the two are the same bus), the
  // cells follow the charge sweep (3.30 V empty to 4.20 V full), and pre-charge
  // stays "done" because the drive cycle never powers down.
  battVolts    = packVolts;
  cellMaxVolts = 3.30f + 0.90f * chargePct / 100.0f;
  cellMinVolts = cellMaxVolts - 0.02f;
  precharge    = 2;
}

// ---- Building each message ----

// Intel byte order: low byte first.
void putU16(uint8_t *d, uint16_t v) {
  d[0] = v & 0xFF;
  d[1] = v >> 8;
}

// Temperatures everywhere here: scale 1, offset -40, so raw = degrees C + 40.
uint8_t tempRaw(int c) { return (uint8_t)constrain(c + 40, 0, 255); }

// 102 VCU_state, 2 bytes, every 50 ms.
//   VCU_pedal        0|8  scale 0.5
//   VCU_gearActual   8|3  (byte 1, bits 0-2)
//   VCU_vehicleState 11|3 (byte 1, bits 3-5)
void build102(twai_message_t &m) {
  m.identifier = 102;
  m.data_length_code = 2;
  m.data[0] = (uint8_t)lroundf(constrain(pedalPct, 0.0f, 100.0f) / 0.5f);
  m.data[1] = (gear & 0x07) | ((vehicleState & 0x07) << 3);
}

// 200 DI_state, 6 bytes, every 100 ms.
//   DI_rpm     0|16  signed, scale 1
//   DI_torque  16|16 signed, scale 0.1
//   DI_voltage 32|16 unsigned, scale 0.1
void build200(twai_message_t &m) {
  m.identifier = 200;
  m.data_length_code = 6;
  putU16(&m.data[0], (uint16_t)(int16_t)rpm);
  putU16(&m.data[2], (uint16_t)(int16_t)lroundf(torqueNm / 0.1f));
  putU16(&m.data[4], (uint16_t)lroundf(packVolts / 0.1f));
}

// 202 DI_temperature, 4 bytes, every 100 ms. One byte each, raw = C + 40.
void build202(twai_message_t &m) {
  m.identifier = 202;
  m.data_length_code = 4;
  m.data[0] = tempRaw(hsTempC);
  m.data[1] = tempRaw(inletTempC);
  m.data[2] = tempRaw(statorTempC);
  m.data[3] = tempRaw(inverterTempC);
}

// 300 BMS_info, 8 bytes, every 100 ms.
//   BMS_battV     0|16  unsigned, scale 0.01 V
//   BMS_cellMin   16|16 unsigned, scale 0.001 V
//   BMS_cellMax   32|16 unsigned, scale 0.001 V
//   BMS_precharge 48|8  0 unknown, 1 waiting, 2 done, 3 fail
//   byte 7 isn't used by the DBC; sent as 0.
void build300(twai_message_t &m) {
  m.identifier = 300;
  m.data_length_code = 8;
  putU16(&m.data[0], (uint16_t)lroundf(constrain(battVolts, 0.0f, 655.35f) / 0.01f));
  putU16(&m.data[2], (uint16_t)lroundf(constrain(cellMinVolts, 0.0f, 65.535f) / 0.001f));
  putU16(&m.data[4], (uint16_t)lroundf(constrain(cellMaxVolts, 0.0f, 65.535f) / 0.001f));
  m.data[6] = precharge;
  m.data[7] = 0;
}

// 310 Buick_battery, ours (not in Dynam's DBC), 2 bytes, every 100 ms.
// Layout chosen by the owner, 2026-11-12:
//   byte 0  charge %, usable SOC, scale 0.5 (raw 0-200 = 0-100 %)
//   byte 1  hottest cell C, scale 1, offset -40
void build310(twai_message_t &m) {
  m.identifier = 310;
  m.data_length_code = 2;
  m.data[0] = (uint8_t)lroundf(constrain(chargePct, 0.0f, 100.0f) / 0.5f);
  m.data[1] = tempRaw(hottestCellC);
}

// ---- Sending on a schedule, and counting for the report ----

struct Tracked {
  uint32_t id;
  uint32_t periodMs;
  void (*build)(twai_message_t &);
  uint32_t lastSentMs;
  uint16_t sent, failed, heard;
};

Tracked msgs[] = {
  {102, 50,  build102},
  {200, 100, build200},
  {202, 100, build202},
  {300, 100, build300},
  {310, 100, build310},
};

void sendIfDue(Tracked &t, uint32_t now) {
  if (now - t.lastSentMs < t.periodMs) return;
  t.lastSentMs = now;
  twai_message_t m = {};
  t.build(m);
  m.self = SELF_TEST ? 1 : 0;  // in self-test, also receive our own copy
  if (twai_transmit(&m, 0) == ESP_OK) t.sent++;
  else t.failed++;
}

void countEchoes() {
  twai_message_t rx;
  while (twai_receive(&rx, 0) == ESP_OK) {
    for (Tracked &t : msgs) {
      if (rx.identifier == t.id) t.heard++;
    }
  }
}

// ---- Once-a-second report ----

const char *gearName(uint8_t g) {
  switch (g) { case 1: return "P"; case 2: return "R"; case 3: return "N"; case 4: return "D"; default: return "invalid"; }
}

const char *stateName(uint8_t s) {
  switch (s) { case 1: return "off"; case 2: return "running"; case 3: return "driving"; case 4: return "charging"; default: return "unknown"; }
}

// Prints the bytes for the values on the same line (built fresh, so they always
// match), then the counts for the last second.
void printTail(const Tracked &t) {
  twai_message_t m = {};
  t.build(m);
  Serial.print("  | bytes");
  for (int i = 0; i < m.data_length_code; i++) Serial.printf(" %u", m.data[i]);
  if (SELF_TEST) Serial.printf("  | sent %u, heard back %u, failed %u\n", t.sent, t.heard, t.failed);
  else           Serial.printf("  | sent %u, failed %u\n", t.sent, t.failed);
}

void report(uint32_t now) {
  twai_status_info_t s;
  twai_get_status_info(&s);
  const char *bus = s.state == TWAI_STATE_RUNNING    ? "running"
                  : s.state == TWAI_STATE_BUS_OFF    ? "BUS-OFF"
                  : s.state == TWAI_STATE_RECOVERING ? "recovering"
                                                     : "stopped";
  Serial.printf("\n--- t %lu s, %s | CAN bus %s, tx errors %lu ---\n",
                (unsigned long)(now / 1000), phaseName, bus, (unsigned long)s.tx_error_counter);

  if (GEAR_FROM_BUTTONS) {
    Serial.printf("Buttons held now: P %s, R %s, N %s, D %s | gear %s%s\n",
                  buttonDown[0] ? "YES" : "no", buttonDown[1] ? "YES" : "no",
                  buttonDown[2] ? "YES" : "no", buttonDown[3] ? "YES" : "no", gearName(gear),
                  gear == 0 ? " (two pressed at once; press one to clear)" : " (last pressed)");
  }

  Serial.printf("102 VCU_state       gear %s, %s, pedal %.1f %%", gearName(gear), stateName(vehicleState), pedalPct);
  printTail(msgs[0]);
  Serial.printf("200 DI_state        %d rpm, %.1f Nm, %.1f V", rpm, torqueNm, packVolts);
  printTail(msgs[1]);
  Serial.printf("202 DI_temperature  hs %d, inlet %d, stator %d, inverter %d C", hsTempC, inletTempC, statorTempC, inverterTempC);
  printTail(msgs[2]);
  Serial.printf("300 BMS_info        %.2f V, cells %.3f-%.3f V, precharge %u", battVolts, cellMinVolts, cellMaxVolts, precharge);
  printTail(msgs[3]);
  Serial.printf("310 Buick_battery   charge %.1f %%, hottest cell %d C", chargePct, hottestCellC);
  printTail(msgs[4]);

  for (Tracked &t : msgs) { t.sent = t.failed = t.heard = 0; }

  // If wiring trouble knocked the controller off the bus, try to get back on.
  if (s.state == TWAI_STATE_BUS_OFF) twai_initiate_recovery();
  else if (s.state == TWAI_STATE_STOPPED) twai_start();
}

// ---- Setup and main loop ----

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println();
  Serial.printf("Fake VCU: messages 102, 200, 202, 300, 310 (%s)\n",
                SELF_TEST ? "self-test, No-ACK" : "normal mode");
  Serial.println(GEAR_FROM_BUTTONS ? "Gear from buttons: P GPIO32, R GPIO33, N GPIO25, D GPIO13"
                                   : "Gear from the 40 s drive cycle");
  if (GEAR_FROM_BUTTONS) {
    for (uint8_t pin : BUTTON_PIN) pinMode(pin, INPUT_PULLUP);
  }

  twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT(
      CAN_TX_PIN, CAN_RX_PIN, SELF_TEST ? TWAI_MODE_NO_ACK : TWAI_MODE_NORMAL);
  g.tx_queue_len = 10;
  g.rx_queue_len = 20;
  // Dynam: "Bitrate is usually 500 kbps" (Pulse Getting Started, rev Sep 22, 2026).
  // "Usually", so confirm the car's rate before the car test.
  twai_timing_config_t t = TWAI_TIMING_CONFIG_500KBITS();
  twai_filter_config_t f = TWAI_FILTER_CONFIG_ACCEPT_ALL();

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
  uint32_t now = millis();
  if (GEAR_FROM_BUTTONS) readButtons(now);
  updateScenario(now);
  for (Tracked &t : msgs) sendIfDue(t, now);
  countEchoes();
  if (now - lastReportMs >= 1000) {
    lastReportMs = now;
    report(now);
  }
  delay(1);
}
