// =============================================================================
//  blackmoon_relay_exerciser_v0_6.ino
//  Black Moon PRND shifter node - RELAY EXERCISER.
//  *** BENCH TOOL, NOT A STAGE. RELAY TERMINALS MUST BE EMPTY. NO CAN, NO VCU, NO WIFI. ***
//
//  Board:  Waveshare ESP32-S3-Relay-6CH  (build as "ESP32S3 Dev Module",
//          USB CDC On Boot: Enabled, arduino-esp32 3.3.10)
//
//  BEFORE FLASHING THIS SKETCH (PRD preconditions H1 and H2)
//    * Nothing may be connected to ANY relay screw terminal: COM, NO, NC, all
//      six channels. This sketch closes relay contacts. With the terminals
//      empty a closed contact is a click and a red LED and nothing else.
//    * Power from USB-C only. Nothing on the 7 to 36 V DC terminal.
//
//  Spec:      Tools/Relay-Exerciser/PRD.md
//  Decision:  Shared/Decisions/2026-09-23-relay-exerciser-bench-only.md
//             (the one-time narrowing of rule 6; it does NOT lift the stage 3
//             gate, and this sketch is NOT a stage 3 draft)
//
//  What it does
//    * Four momentary buttons (P R N D). A press closes its relay(s) AT ONCE on
//      the debounced press edge: no hold time, no arming blink (owner request,
//      v0.2). Two buttons down together: nothing fires. R is the same as the
//      others. This is NOT the stage button model; stages keep the 150 ms
//      arm-on-press hold from stage 1 v0.7.
//    * Gear to relay map (v0.6, owner request; v0.4 had P = CH1 + CH2):
//        P = CH1 + CH3 together    (GPIO 1 and GPIO 41, the Neutral relay)
//        R = CH2                   (GPIO 2)
//        N = CH3                   (GPIO 41)
//        D = CH4                   (GPIO 42)
//      HIGH = closed. A change of gear opens every closed relay, waits 25 ms
//      with everything open (break-before-make), then closes the new gear's
//      relay(s). Non-blocking. No timeout: held until another gear is
//      requested or serial x releases.
//      *** Park closing two relays is a BENCH DEMO ONLY. In the car CH1 and
//      CH3 are the VCU's Park and Neutral inputs; whether they may be asserted
//      together is a stage 3 question, not settled here. Stage 3 does not
//      take this map. ***
//    * The faceplate LED for a gear is SOLID while and only while that gear's
//      relay pin(s) are HIGH. In this tool "solid" means "coil energized",
//      which the sketch knows for certain from its own pins. It does NOT mean
//      "VCU confirmed" (rule 2): there is no VCU here. Never copy this render
//      rule into a stage sketch.
//    * One buzzer chirp when a gear is commanded closed. None on release.
//    * Onboard RGB steady BLUE. No stage sketch uses blue.
//    * Switch diagnostics (v0.3): every press logs settle time and bounce
//      count, every release logs held time.
//
//  What it never does
//    * Touch CH5 (GPIO 45, park brake NC in the car) or CH6 (GPIO 46). Both
//      are strapping pins. They have no define, no pinMode, no map entry.
//    * Touch CAN. No TWAI driver is installed. The transceiver may stay wired.
//    * WiFi, web page, OTA, simulated VCU, grace/confirm/stale/refusal logic.
//
//  Serial commands (115200, USB CDC)
//    ?        help
//    s        status: each relay's pin, commanded level, read-back level,
//             closed gear, BBM state, faceplate LEDs, uptime
//    x        release all gear relays now
//    1 2 3 4  select P R N D through the same break-before-make path as a
//             button press (1 closes CH1 and CH3)
//    c        cycle test: P, R, N, D, release, one second each, then stop
//    b        buzzer test chirp
//
//  Gear numbering is VCU native: 0=P 1=R 2=N 3=D.
//
//  v0.1 (2026-09-23): first version, written to PRD.md with the three open
//  questions accepted at their defaults. Passed bench test 7.
//  v0.2 (2026-09-23): relay closes on the press itself, no 150 ms hold.
//  v0.3 (2026-09-23): switch diagnostics in the [btn] log. No behaviour change.
//  v0.4 (2026-09-23): owner request: Park closes CH1 and CH2 together. Gear
//  to relay map is now a mask per gear; break-before-make opens every closed
//  relay before closing the new set. Bench demo only, see the note above.
//  v0.5 (2026-09-23): bug fix in the switch diagnostics only. Chatter after a
//  clean release used to set the "first contact" stamp and leave it set, so
//  the next real press logged a huge settle time and a wrong bounce count.
//  A low edge after 40 ms or more of high now starts a fresh measurement.
//  Relay and LED behaviour unchanged.
//  v0.6 (2026-09-23): owner request: Park closes CH1 and CH3 (the Neutral
//  relay) instead of CH1 and CH2. Mask change only. Bench demo only.
// =============================================================================

#include <Arduino.h>
#include <stdarg.h>

// ------------------------------------------------------------------ identity
#define FW_NAME     "blackmoon_relay_exerciser"
#define FW_VERSION  "0.6"
#define FW_STAGE    "BENCH TOOL, NOT A STAGE. RELAY TERMINALS MUST BE EMPTY. NO CAN, NO VCU, NO WIFI"

// ------------------------------------------------------------------ pins
#define PIN_BTN_P     4
#define PIN_BTN_R     5
#define PIN_BTN_N     6
#define PIN_BTN_D     7
#define PIN_LED_P     9
#define PIN_LED_R     10
#define PIN_LED_N     11
#define PIN_LED_D     12
#define PIN_BUZZER    21
#define PIN_RGB       38

// Gear relays. Waveshare schematic: GPIO -> 4.7 k -> PC817 opto -> coil
// driver, so HIGH closes the contact. Verified on the bench 2026-09-23.
#define PIN_RELAY_CH1  1
#define PIN_RELAY_CH2  2
#define PIN_RELAY_CH3  41
#define PIN_RELAY_CH4  42
// CH5 (GPIO 45) and CH6 (GPIO 46) are deliberately NOT defined. Both are
// ESP32-S3 strapping pins, CH5 is the park brake's NC contact in the car,
// and this tool has no business with either (PRD NG4, F14). Nothing in this
// file configures them; they stay high-impedance as at reset.

#define GEAROUT_ACTIVE_HIGH  1   // HIGH = closed (PRD F10). Proven by A11.
#define GEAROUT_HAS_NEUTRAL  1   // N has its own relay (CH3)

// ------------------------------------------------------------------ behaviour
#define DEBOUNCE_MS            40      // switch settle time; the only delay between finger and coil
#define LOGIC_TICK_MS          5
#define BBM_MS                 25      // all relays open for this long on a gear change (Build A GEARSEL_BBM_MS)
#define CYCLE_STEP_MS          1000    // cycle test dwell per step
#define SERIAL_WAIT_MS         2000

// ------------------------------------------------------------------ rendering
#define RENDER_TICK_MS         10
#define PWM_FREQ               2000    // one frequency for every LEDC channel
#define PWM_BITS               8
#define BUZZ_DUTY              128
#define CHIRP_ON_MS            60
#define CHIRP_GAP_MS           90
#define LEDC_CH_BUZZER         0       // own timer (ch 0/1 -> timer 0)
#define LEDC_CH_LED_BASE       2       // LEDs on ch 2..5 (timers 1..2)

// Per-gear "on" duty (0..255). Same table as stage 1 v0.7 so brightness on
// the bench is the same.
static const uint8_t LED_ON_DUTY[4] = { 255, 255, 255, 255 };   // P red, R yellow, N white, D green

// ------------------------------------------------------------------ types
enum Gear : uint8_t { GEAR_P = 0, GEAR_R = 1, GEAR_N = 2, GEAR_D = 3, GEAR_NONE = 0xFF };

// One relay channel. level is what this sketch last wrote to the pin.
struct RelayOut {
  uint8_t  pin;
  uint8_t  channel;          // 1..4, as printed on the board
  bool     level;            // true = pin HIGH = coil energized = closed
};

// What the panel should show. Logic writes, render task reads.
struct Display {
  uint8_t  closedGear;       // solid: this gear's relay pin(s) are HIGH, or GEAR_NONE
};

struct Button {
  uint8_t  pin;
  uint8_t  gear;
  bool     raw;
  bool     stable;
  uint32_t rawSinceMs;
  uint32_t firstLowMs;       // first raw LOW of the current press, 0 = none (diagnostic)
  uint16_t bounces;          // raw edges seen between first contact and the clean edge (diagnostic)
  uint32_t pressedAtMs;      // clean press edge, for the held-time log
  bool     fired;            // request issued, or press ignored, for this press
};

// ------------------------------------------------------------------ globals
static portMUX_TYPE g_lock = portMUX_INITIALIZER_UNLOCKED;

static const uint8_t LED_PINS[4] = { PIN_LED_P, PIN_LED_R, PIN_LED_N, PIN_LED_D };

// Relay index 0..3 = CH1..CH4.
static RelayOut g_relay[4] = {
  { PIN_RELAY_CH1, 1, false },
  { PIN_RELAY_CH2, 2, false },
  { PIN_RELAY_CH3, 3, false },
  { PIN_RELAY_CH4, 4, false },
};

// Which relays each gear closes, as a bit mask over relay index 0..3.
// v0.6: Park closes CH1 and CH3 (v0.4 was CH1 and CH2). BENCH DEMO ONLY (see header).
static const uint8_t GEAR_MASK[4] = {
  0b0101,   // P: CH1 + CH3
  0b0010,   // R: CH2
  0b0100,   // N: CH3
  0b1000,   // D: CH4
};

static Button g_btn[4] = {
  { PIN_BTN_P, GEAR_P, false, false, 0, 0, 0, 0, false },
  { PIN_BTN_R, GEAR_R, false, false, 0, 0, 0, 0, false },
  { PIN_BTN_N, GEAR_N, false, false, 0, 0, 0, 0, false },
  { PIN_BTN_D, GEAR_D, false, false, 0, 0, 0, 0, false },
};

static Display  g_display;

static uint8_t  g_closed       = GEAR_NONE;   // gear whose relay set is closed
static uint8_t  g_bbmTarget    = GEAR_NONE;   // gear waiting to close after the BBM gap
static uint32_t g_bbmOpenAtMs  = 0;           // when every relay went open
static volatile uint8_t g_chirpRequest = 0;
static uint32_t g_lastLogicMs  = 0;
static uint32_t g_changes      = 0;           // relay level changes since boot

// cycle test: P, R, N, D, release, one step per CYCLE_STEP_MS
static const uint8_t CYCLE_STEPS[5] = { GEAR_P, GEAR_R, GEAR_N, GEAR_D, GEAR_NONE };
static bool     g_cycleActive  = false;
static uint8_t  g_cycleStep    = 0;
static uint32_t g_cycleNextMs  = 0;

// ------------------------------------------------------------------ log
// Serial only. No ring buffer, no page. Only loop() logs; the render task never does.
static void logLine(const char *fmt, ...) {
  char buf[160];
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(buf, sizeof(buf), fmt, ap);
  va_end(ap);
  Serial.println(buf);
}

// ------------------------------------------------------------------ RGB helper
// Bench finding 2026-09-22: this board's WS2812 takes its bytes in RGB order,
// not the GRB order the core's rgbLedWrite() assumes. Swap R and G here so
// every colour in this file reads as written.
static void rgbWrite(uint8_t r, uint8_t g, uint8_t b) { rgbLedWrite(PIN_RGB, g, r, b); }

// ------------------------------------------------------------------ names
static const char *gearName(uint8_t v) {
  switch (v) { case 0: return "P"; case 1: return "R"; case 2: return "N"; case 3: return "D"; default: return "-"; }
}

// "CH1+CH2" style list of the relays in a gear's mask, for logs and status.
static const char *maskName(uint8_t gear) {
  static char buf[20];
  buf[0] = 0;
  if (gear > GEAR_D) return "-";
  for (int i = 0; i < 4; i++) {
    if (!(GEAR_MASK[gear] & (1 << i))) continue;
    if (buf[0]) strlcat(buf, "+", sizeof(buf));
    char one[6];
    snprintf(one, sizeof(one), "CH%u", g_relay[i].channel);
    strlcat(buf, one, sizeof(buf));
  }
  return buf;
}

// ------------------------------------------------------------------ render task
// Runs on its own so LED timing never depends on loop().
// Solid here means "coil energized" (tool meaning, PRD F16).
static void renderTask(void *) {
  uint8_t  chirpsLeft = 0;
  bool     chirpOn    = false;
  uint32_t chirpT     = 0;

  for (;;) {
    Display d;
    portENTER_CRITICAL(&g_lock);
    d = g_display;
    portEXIT_CRITICAL(&g_lock);

    uint32_t now = millis();

    // Solid follows the relay pins and nothing else (F15).
    for (uint8_t g = 0; g < 4; g++) {
      ledcWrite(LED_PINS[g], g == d.closedGear ? LED_ON_DUTY[g] : 0);
    }

    // buzzer: non-blocking chirp sequencer (only ever one chirp in this tool)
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

    vTaskDelay(pdMS_TO_TICKS(RENDER_TICK_MS));
  }
}

// ------------------------------------------------------------------ relays
static void chirp(uint8_t n) { g_chirpRequest = n; }

// The only place a relay pin is written. Every level change is logged with
// the gear it serves, channel, GPIO and level, so a capture proves the map
// and polarity (F21).
static void setRelay(uint8_t idx, bool closed, uint8_t forGear) {
  RelayOut &r = g_relay[idx];
  if (r.level == closed) return;
  r.level = closed;
#if GEAROUT_ACTIVE_HIGH
  digitalWrite(r.pin, closed ? HIGH : LOW);
#else
  digitalWrite(r.pin, closed ? LOW : HIGH);
#endif
  g_changes++;
  logLine("[relay] %s CH%u GPIO%u %s (%s)", gearName(forGear), r.channel, r.pin,
          closed ? "HIGH" : "LOW", closed ? "closed" : "open");
}

static void closeGear(uint8_t gear) {
  for (int i = 0; i < 4; i++)
    if (GEAR_MASK[gear] & (1 << i)) setRelay(i, true, gear);
  g_closed = gear;
  chirp(1);
}

// Opens every relay, whatever the bookkeeping says. Logged against the gear
// that was closed (or "-" if none).
static void openAll(uint8_t wasGear) {
  for (int i = 0; i < 4; i++) setRelay(i, false, wasGear);
  g_closed = GEAR_NONE;
}

// Every request goes through here: buttons, serial 1..4, and the cycle test.
// At most one GEAR is ever closed. A change opens every closed relay, waits
// BBM_MS with everything open, then closes the new gear's relay set (F11).
static void requestGear(uint8_t gear, uint32_t now, const char *source) {
  if (gear == g_closed && g_bbmTarget == GEAR_NONE) {
    logLine("[req] %s from %s: already closed, nothing to do", gearName(gear), source);
    return;
  }
  if (g_bbmTarget != GEAR_NONE) {
    // Everything is already open and the gap is running: just retarget.
    logLine("[req] %s from %s: replaces %s during the break", gearName(gear), source, gearName(g_bbmTarget));
    g_bbmTarget = gear;
    return;
  }
  if (g_closed != GEAR_NONE) {
    uint8_t was = g_closed;
    logLine("[req] %s from %s: open %s (%s) first", gearName(gear), source, gearName(was), maskName(was));
    openAll(was);
    g_bbmTarget   = gear;
    g_bbmOpenAtMs = now;
    logLine("[bbm] all open, %s (%s) closes in %d ms", gearName(gear), maskName(gear), BBM_MS);
    return;
  }
  logLine("[req] %s from %s: close %s now (nothing was closed)", gearName(gear), source, maskName(gear));
  closeGear(gear);
}

static void releaseAll(const char *source) {
  if (g_bbmTarget != GEAR_NONE) {
    logLine("[bbm] pending %s cancelled (%s)", gearName(g_bbmTarget), source);
    g_bbmTarget = GEAR_NONE;
  }
  if (g_closed != GEAR_NONE) logLine("[req] release %s (%s)", gearName(g_closed), source);
  else                       logLine("[req] release from %s: nothing was closed", source);
  openAll(g_closed);
}

// Finishes a break-before-make once the gap has elapsed. Timestamp compare,
// never delay() (N3).
static void relayTick(uint32_t now) {
  if (g_bbmTarget == GEAR_NONE) return;
  if ((int32_t)(now - g_bbmOpenAtMs) < BBM_MS) return;
  uint8_t g = g_bbmTarget;
  g_bbmTarget = GEAR_NONE;
  logLine("[bbm] gap %lu ms done", (unsigned long)(now - g_bbmOpenAtMs));
  closeGear(g);
}

// ------------------------------------------------------------------ cycle test
static void cycleStart(uint32_t now) {
  g_cycleActive = true;
  g_cycleStep   = 0;
  g_cycleNextMs = now;
  logLine("[cycle] start: P R N D release, %d ms each", CYCLE_STEP_MS);
}

static void cycleStop(const char *why) {
  if (!g_cycleActive) return;
  g_cycleActive = false;
  logLine("[cycle] stopped: %s", why);
}

static void cycleTick(uint32_t now) {
  if (!g_cycleActive) return;
  if ((int32_t)(now - g_cycleNextMs) < 0) return;
  uint8_t step = CYCLE_STEPS[g_cycleStep];
  if (step == GEAR_NONE) releaseAll("cycle");
  else                   requestGear(step, now, "cycle");
  g_cycleStep++;
  g_cycleNextMs = now + CYCLE_STEP_MS;
  if (g_cycleStep >= sizeof(CYCLE_STEPS)) {
    g_cycleActive = false;
    logLine("[cycle] done");
  }
}

// ------------------------------------------------------------------ buttons
// Debounce only. Same 40 ms as every stage sketch; the hold timer is gone.
// v0.3 diagnostics: a clean switch settles in DEBOUNCE_MS + one tick with
// zero bounces. A switch that chatters keeps resetting the timer and shows a
// long settle time and a bounce count. Compare the four gears.
static void pollButtons(uint32_t now) {
  for (int i = 0; i < 4; i++) {
    Button &b = g_btn[i];
    bool r = digitalRead(b.pin) == LOW;
    if (r != b.raw) {
      uint32_t prevEdgeMs = b.rawSinceMs;
      b.raw = r; b.rawSinceMs = now;
      if (!b.stable) {                   // not yet a clean press
        if (r) {
          // A low edge after a quiet high of DEBOUNCE_MS or more is a new
          // press. A shorter high was chatter inside the same press.
          if (b.firstLowMs == 0 || now - prevEdgeMs >= DEBOUNCE_MS) { b.firstLowMs = now; b.bounces = 0; }
          else b.bounces++;
        } else if (b.firstLowMs) {
          b.bounces++;
        }
      }
    }
    if (r != b.stable && now - b.rawSinceMs >= DEBOUNCE_MS) {
      b.stable = r;
      if (r) {
        b.fired       = false;           // new press, not yet acted on
        b.pressedAtMs = now;
        logLine("[btn] %s down: settled %lu ms after first contact, %u bounces",
                gearName(b.gear), (unsigned long)(now - b.firstLowMs), b.bounces);
      } else {
        logLine("[btn] %s up after %lu ms held", gearName(b.gear), (unsigned long)(now - b.pressedAtMs));
        b.firstLowMs = 0;
        b.bounces    = 0;
      }
    }
  }
}

// Fire on the press edge. One press = one request. Two or more buttons down
// at once: nothing fires until every button is released and pressed again.
static void handleButtons(uint32_t now) {
  int pressed = 0;
  for (int i = 0; i < 4; i++) if (g_btn[i].stable) pressed++;

  if (pressed > 1) {
    bool ignored = false;
    for (int i = 0; i < 4; i++) {
      if (g_btn[i].stable && !g_btn[i].fired) ignored = true;
      g_btn[i].fired = true;
    }
    if (ignored) logLine("[btn] more than one button down: ignored, nothing sent");
    return;
  }

  for (int i = 0; i < 4; i++) {
    Button &b = g_btn[i];
    if (!b.stable || b.fired) continue;
    b.fired = true;
    cycleStop("button press");
    requestGear(b.gear, now, "button");
  }
}

// ------------------------------------------------------------------ display
static void updateDisplay() {
  Display d;
  d.closedGear = g_closed;
  portENTER_CRITICAL(&g_lock);
  g_display = d;
  portEXIT_CRITICAL(&g_lock);
}

// ------------------------------------------------------------------ serial
static void printPinTable() {
  Serial.println("  Gear relays (HIGH = closed):");
  for (int g = 0; g < 4; g++) {
    Serial.printf("    %s  %s  (", gearName(g), maskName(g));
    bool first = true;
    for (int i = 0; i < 4; i++) {
      if (!(GEAR_MASK[g] & (1 << i))) continue;
      Serial.printf("%sGPIO%u", first ? "" : ", ", g_relay[i].pin);
      first = false;
    }
    Serial.println(")");
  }
  Serial.println("    P closing two relays is a BENCH DEMO. Not the car map. Not for stage 3.");
  Serial.println("    CH5 (GPIO45) and CH6 (GPIO46): never configured, never driven");
}

static void printHelp() {
  Serial.println();
  Serial.println("Commands (relay exerciser):");
  Serial.println("  ?        help");
  Serial.println("  s        status");
  Serial.println("  x        release all gear relays");
  Serial.println("  1 2 3 4  select P R N D through break-before-make (1 = CH1+CH3)");
  Serial.println("  c        cycle test: P R N D release, one second each");
  Serial.println("  b        buzzer test chirp");
  Serial.printf ("Buttons: press any gear and its relay(s) close at once (%d ms debounce, no hold). Two down together: ignored.\n",
                 DEBOUNCE_MS);
  Serial.printf ("Gear change: open all, %d ms all open, close. No timeout: x or another gear releases.\n", BBM_MS);
  Serial.println();
}

static void printBanner() {
  Serial.println();
  Serial.println("=====================================================");
  Serial.printf ("  %s v%s\n", FW_NAME, FW_VERSION);
  Serial.printf ("  %s\n", FW_STAGE);
  Serial.println("  *** EVERY RELAY SCREW TERMINAL MUST BE EMPTY. USB-C POWER ONLY. ***");
  printPinTable();
  Serial.println("  Faceplate LED solid = that gear's relay coil(s) energized (pin HIGH).");
  Serial.println("  It does NOT mean VCU confirmed. There is no VCU here.");
  Serial.println("  Gear numbering: VCU native 0=P 1=R 2=N 3=D");
  Serial.println("=====================================================");
}

static void printState(uint32_t now) {
  Display d;
  portENTER_CRITICAL(&g_lock);
  d = g_display;
  portEXIT_CRITICAL(&g_lock);
  Serial.println();
  Serial.println("relays:  ch   gpio  written  read-back  contact");
  for (int i = 0; i < 4; i++) {
    const RelayOut &r = g_relay[i];
    int rb = digitalRead(r.pin);       // OUTPUT on this core keeps the input buffer on, so this reads the pad
    Serial.printf("         CH%u  %-4u  %-7s  %-9s  %s\n", r.channel, r.pin,
                  r.level ? "HIGH" : "LOW", rb ? "HIGH" : "LOW", r.level ? "CLOSED" : "open");
  }
  Serial.printf("closed:  %s%s%s%s\n", gearName(g_closed),
                g_closed == GEAR_NONE ? " (none)" : " (", g_closed == GEAR_NONE ? "" : maskName(g_closed),
                g_closed == GEAR_NONE ? "" : ")");
  if (g_bbmTarget != GEAR_NONE)
    Serial.printf("bbm:     all open, %s closes in %ld ms\n", gearName(g_bbmTarget),
                  (long)BBM_MS - (long)(now - g_bbmOpenAtMs));
  else
    Serial.println("bbm:     idle");
  Serial.printf("cycle:   %s\n", g_cycleActive ? "running" : "idle");
  Serial.print ("leds:    ");
  for (int g = 0; g < 4; g++)
    Serial.printf("%s=%s ", gearName(g), g == d.closedGear ? "solid" : "dark");
  Serial.println();
  Serial.print ("buttons: ");
  for (int i = 0; i < 4; i++) Serial.printf("%s=%d ", gearName(g_btn[i].gear), g_btn[i].stable);
  Serial.println();
  Serial.printf("changes: %lu relay level changes since boot\n", (unsigned long)g_changes);
  Serial.printf("uptime:  %lu s\n", (unsigned long)(now / 1000));
  Serial.println();
}

static void handleCommand(char c, uint32_t now) {
  switch (c) {
    case '?': case 'h': printHelp(); break;
    case 's': printState(now); break;
    case 'x': logLine("[serial] x"); cycleStop("serial x"); releaseAll("serial"); break;
    case '1': logLine("[serial] 1"); cycleStop("serial 1"); requestGear(GEAR_P, now, "serial"); break;
    case '2': logLine("[serial] 2"); cycleStop("serial 2"); requestGear(GEAR_R, now, "serial"); break;
    case '3': logLine("[serial] 3"); cycleStop("serial 3"); requestGear(GEAR_N, now, "serial"); break;
    case '4': logLine("[serial] 4"); cycleStop("serial 4"); requestGear(GEAR_D, now, "serial"); break;
    case 'c': logLine("[serial] c"); cycleStart(now); break;
    case 'b': chirp(1); logLine("[buzz] test chirp (serial)"); break;
    default: break;                    // line endings and anything else are ignored
  }
}

static void handleSerial(uint32_t now) {
  while (Serial.available()) handleCommand((char)Serial.read(), now);
}

// ------------------------------------------------------------------ arduino
void setup() {
  // F4: relay pins LOW before they become outputs, so the change from
  // high-impedance to output can never pulse a coil. No gear at boot.
  for (int i = 0; i < 4; i++) {
    digitalWrite(g_relay[i].pin, LOW);
    pinMode(g_relay[i].pin, OUTPUT);
    digitalWrite(g_relay[i].pin, LOW);
    g_relay[i].level = false;
  }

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

  g_display.closedGear = GEAR_NONE;

  Serial.begin(115200);
  uint32_t t0 = millis();
  while (!Serial && millis() - t0 < SERIAL_WAIT_MS) delay(10);

  printBanner();
  printHelp();
  logLine("[boot] %s v%s  relays CH1-4 LOW (all open), no gear asserted", FW_NAME, FW_VERSION);

  rgbWrite(0, 0, 10);                  // steady BLUE: no stage sketch uses blue (F6)

  xTaskCreatePinnedToCore(renderTask, "render", 4096, nullptr, 2, nullptr, 1);
}

void loop() {
  uint32_t now = millis();
  handleSerial(now);
  if (now - g_lastLogicMs >= LOGIC_TICK_MS) {
    g_lastLogicMs = now;
    pollButtons(now);
    handleButtons(now);
    relayTick(now);
    cycleTick(now);
    updateDisplay();
  }
  delay(1);
}
