// =============================================================================
//  blackmoon_shifter_stage2_v0_5.ino
//  Black Moon PRND shifter node — Stage 2: faceplate driven by REAL CAN3 truth.
//
//  Board:  Waveshare ESP32-S3-Relay-6CH  (build as "ESP32S3 Dev Module",
//          USB CDC On Boot: Enabled, arduino-esp32 3.3.10)
//  Bus:    AEM VCU275 CAN3, 500 kbps, terminated at the VCU.
//          SN65HVD230 on GPIO 15 (TX -> D) / 16 (RX <- R). Remove the 120R.
//
//  What it does
//    * Everything stage 1 did on the faceplate: arm-on-press buttons (LED
//      blinks at once, request sent after PRESS_HOLD_MS held alone, a second
//      button cancels; R the same as the others by decision, see
//      shared/decisions/2026-09-22-reverse-hold-same-as-other-gears.md), LEDs from a render task, buzzer chirps.
//    * TWAI in LISTEN_ONLY. Reads 0x2F0A000 (M100) and lights the LED for
//      the gear the VCU CONFIRMS. Solid means confirmed and nothing else.
//    * No 0x2F0A000 for 3 s -> all four pulse dimly, RGB red.
//      Stale truth is unknown, never last-known.
//
//  What it never does
//    * Touch a relay pin. GPIO 1/2/41/42/45/46 are left high-impedance.
//      A button press is logged as a request and nothing else happens. To
//      see a confirmation in this stage, shift the VCU by its existing path
//      within the grace window.
//    * Transmit on CAN.
//    * Simulate anything. The stage-1 sim VCU does not exist in this file.
//
//  Serial commands (115200, USB CDC)
//    d   raw dump of the last 0x2F0A000 with bit fields
//    b   buzzer test (one chirp)
//    ?   print state
//    h   help
//
//  Gear numbering is VCU native: 0=P 1=R 2=N 3=D.
//
//  v0.5 (2026-09-23): mirrors stage 1 v0.7. The confirmed gear's LED goes
//  DARK while another gear is armed or requested, so only the new gear
//  blinks; it returns solid on cancel or refusal. Owner decision:
//  shared/decisions/2026-09-23-confirmed-led-dark-while-requesting.md
// =============================================================================

#include <Arduino.h>
#include "driver/twai.h"

// ------------------------------------------------------------------ identity
#define FW_NAME     "blackmoon_shifter_stage2"
#define FW_VERSION  "0.5"
#define FW_STAGE    "2 (CAN truth) - RELAYS NOT DRIVEN - CAN LISTEN_ONLY"

// ------------------------------------------------------------------ pins
#define PIN_BTN_P     4
#define PIN_BTN_R     5
#define PIN_BTN_N     6
#define PIN_BTN_D     7
#define PIN_LED_P     9
#define PIN_LED_R     10
#define PIN_LED_N     11
#define PIN_LED_D     12
// GPIO 13 is spare. The faceplate has four LEDs; a fault is all four flashing.
#define PIN_CAN_TX    15
#define PIN_CAN_RX    16
#define PIN_BUZZER    21
#define PIN_RGB       38

// Relays CH1..CH6 = GPIO 1, 2, 41, 42, 45, 46. Not referenced in this stage.

// ------------------------------------------------------------------ CAN
#define CAN_BITRATE            500000UL
#define CAN_RX_QUEUE_LEN       64
#define VCU_ID_STATE           0x2F0A000UL   // M100: Run/Drive mode, OPState, Start_Safe

// ------------------------------------------------------------------ behaviour
#define DEBOUNCE_MS            40
#define PRESS_HOLD_MS          150     // every gear: held this long, alone, before the request goes out
#define REVERSE_HOLD_MS        PRESS_HOLD_MS  // was 600. Owner decision 2026-09-22: R behaves like the others.
                                              // shared/decisions/2026-09-22-reverse-hold-same-as-other-gears.md
#define GRACE_MS               1500    // requested -> confirmed window
#define STALE_MS               3000    // no truth for this long = unknown
#define HAZARD_MS              2000    // all four LEDs flash this long after a refusal
#define GATE_ON_START_SAFE     1       // 1: D/R press with Start_Safe=0 is refused locally
#define LOGIC_TICK_MS          5
#define STATUS_PERIOD_MS       5000
#define SERIAL_WAIT_MS         2000

// ------------------------------------------------------------------ rendering
#define BLINK_FAST_MS          150     // half-period: 150 on / 150 off
#define PULSE_PERIOD_MS        600
#define RENDER_TICK_MS         10
#define PWM_FREQ               2000    // one frequency for every LEDC channel
#define PWM_BITS               8
#define LED_ON_DUTY            255
#define LED_PULSE_MAX_DUTY     80      // dim pulse for "unknown"
#define BUZZ_DUTY              128
#define CHIRP_ON_MS            60
#define CHIRP_GAP_MS           90
#define LEDC_CH_BUZZER         0       // own timer (ch 0/1 -> timer 0)
#define LEDC_CH_LED_BASE       2       // LEDs on ch 2..5 (timers 1..2)

// ------------------------------------------------------------------ types
enum Gear : uint8_t { GEAR_P = 0, GEAR_R = 1, GEAR_N = 2, GEAR_D = 3, GEAR_NONE = 0xFF };

// What the VCU says. Written only by the CAN task.
struct Truth {
  uint8_t  gear;        // GEAR_* or GEAR_NONE (field outside 0..3)
  uint8_t  driveModeRaw;
  bool     startSafe;
  uint8_t  opState;
  uint8_t  runMode;
  uint8_t  mc1Enable;
  uint32_t lastMs;      // millis() of last frame, 0 = never
  uint32_t frames;
  uint8_t  raw[8];
};

// What the panel should show. Logic writes, render task reads.
struct Display {
  uint8_t   confirmedGear;   // solid, or GEAR_NONE
  uint8_t   requestedGear;   // fast blink, or GEAR_NONE
  uint8_t   armedGear;       // fast blink: button held, request not yet sent
  bool      stale;           // all four pulse dimly (truth unknown)
  bool      hazard;          // all four flash hard: refused, expired, or not-ready press
  bool      notReady;        // Start_Safe = 0: RGB amber, D/R requests refused locally
  bool      healthy;         // RGB
};

struct Button {
  uint8_t  pin;
  uint8_t  gear;
  bool     raw;
  bool     stable;
  uint32_t rawSinceMs;
  uint32_t pressedAtMs;
  bool     fired;            // request issued, or press cancelled, for this press
};

// ------------------------------------------------------------------ globals
static portMUX_TYPE   g_lock = portMUX_INITIALIZER_UNLOCKED;
static twai_handle_t  g_can  = nullptr;

static const uint8_t LED_PINS[4] = { PIN_LED_P, PIN_LED_R, PIN_LED_N, PIN_LED_D };

static Button g_btn[4] = {
  { PIN_BTN_P, GEAR_P, false, false, 0, 0, false },
  { PIN_BTN_R, GEAR_R, false, false, 0, 0, false },
  { PIN_BTN_N, GEAR_N, false, false, 0, 0, false },
  { PIN_BTN_D, GEAR_D, false, false, 0, 0, false },
};

static Truth    g_truth;
static Display  g_display;

static uint8_t  g_pending      = GEAR_NONE;
static uint32_t g_pendingMs    = 0;
static uint32_t g_refusedUntil = 0;
static uint8_t  g_armedGear    = GEAR_NONE;   // sole button down, hold not yet reached
static volatile uint8_t g_chirpRequest = 0;
static uint32_t g_lastLogicMs  = 0;
static uint32_t g_lastStatusMs = 0;
static bool     g_lastStale    = true;
static bool     g_printedOnce  = false;
static Truth    g_lastPrinted;

// ------------------------------------------------------------------ RGB helper
// Bench finding 2026-09-22: this board's WS2812 takes its bytes in RGB order,
// not the GRB order the core's rgbLedWrite() assumes. Writing pure red lit the
// LED green. Swap R and G here so every colour in this file reads as written.
static void rgbWrite(uint8_t r, uint8_t g, uint8_t b) { rgbLedWrite(PIN_RGB, g, r, b); }

// ------------------------------------------------------------------ names
static const char *gearName(uint8_t v) {
  switch (v) { case 0: return "P"; case 1: return "R"; case 2: return "N"; case 3: return "D"; default: return "-"; }
}

static uint32_t holdMsFor(uint8_t gear) {
  return gear == GEAR_R ? REVERSE_HOLD_MS : PRESS_HOLD_MS;
}
static const char *runName(uint8_t v) {
  switch (v) { case 0: return "Standby"; case 1: return "Indirect"; case 2: return "Direct"; default: return "?"; }
}
static const char *opName(uint8_t v) {
  switch (v) {
    case 0: return "VCU Off";          case 1: return "Wait Ign Sw";
    case 2: return "Wait PreCharge";   case 3: return "PreCharge";
    case 4: return "HV Increase Chk";  case 5: return "Main Closed";
    case 6: return "PreCharge Done";   case 7: return "Discharge";
    case 8: return "PreCharge Fault";  case 9: return "Contactors Open";
    default: return "?";
  }
}

// ------------------------------------------------------------------ CAN
// A floating TXD can read as dominant and jam the bus. Hold it recessive
// before install; the driver remaps the pin. In LISTEN_ONLY the controller
// never drives it anyway.
static void parkTxRecessive() {
  pinMode(PIN_CAN_TX, OUTPUT);
  digitalWrite(PIN_CAN_TX, HIGH);
}

static bool canStart() {
  twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT(
      (gpio_num_t)PIN_CAN_TX, (gpio_num_t)PIN_CAN_RX, TWAI_MODE_LISTEN_ONLY);
  g.controller_id = 0;
  g.rx_queue_len  = CAN_RX_QUEUE_LEN;
  twai_timing_config_t t = TWAI_TIMING_CONFIG_500KBITS();
  twai_filter_config_t f = TWAI_FILTER_CONFIG_ACCEPT_ALL();
  if (twai_driver_install_v2(&g, &t, &f, &g_can) != ESP_OK) return false;
  if (twai_start_v2(g_can) != ESP_OK) {
    twai_driver_uninstall_v2(g_can);
    g_can = nullptr;
    return false;
  }
  return true;
}

// Big-endian frame. Within byte N, mask = 1 << (startbit - 8N).
// Reads the full 4-bit Drive_Mode_State. Not the Build A one-bit decode.
static void canTask(void *) {
  twai_message_t m;
  for (;;) {
    if (twai_receive_v2(g_can, &m, pdMS_TO_TICKS(20)) != ESP_OK) continue;
    if (!m.extd || m.rtr) continue;
    if (m.identifier != VCU_ID_STATE || m.data_length_code < 4) continue;

    uint8_t runMode   =  m.data[1]       & 0x03;
    uint8_t driveMode = (m.data[1] >> 2) & 0x0F;
    uint8_t opState   = (m.data[2] >> 2) & 0x3F;
    uint8_t mc1Enable = (m.data[3] >> 6) & 0x01;
    uint8_t startSafe = (m.data[3] >> 7) & 0x01;
    uint32_t now = millis();

    portENTER_CRITICAL(&g_lock);
    g_truth.driveModeRaw = driveMode;
    g_truth.gear         = driveMode <= GEAR_D ? driveMode : GEAR_NONE;
    g_truth.startSafe    = startSafe != 0;
    g_truth.opState      = opState;
    g_truth.runMode      = runMode;
    g_truth.mc1Enable    = mc1Enable;
    g_truth.lastMs       = now;
    g_truth.frames++;
    memcpy(g_truth.raw, m.data, 8);
    portEXIT_CRITICAL(&g_lock);
  }
}

static void canWatchdog() {
  if (!g_can) return;
  twai_status_info_t st;
  if (twai_get_status_info_v2(g_can, &st) != ESP_OK) return;
  if (st.state == TWAI_STATE_BUS_OFF)      twai_initiate_recovery_v2(g_can);
  else if (st.state == TWAI_STATE_STOPPED) twai_start_v2(g_can);
}

// ------------------------------------------------------------------ render task
// Runs on its own so blink timing never depends on loop(). A frozen blink
// looks solid, and solid means confirmed.
static void renderTask(void *) {
  uint8_t  chirpsLeft = 0;
  bool     chirpOn    = false;
  uint32_t chirpT     = 0;
  int8_t   rgbState   = -1;

  for (;;) {
    Display d;
    portENTER_CRITICAL(&g_lock);
    d = g_display;
    portEXIT_CRITICAL(&g_lock);

    uint32_t now    = millis();
    bool     fastOn = (now / BLINK_FAST_MS) & 1;
    uint32_t ph     = now % PULSE_PERIOD_MS;
    uint32_t half   = PULSE_PERIOD_MS / 2;
    uint32_t tri    = ph < half ? ph : (PULSE_PERIOD_MS - ph);
    uint8_t  pulse  = (uint8_t)((uint32_t)LED_PULSE_MAX_DUTY * tri / half);

    // v0.5: while a different gear is armed or requested, the confirmed
    // gear's LED is dark so exactly one LED (the new one) is blinking.
    bool changing = (d.requestedGear != GEAR_NONE) || (d.armedGear != GEAR_NONE);

    for (uint8_t g = 0; g < 4; g++) {
      uint32_t duty = 0;
      if (d.hazard)                      duty = fastOn ? LED_ON_DUTY : 0;   // hazards: all four
      else if (d.stale)                  duty = pulse;
      else if (g == d.requestedGear)     duty = fastOn ? LED_ON_DUTY : 0;   // sent, awaiting VCU
      else if (g == d.armedGear)         duty = fastOn ? LED_ON_DUTY : 0;   // held, not yet sent
      else if (g == d.confirmedGear && !changing) duty = LED_ON_DUTY; // solid only while nothing else is asked for
      ledcWrite(LED_PINS[g], duty);
    }

    // buzzer: non-blocking chirp sequencer
    if (chirpsLeft == 0 && g_chirpRequest) {
      chirpsLeft     = g_chirpRequest;
      g_chirpRequest = 0;
      chirpOn        = true;
      chirpT         = now;
      ledcWrite(PIN_BUZZER, BUZZ_DUTY);
    } else if (chirpsLeft) {
      if (chirpOn && now - chirpT >= CHIRP_ON_MS) {
        chirpOn = false; chirpT = now; chirpsLeft--;
        ledcWrite(PIN_BUZZER, 0);
      } else if (!chirpOn && chirpsLeft && now - chirpT >= CHIRP_GAP_MS) {
        chirpOn = true; chirpT = now;
        ledcWrite(PIN_BUZZER, BUZZ_DUTY);
      }
    }

    // RGB node health: green = truth fresh, amber = fresh but Start_Safe 0, red = stale.
    int8_t rs = !d.healthy ? 0 : (d.notReady ? 2 : 1);
    if (rs != rgbState) {
      rgbState = rs;
      if      (rs == 1) rgbWrite(0, 12, 0);  // fresh: green
      else if (rs == 2) rgbWrite(12, 5, 0);   // fresh, not shift-ready: amber
      else              rgbWrite(12, 0, 0);   // stale: red
    }

    vTaskDelay(pdMS_TO_TICKS(RENDER_TICK_MS));
  }
}

// ------------------------------------------------------------------ buttons
static void pollButtons(uint32_t now) {
  for (int i = 0; i < 4; i++) {
    Button &b = g_btn[i];
    bool r = digitalRead(b.pin) == LOW;
    if (r != b.raw) { b.raw = r; b.rawSinceMs = now; }
    if (r != b.stable && now - b.rawSinceMs >= DEBOUNCE_MS) {
      b.stable = r;
      if (r) {
        b.pressedAtMs = now;
        b.fired       = false;
      } else if (!b.fired) {
        Serial.printf("[btn] %s released after %lu ms, before the %lu ms hold: nothing sent\n",
                      gearName(b.gear), (unsigned long)(now - b.pressedAtMs), (unsigned long)holdMsFor(b.gear));
      }
    }
  }
}

// ------------------------------------------------------------------ shifter logic
static void chirp(uint8_t n) { g_chirpRequest = n; }

static bool truthIsStale(const Truth &t, uint32_t now) {
  return t.lastMs == 0 || (now - t.lastMs) > STALE_MS;
}

// Every request is exactly that. The VCU decides. In stage 2 the request
// goes nowhere but the log: there is no relay output until stage 3, and
// stage 3 is gated on bench test 2.
static void requestGear(uint8_t gear, uint32_t now, const char *source) {
  Truth t;
  portENTER_CRITICAL(&g_lock);
  t = g_truth;
  portEXIT_CRITICAL(&g_lock);

  if (truthIsStale(t, now)) {
    Serial.printf("[req] %s from %s: NOT SENT, truth stale\n", gearName(gear), source);
    g_refusedUntil = now + HAZARD_MS;
    chirp(2);
    return;
  }
  if (gear == t.gear && g_pending == GEAR_NONE) {
    Serial.printf("[req] %s from %s: already confirmed, ignored\n", gearName(gear), source);
    return;
  }
#if GATE_ON_START_SAFE
  if ((gear == GEAR_D || gear == GEAR_R) && !t.startSafe) {
    Serial.printf("[req] %s from %s: NOT SENT, Start_Safe=0\n", gearName(gear), source);
    g_refusedUntil = now + HAZARD_MS;
    chirp(2);
    return;
  }
#endif
  g_pending   = gear;
  g_pendingMs = now;
  chirp(1);
  Serial.printf("[req] %s from %s: logged (grace %d ms) - stage 2 has no relay output\n",
                gearName(gear), source, GRACE_MS);
}

// Arm-on-press. A press is armed (LED blinks) from its debounced edge until
// either its hold time passes with no other button down (request goes out),
// a second button joins (press cancelled), or it is released (nothing sent).
static void handleButtons(uint32_t now) {
  int pressed = 0;
  for (int i = 0; i < 4; i++) if (g_btn[i].stable) pressed++;

  if (pressed > 1) {                     // simultaneous presses are ignored
    bool cancelled = false;
    for (int i = 0; i < 4; i++) {
      if (g_btn[i].stable && !g_btn[i].fired) cancelled = true;
      g_btn[i].fired = true;             // nothing fires until every button is released and re-pressed
    }
    if (cancelled) Serial.println("[btn] more than one button down: press cancelled, nothing sent");
    g_armedGear = GEAR_NONE;
    return;
  }

  g_armedGear = GEAR_NONE;
  for (int i = 0; i < 4; i++) {
    Button &b = g_btn[i];
    if (!b.stable || b.fired) continue;
    if (now - b.pressedAtMs >= holdMsFor(b.gear)) {
      b.fired = true;
      requestGear(b.gear, now, b.gear == GEAR_R ? "button (held)" : "button");
    } else {
      g_armedGear = b.gear;              // seen, holding, not yet sent
    }
  }
}

static void reconcile(uint32_t now) {
  Truth t;
  portENTER_CRITICAL(&g_lock);
  t = g_truth;
  portEXIT_CRITICAL(&g_lock);

  bool stale = truthIsStale(t, now);
  if (stale != g_lastStale) {
    Serial.printf("[truth] %s\n", stale ? "STALE - panel shows unknown" : "fresh");
    g_lastStale = stale;
  }

  if (g_pending != GEAR_NONE) {
    if (!stale && t.gear == g_pending) {
      Serial.printf("[req] %s CONFIRMED by VCU after %lu ms\n", gearName(g_pending), (unsigned long)(now - g_pendingMs));
      g_pending = GEAR_NONE;
    } else if (now - g_pendingMs > GRACE_MS) {
      Serial.printf("[req] %s EXPIRED - VCU did not confirm within %d ms (VCU shows %s)\n",
                    gearName(g_pending), GRACE_MS, stale ? "stale" : gearName(t.gear));
      g_pending      = GEAR_NONE;
      g_refusedUntil = now + HAZARD_MS;
      chirp(2);
    }
  }

  Display d;
  d.stale         = stale;
  d.confirmedGear = (!stale && t.gear <= GEAR_D) ? t.gear : GEAR_NONE;
  d.requestedGear = g_pending;
  // Holding the gear that is already confirmed must not make its solid LED
  // blink: blinking means "not confirmed". Stale shows the unknown pulse only.
  d.armedGear     = (!stale && g_armedGear != d.confirmedGear) ? g_armedGear : GEAR_NONE;
  d.healthy       = !stale;
  d.hazard        = (int32_t)(g_refusedUntil - now) > 0;
  d.notReady      = !stale && !t.startSafe;

  portENTER_CRITICAL(&g_lock);
  g_display = d;
  portEXIT_CRITICAL(&g_lock);
}

// ------------------------------------------------------------------ serial
static void printHelp() {
  Serial.println();
  Serial.println("Commands (stage 2):");
  Serial.println("  d   raw dump of last 0x2F0A000 with bit fields");
  Serial.println("  b   buzzer test");
  Serial.println("  ?   state");
  Serial.println("  h   help");
  Serial.println();
}

static void printBanner() {
  Serial.println();
  Serial.println("=====================================================");
  Serial.printf ("  %s v%s\n", FW_NAME, FW_VERSION);
  Serial.printf ("  Stage %s\n", FW_STAGE);
  Serial.printf ("  CAN3 %lu bps on TX=%d RX=%d, mode LISTEN_ONLY\n",
                 (unsigned long)CAN_BITRATE, PIN_CAN_TX, PIN_CAN_RX);
  Serial.println("  Gear numbering: VCU native 0=P 1=R 2=N 3=D");
  Serial.println("=====================================================");
}

static void printBits(uint8_t v) {
  for (int b = 7; b >= 0; b--) Serial.print((v >> b) & 1 ? '1' : '0');
}

static void printRawDump(uint32_t now) {
  Truth t;
  portENTER_CRITICAL(&g_lock);
  t = g_truth;
  portEXIT_CRITICAL(&g_lock);
  Serial.println();
  if (!t.lastMs) { Serial.println("0x2F0A000: never received"); Serial.println(); return; }
  Serial.printf("0x2F0A000  age %lu ms  data:", (unsigned long)(now - t.lastMs));
  for (int b = 0; b < 8; b++) Serial.printf(" %02X", t.raw[b]);
  Serial.println();
  for (int b = 0; b < 4; b++) {
    Serial.printf("  d[%d] = ", b); printBits(t.raw[b]); Serial.printf("  (0x%02X)\n", t.raw[b]);
  }
  Serial.printf("  Run_Mode_State   = %u (%s)      d[1] & 0x03\n", t.runMode, runName(t.runMode));
  Serial.printf("  Drive_Mode_State = %u (%s)      (d[1] >> 2) & 0x0F\n", t.driveModeRaw, gearName(t.driveModeRaw));
  Serial.printf("  OPState          = %u (%s)      (d[2] >> 2) & 0x3F\n", t.opState, opName(t.opState));
  Serial.printf("  MC1Enable        = %u            (d[3] >> 6) & 1   (not a gear field)\n", t.mc1Enable);
  Serial.printf("  Start_Safe       = %u            (d[3] >> 7) & 1\n", t.startSafe);
  Serial.println();
}

static void printState(uint32_t now) {
  Truth   t;
  Display d;
  portENTER_CRITICAL(&g_lock);
  t = g_truth;
  d = g_display;
  portEXIT_CRITICAL(&g_lock);
  Serial.println();
  Serial.printf("truth:   gear %s (raw %u)  Start_Safe %d  OP %u (%s)  Run %u (%s)  frames %lu  age %ld ms  %s\n",
                gearName(t.gear), t.driveModeRaw, t.startSafe, t.opState, opName(t.opState),
                t.runMode, runName(t.runMode), (unsigned long)t.frames,
                t.lastMs ? (long)(now - t.lastMs) : -1L, d.stale ? "STALE" : "fresh");
  Serial.printf("panel:   confirmed %s  requested %s  armed %s  hazard %s  not-ready %d\n",
                gearName(d.confirmedGear), gearName(d.requestedGear), gearName(d.armedGear),
                d.hazard ? "FLASHING" : "off", d.notReady);
  Serial.printf("pending: %s%s\n", gearName(g_pending), g_pending != GEAR_NONE ? "" : " (none)");
  Serial.print ("buttons: ");
  for (int i = 0; i < 4; i++) Serial.printf("%s=%d ", gearName(g_btn[i].gear), g_btn[i].stable);
  Serial.println();
  twai_status_info_t st;
  if (g_can && twai_get_status_info_v2(g_can, &st) == ESP_OK) {
    Serial.printf("twai:    state %d  rx_missed %lu  bus_err %lu\n",
                  (int)st.state, (unsigned long)st.rx_missed_count, (unsigned long)st.bus_error_count);
  }
  Serial.println();
}

// One line whenever a decoded VCU field changes.
static void printTruthChanges(uint32_t now) {
  Truth t;
  portENTER_CRITICAL(&g_lock);
  t = g_truth;
  portEXIT_CRITICAL(&g_lock);
  if (!t.lastMs) return;
  bool changed = !g_printedOnce ||
                 t.driveModeRaw != g_lastPrinted.driveModeRaw ||
                 t.startSafe    != g_lastPrinted.startSafe    ||
                 t.opState      != g_lastPrinted.opState      ||
                 t.runMode      != g_lastPrinted.runMode      ||
                 t.mc1Enable    != g_lastPrinted.mc1Enable;
  if (!changed) return;
  Serial.printf("[%8.1f s] VCU Run=%u(%s) Gear=%u(%s) OP=%u(%s) MC1En=%u Start_Safe=%u\n",
                now / 1000.0f, t.runMode, runName(t.runMode), t.driveModeRaw, gearName(t.driveModeRaw),
                t.opState, opName(t.opState), t.mc1Enable, t.startSafe);
  g_lastPrinted = t;
  g_printedOnce = true;
}

static void handleSerial(uint32_t now) {
  while (Serial.available()) {
    char c = (char)Serial.read();
    switch (c) {
      case 'd': printRawDump(now); break;
      case 'b': chirp(1); break;
      case '?': printState(now); break;
      case 'h': printHelp(); break;
      default: break;
    }
  }
}

// ------------------------------------------------------------------ arduino
void setup() {
  parkTxRecessive();
  rgbWrite(0, 0, 0);

  for (int i = 0; i < 4; i++) pinMode(g_btn[i].pin, INPUT_PULLUP);

  // Buzzer gets its own timer; the four LEDs share timers 1..2 at one
  // frequency/resolution so no attach can re-time another channel.
  ledcAttachChannel(PIN_BUZZER, PWM_FREQ, PWM_BITS, LEDC_CH_BUZZER);
  ledcWrite(PIN_BUZZER, 0);
  for (int i = 0; i < 4; i++) {
    ledcAttachChannel(LED_PINS[i], PWM_FREQ, PWM_BITS, LEDC_CH_LED_BASE + i);
    ledcWrite(LED_PINS[i], 0);
  }

  memset(&g_truth, 0, sizeof(g_truth));
  g_truth.gear = GEAR_NONE;
  memset(&g_display, 0, sizeof(g_display));
  g_display.confirmedGear = GEAR_NONE;
  g_display.requestedGear = GEAR_NONE;
  g_display.armedGear     = GEAR_NONE;
  g_display.stale         = true;      // boot to unknown, pulse until the VCU is heard
  g_display.hazard        = false;
  g_display.notReady      = false;
  g_display.healthy       = false;

  Serial.begin(115200);
  uint32_t t0 = millis();
  while (!Serial && millis() - t0 < SERIAL_WAIT_MS) delay(10);
  printBanner();

  // Render first so the panel pulses "unknown" even if CAN fails to start.
  xTaskCreatePinnedToCore(renderTask, "render", 4096, nullptr, 2, nullptr, 1);

  if (!canStart()) {
    Serial.println("[CAN] driver install/start FAILED - panel stays in unknown");
  } else {
    Serial.println("[CAN] listening");
    xTaskCreatePinnedToCore(canTask, "can", 4096, nullptr, 3, nullptr, 0);
  }
  printHelp();
}

void loop() {
  uint32_t now = millis();
  handleSerial(now);
  if (now - g_lastLogicMs >= LOGIC_TICK_MS) {
    g_lastLogicMs = now;
    pollButtons(now);
    handleButtons(now);
    reconcile(now);
    printTruthChanges(now);
  }
  if (now - g_lastStatusMs >= STATUS_PERIOD_MS) {
    g_lastStatusMs = now;
    canWatchdog();
  }
  delay(1);
}
