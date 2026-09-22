// =============================================================================
//  blackmoon_shifter_stage1_v0_5.ino
//  Black Moon PRND shifter node — Stage 1: faceplate bring-up with a
//  SIMULATED VCU.  *** BENCH FIXTURE ONLY. NOT FOR THE VEHICLE. ***
//
//  Board:  Waveshare ESP32-S3-Relay-6CH  (build as "ESP32S3 Dev Module",
//          USB CDC On Boot: Enabled, arduino-esp32 3.3.10)
//
//  What it does
//    * Four momentary buttons (P R N D). Every press ARMS its gear: the LED
//      fast-blinks at once so the driver sees the press was seen. The request
//      goes out only when the button has been held for its hold time AND it
//      is still the only button down (PRESS_HOLD_MS; R is the same by decision).
//      A second button joining, or a release before the hold time, cancels
//      the press: blink stops, nothing sent, no chirp.
//    * Four gear LEDs on LEDC, rendered from a FreeRTOS task so a stalled
//      loop() can never freeze a blink into a fake "solid". There is no
//      separate fault LED: a fault is all four flashing together (hazards).
//    * Buzzer chirps: one = request sent, two = refused / not ready.
//    * Onboard RGB = node health. MAGENTA in this stage (never green), so a
//      stage-1 build is visually unmistakable from a real-truth build.
//    * A serial-driven simulated VCU stands in for CAN3 so the whole
//      request -> grace -> confirm / expire state machine can be exercised
//      on the bench before the transceiver is wired.
//
//  What it never does
//    * Touch a relay pin. GPIO 1/2/41/42/45/46 are left high-impedance.
//    * Touch CAN. No TWAI driver is installed in this stage.
//
//  Stage 2 DELETES the simulated VCU and replaces it with CAN3 truth.
//  It is not disabled with a flag; it does not exist in stage 2.
//
//  Serial commands (115200, USB CDC)
//    r   refuse the next request (sim VCU ignores it)
//    s   toggle sim Start_Safe
//    t   toggle sim truth alive (off -> frames stop -> panel goes stale in 3 s)
//    l   cycle sim latency 100 / 400 / 1200 ms
//    P R N D   force the sim VCU into a gear (VCU changed gear on its own)
//    1 2 3 4   inject a P/R/N/D request without hardware buttons
//              (bypasses debounce and the hold times)
//    b   buzzer test (one chirp)
//    ?   print state
//    h   help
//
//  Gear numbering is VCU native: 0=P 1=R 2=N 3=D.
//
//  v0.4 (2026-09-22): arm-on-press button model. v0.3 fired P/N/D on the
//  debounced press edge, so two buttons pressed "together" always sent the
//  first to settle, and R gave no feedback for its whole 600 ms hold.
//  v0.5 (2026-09-22): press hold 80 -> 150 ms (80 let a loose two-finger press
//  through); reverse hold removed, R = same hold as the others. Why:
//  shared/decisions/2026-09-22-reverse-hold-same-as-other-gears.md
// =============================================================================

#include <Arduino.h>

// ------------------------------------------------------------------ identity
#define FW_NAME     "blackmoon_shifter_stage1"
#define FW_VERSION  "0.5"
#define FW_STAGE    "1 (SIMULATED VCU - BENCH ONLY) - RELAYS NOT DRIVEN - NO CAN"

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
#define PIN_BUZZER    21
#define PIN_RGB       38

// Relays CH1..CH6 = GPIO 1, 2, 41, 42, 45, 46. Not referenced in this stage.

// ------------------------------------------------------------------ behaviour
#define DEBOUNCE_MS            40
#define PRESS_HOLD_MS          150     // every gear: held this long, alone, before the request goes out (80 ms let a two-finger press through)
#define REVERSE_HOLD_MS        PRESS_HOLD_MS  // was 600. Owner decision 2026-09-22: R behaves like the others.
                                              // shared/decisions/2026-09-22-reverse-hold-same-as-other-gears.md
#define GRACE_MS               1500    // requested -> confirmed window
#define STALE_MS               3000    // no truth for this long = unknown
#define HAZARD_MS              2000    // all four LEDs flash this long after a refusal
#define GATE_ON_START_SAFE     1       // 1: D/R press with Start_Safe=0 is refused locally
#define LOGIC_TICK_MS          5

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

// ------------------------------------------------------------------ sim VCU
#define SIM_FRAME_MS           100     // M100 cadence
#define SERIAL_WAIT_MS         2000

// ------------------------------------------------------------------ types
enum Gear : uint8_t { GEAR_P = 0, GEAR_R = 1, GEAR_N = 2, GEAR_D = 3, GEAR_NONE = 0xFF };

// What the VCU says. In stage 1 the sim writes this; in stage 2 the CAN task does.
struct Truth {
  uint8_t  gear;        // GEAR_* or GEAR_NONE
  bool     startSafe;
  uint8_t  opState;
  uint8_t  runMode;
  uint32_t lastMs;      // millis() of last frame, 0 = never
  uint32_t frames;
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

struct SimVcu {
  bool     alive;
  bool     startSafe;
  uint8_t  gear;
  uint32_t latencyMs;
  bool     refuseNext;
  uint8_t  pendingGear;
  uint32_t applyAtMs;
  uint32_t lastFrameMs;
};

// ------------------------------------------------------------------ globals
static portMUX_TYPE g_lock = portMUX_INITIALIZER_UNLOCKED;

static const uint8_t LED_PINS[4] = { PIN_LED_P, PIN_LED_R, PIN_LED_N, PIN_LED_D };

static Button g_btn[4] = {
  { PIN_BTN_P, GEAR_P, false, false, 0, 0, false },
  { PIN_BTN_R, GEAR_R, false, false, 0, 0, false },
  { PIN_BTN_N, GEAR_N, false, false, 0, 0, false },
  { PIN_BTN_D, GEAR_D, false, false, 0, 0, false },
};

static Truth    g_truth;
static Display  g_display;
static SimVcu   g_sim;

static uint8_t  g_pending      = GEAR_NONE;
static uint32_t g_pendingMs    = 0;
static uint32_t g_refusedUntil = 0;
static uint8_t  g_armedGear    = GEAR_NONE;   // sole button down, hold not yet reached
static volatile uint8_t g_chirpRequest = 0;
static uint32_t g_lastLogicMs  = 0;
static bool     g_lastStale    = true;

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

    for (uint8_t g = 0; g < 4; g++) {
      uint32_t duty = 0;
      if (d.hazard)                      duty = fastOn ? LED_ON_DUTY : 0;   // hazards: all four
      else if (d.stale)                  duty = pulse;
      else if (g == d.requestedGear)     duty = fastOn ? LED_ON_DUTY : 0;   // sent, awaiting VCU
      else if (g == d.armedGear)         duty = fastOn ? LED_ON_DUTY : 0;   // held, not yet sent
      else if (g == d.confirmedGear)     duty = LED_ON_DUTY;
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

    // RGB: stage 1 is a fixture, so "healthy" is MAGENTA, never green.
    // Amber = truth fresh but Start_Safe is 0 (the faceplate has no fault LED).
    int8_t rs = !d.healthy ? 0 : (d.notReady ? 2 : 1);
    if (rs != rgbState) {
      rgbState = rs;
      if      (rs == 1) rgbWrite(10, 0, 10);  // fresh: MAGENTA (fixture)
      else if (rs == 2) rgbWrite(12, 5, 0);   // fresh, not shift-ready: amber
      else              rgbWrite(12, 0, 0);   // stale: red
    }

    vTaskDelay(pdMS_TO_TICKS(RENDER_TICK_MS));
  }
}

// ------------------------------------------------------------------ sim VCU (stage 1 only)
static void simInit() {
  g_sim.alive       = true;
  g_sim.startSafe   = true;
  g_sim.gear        = GEAR_P;
  g_sim.latencyMs   = 400;
  g_sim.refuseNext  = false;
  g_sim.pendingGear = GEAR_NONE;
  g_sim.applyAtMs   = 0;
  g_sim.lastFrameMs = 0;
}

static void simReceiveRequest(uint8_t gear, uint32_t now) {
  if (g_sim.refuseNext) {
    g_sim.refuseNext = false;
    Serial.printf("[sim] request %s REFUSED (armed by 'r')\n", gearName(gear));
    return;
  }
  g_sim.pendingGear = gear;
  g_sim.applyAtMs   = now + g_sim.latencyMs;
  Serial.printf("[sim] request %s accepted, will confirm in %lu ms\n", gearName(gear), (unsigned long)g_sim.latencyMs);
}

// Emits a "frame" every SIM_FRAME_MS while alive. Writes Truth exactly the way
// the stage-2 CAN task will, so the logic above it is identical.
static void simTick(uint32_t now) {
  if (g_sim.pendingGear != GEAR_NONE && (int32_t)(now - g_sim.applyAtMs) >= 0) {
    g_sim.gear        = g_sim.pendingGear;
    g_sim.pendingGear = GEAR_NONE;
    Serial.printf("[sim] VCU now in %s\n", gearName(g_sim.gear));
  }
  if (!g_sim.alive) return;
  if (now - g_sim.lastFrameMs < SIM_FRAME_MS) return;
  g_sim.lastFrameMs = now;
  portENTER_CRITICAL(&g_lock);
  g_truth.gear      = g_sim.gear;
  g_truth.startSafe = g_sim.startSafe;
  g_truth.opState   = 5;   // Main Closed
  g_truth.runMode   = 2;   // Direct
  g_truth.lastMs    = now;
  g_truth.frames++;
  portEXIT_CRITICAL(&g_lock);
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

// Every request is exactly that. The VCU (here, the sim) decides.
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
  Serial.printf("[req] %s from %s: sent (grace %d ms)\n", gearName(gear), source, GRACE_MS);
  simReceiveRequest(gear, now);          // stage 1: the sim is the "wire"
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
  Serial.println("Commands (stage 1 sim VCU):");
  Serial.println("  r        refuse the next request");
  Serial.println("  s        toggle sim Start_Safe");
  Serial.println("  t        toggle sim truth alive (off -> stale in 3 s)");
  Serial.println("  l        cycle sim latency 100 / 400 / 1200 ms");
  Serial.println("  P R N D  force sim VCU gear");
  Serial.println("  1 2 3 4  inject P/R/N/D request (no debounce, no hold)");
  Serial.println("  b        buzzer test");
  Serial.println("  ?        state");
  Serial.println("  h        help");
  Serial.printf ("Buttons: hold any gear %d ms alone to send (R the same, by decision). A second button cancels.\n",
                 PRESS_HOLD_MS);
  Serial.println();
}

static void printBanner() {
  Serial.println();
  Serial.println("=====================================================");
  Serial.printf ("  %s v%s\n", FW_NAME, FW_VERSION);
  Serial.printf ("  Stage %s\n", FW_STAGE);
  Serial.println("  *** SIMULATED VCU. BENCH FIXTURE. NOT FOR VEHICLE. ***");
  Serial.println("  Gear numbering: VCU native 0=P 1=R 2=N 3=D");
  Serial.println("=====================================================");
}

static void printState(uint32_t now) {
  Truth   t;
  Display d;
  portENTER_CRITICAL(&g_lock);
  t = g_truth;
  d = g_display;
  portEXIT_CRITICAL(&g_lock);
  Serial.println();
  Serial.printf("truth:   gear %s  Start_Safe %d  frames %lu  age %ld ms  %s\n",
                gearName(t.gear), t.startSafe, (unsigned long)t.frames,
                t.lastMs ? (long)(now - t.lastMs) : -1L, d.stale ? "STALE" : "fresh");
  Serial.printf("panel:   confirmed %s  requested %s  armed %s  hazard %s  not-ready %d\n",
                gearName(d.confirmedGear), gearName(d.requestedGear), gearName(d.armedGear),
                d.hazard ? "FLASHING" : "off", d.notReady);
  Serial.printf("pending: %s%s\n", gearName(g_pending),
                g_pending != GEAR_NONE ? "" : " (none)");
  Serial.printf("sim:     alive %d  Start_Safe %d  gear %s  latency %lu ms  refuseNext %d  pending %s\n",
                g_sim.alive, g_sim.startSafe, gearName(g_sim.gear), (unsigned long)g_sim.latencyMs,
                g_sim.refuseNext, gearName(g_sim.pendingGear));
  Serial.print ("buttons: ");
  for (int i = 0; i < 4; i++) Serial.printf("%s=%d ", gearName(g_btn[i].gear), g_btn[i].stable);
  Serial.println();
  Serial.println();
}

static void handleSerial(uint32_t now) {
  while (Serial.available()) {
    char c = (char)Serial.read();
    switch (c) {
      case 'r': g_sim.refuseNext = true;  Serial.println("[sim] next request will be refused"); break;
      case 's': g_sim.startSafe = !g_sim.startSafe;
                Serial.printf("[sim] Start_Safe = %d\n", g_sim.startSafe); break;
      case 't': g_sim.alive = !g_sim.alive;
                Serial.printf("[sim] truth %s\n", g_sim.alive ? "alive" : "DEAD (frames stopped)"); break;
      case 'l': g_sim.latencyMs = g_sim.latencyMs == 100 ? 400 : (g_sim.latencyMs == 400 ? 1200 : 100);
                Serial.printf("[sim] latency = %lu ms\n", (unsigned long)g_sim.latencyMs); break;
      case 'P': g_sim.gear = GEAR_P; Serial.println("[sim] forced P"); break;
      case 'R': g_sim.gear = GEAR_R; Serial.println("[sim] forced R"); break;
      case 'N': g_sim.gear = GEAR_N; Serial.println("[sim] forced N"); break;
      case 'D': g_sim.gear = GEAR_D; Serial.println("[sim] forced D"); break;
      case '1': requestGear(GEAR_P, now, "serial"); break;
      case '2': requestGear(GEAR_R, now, "serial"); break;
      case '3': requestGear(GEAR_N, now, "serial"); break;
      case '4': requestGear(GEAR_D, now, "serial"); break;
      case 'b': chirp(1); break;
      case '?': printState(now); break;
      case 'h': printHelp(); break;
      default: break;
    }
  }
}

// ------------------------------------------------------------------ arduino
void setup() {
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
  g_display.stale         = true;      // boot to unknown
  g_display.hazard        = false;
  g_display.notReady      = false;
  g_display.healthy       = false;
  simInit();

  Serial.begin(115200);
  uint32_t t0 = millis();
  while (!Serial && millis() - t0 < SERIAL_WAIT_MS) delay(10);
  printBanner();
  printHelp();

  xTaskCreatePinnedToCore(renderTask, "render", 4096, nullptr, 2, nullptr, 1);
}

void loop() {
  uint32_t now = millis();
  handleSerial(now);
  simTick(now);
  if (now - g_lastLogicMs >= LOGIC_TICK_MS) {
    g_lastLogicMs = now;
    pollButtons(now);
    handleButtons(now);
    reconcile(now);
  }
  delay(1);
}
