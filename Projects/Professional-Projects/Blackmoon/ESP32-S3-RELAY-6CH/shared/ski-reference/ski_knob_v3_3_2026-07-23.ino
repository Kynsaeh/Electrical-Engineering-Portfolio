// ============================================================================
// ski_knob_v3_3.ino
// SKI Range Rover — rotary PRND selector — SEND-ONLY (supersedes v2_0)
//
// v2_4 — SMOOTH BIG LETTER via FreeFont. The compiler proved this GFX's
//   setFont() takes ONLY GFXfont (no u8g2 overload), so the big letter now uses
//   FreeSansBold24pt7b (Adafruit FreeFont, Helvetica/SF-like), integer-scaled to
//   fill the box. Renders through the exact same centeredVector/getTextBounds
//   path. Row + behavior + render architecture all unchanged. USE_VECTOR_BIG 0
//   still reverts the letter to the proven bitmap.
//
// v3_3 — BOUNDED RESEND (no more indefinite re-broadcast).
//   Found while checking this node against aem_node v1.9.8 + the gear-select
//   wiring doc. aem_node refuses a D<->R flip above 5 km/h; this node is
//   send-only so it never hears the refusal, and the old 500ms re-broadcast
//   re-issued the same gear forever. Each repeat is a FRESH request there
//   (pollGearSelect only no-ops a repeat that matches the CURRENTLY LATCHED
//   gear), so a refused shift sat pending and would fire by itself as soon as
//   the car dropped under 5 km/h. Now: one immediate send + 5 scheduled
//   repeats, then stop. Dropped-frame cover kept, latent command removed.
//   Also removes 80ms of blocking delay() from the commit path.
//   WIRE CONTRACT UNCHANGED — [0xD3,gear], codes 1/4/2/3, AemStatusMsg still
//   93 bytes. aem_node / info node / EAS node need NO reflash for this.
//
// v3_2 — PARK BREATHING OFF (and the likely cause of the 'scrolled screen').
//   PARK_BREATHE 0 makes currentPulse() flat and, importantly, disables the
//   periodic parked redraw branch entirely -- a parked knob now draws once
//   and sits completely still.
//   WHY THIS MAY ALSO FIX THE SHIFT: the breathing re-blitted the pill canvas
//   ~30x/sec forever while in Park. The v1.3 panel note in this same file
//   already documents the failure it provokes -- sustained canvas blits
//   starve the RGB scan-out of PSRAM bandwidth and 'the picture shifted
//   sideways'. BOUNCE_PX is already maxed, so idle redraws were the one
//   remaining continuous load. Removing them removes the provocation.
//   If the shift persists, next lever is PCLK_HZ (see note at the panel).
//   Geometry, colours, fonts, centring, behaviour: all unchanged.
//
// v3_1 — EXACT LETTER CENTRING (looks only, ZERO behaviour change).
//   The big letter sat slightly off centre. Cause: centring on the box from
//   getTextBounds(), which is the ADVANCE box (includes side bearings), not
//   the ink. Our glyphs have unequal bearings, so each letter was off by a
//   DIFFERENT amount (P -2.5px, R -3.5px, N 0px, D -2.0px) — which is why it
//   read as 'not quite centred' rather than a uniform shift.
//   Now centres on the glyph's own ink box read from the GFXfont. Simulated
//   for all four letters in both fonts: max residual 0.5px (integer rounding
//   on odd widths), identical treatment for every glyph.
//   Only centeredVector() changed. Geometry, colours, fonts, behaviour: same.
//
// v3_0 — RING CONTINUITY (looks only, ZERO behaviour change).
//   The pill was still clipping the outer ring. Root cause: ringArcs() skips
//   any point under a canvas RECTANGLE, and the pill's canvas is bigger than
//   the visible rounded pill — at 340x150 @ y=76 its corners reached radius
//   252, well outside the innermost ring (217). Narrowing (340->280),
//   shortening (150->140), lowering (76->110) and compressing the ring stack
//   pulls that rect to radius 206 vs an innermost ring at 219.
//   VERIFIED by sweeping all four rings: 0.0% of every ring now falls under a
//   canvas — the rings are fully continuous, nothing cuts them.
//   ROW_CV_W decoupled from BOX_W so the filmstrip kept its width.
//
// v2_9 — BALANCE + RING RADIUS + COLOUR (looks only, ZERO behaviour change).
//   Driven by a bench photo of v2.7 on the real panel:
//   * Composition: pill was jammed against the top rim with ~90px of dead
//     space beneath it. BOX_Y 44->76, ROW_Y 330->320 closes the gap to 46px
//     and centres the pill/row pair on the dial.
//   * Rings pushed out (new RING_R) — R_SCREEN 215 is well inside this
//     panel's real visible radius (~236), so they were floating mid-face.
//     Hidden-behind-canvas fraction drops from ~31-47% to ~6-12%.
//   * Engaged green deepened (79,228,151)->(44,146,98) with a near-black
//     letter; the old mint was near max saturation and blew out.
//   Fonts unchanged from v2.8 (native size, no integer scaling).
//   Row is still the sliding filmstrip — a fixed PRND arc around the rim is
//   a separate project: Arduino_GFX only rotates text in 90 degree steps, so
//   curved letters need per-glyph rotated blitting in the flicker-critical
//   row canvas. Not a tweak; deliberately not bundled here.
//
// v2_8 — NATIVE-SIZE FONTS + RING FIX (looks only, ZERO behaviour change).
//   * Fonts are no longer integer-scaled. v2.7 drew a 24pt font at
//     setTextSize(3), which triples every jagged edge. These are generated
//     at final size (102px hero / 64px row) and drawn at setTextSize(1):
//     same size on screen, ~3x the edge detail. Still 1-bit, no AA.
//     Two families included, switch with FONT_FAMILY_HELV.
//   * Ring no longer gets chopped by the row. The canvases are opaque and
//     fillScreen(BLACK) each redraw, so drawCircle() was being painted over.
//     ringArcs() now skips points that fall under a canvas, so the ring
//     reads as passing BEHIND the pill and the row strip.
//   * Canvas geometry #defines moved above drawStaticBase so ringArcs can
//     see the rectangles. Canvas objects themselves unmoved.
//
// v2_7 — POLISH PASS 1 (looks only, ZERO behaviour change).
//   * P-R-N-D row now uses the SAME FreeFont as the big letter at a smaller
//     scale (ROW_FONT_SCALE) — kills the last pixelated text. No new font
//     file needed; it reuses FreeSansBold24pt7b.h already in the folder.
//   * Engaged gear box: flat rounded PILL (BOX_R) instead of the 3-piece
//     gradient + 16px corners. Candidate state is now the same pill shape
//     as a hollow outline instead of a dashed square.
//   * Perimeter rings added in drawStaticBase() to tie the round face
//     together. Static layer only — repainted on full redraw, never during
//     a gear change, so the flicker-free hot path is untouched.
//   Render architecture, canvases, send-only logic, wire contract: UNCHANGED.
//   Still 1-bit edges (no AA) — feathered edges is a later, separate call.
//
// v2_6 — FONT INCLUDE FIX. v2.5 shipped broken: an edit script matched a copy
//   of the font include inside this comment block and spliced out the real
//   include block, deleting Arduino_GFX_Library.h (every GFX type vanished).
//   This file is v2.4 with ONLY the font include changed to quoted form.

#include <Wire.h>
#include <Arduino_GFX_Library.h>
// v2.6 FONT INCLUDE — quoted, NOT <Fonts/...>. The Arduino IDE only puts a
// library on the compiler's -I path when it detects that library is used (by
// scanning top-level #include names). We never include <Adafruit_GFX.h>, so
// Adafruit_GFX_Library/ is never searched and <Fonts/...> fails even though the
// file exists. Quoting looks in the SKETCH FOLDER first, so:
//   COPY  Documents\Arduino\Arduino15\libraries\Adafruit_GFX_Library\Fonts\
//           FreeSansBold24pt7b.h
//   INTO  the sketch folder, beside this .ino
// The font header only needs the GFXfont/GFXglyph types, which
// Arduino_GFX_Library above already defines — no second GFX library in the build.
// v2.8 FONTS — NATIVE SIZE, no integer scaling.
// v2.7 drew a 24pt font with setTextSize(3): scaling triples every jagged edge,
// which was most of the remaining "Minecraft" look. These headers are generated
// at the FINAL pixel size (cap height 102px hero / 64px row) and drawn at
// setTextSize(1) — same on-screen size, ~3x the edge detail, still 1-bit (no AA).
// Only P R N D carry ink, so each header is a few KB.
//
// COPY the two headers for your chosen family into the sketch folder, next to
// this .ino (same drill as FreeSansBold24pt7b.h before — which is no longer used).
//   FONT_FAMILY_HELV 1 -> SkiHelvBig102.h + SkiHelvRow64.h  (Helvetica/SF-like)
//   FONT_FAMILY_HELV 0 -> SkiGeoBig102.h  + SkiGeoRow64.h   (geometric, round bowls)
#define FONT_FAMILY_HELV 1
#if FONT_FAMILY_HELV
  #include "SkiHelvBig102.h"
  #include "SkiHelvRow64.h"
  #define BIG_GFXFONT (&SkiHelvBig102)
  #define ROW_GFXFONT (&SkiHelvRow64)
#else
  #include "SkiGeoBig102.h"
  #include "SkiGeoRow64.h"
  #define BIG_GFXFONT (&SkiGeoBig102)
  #define ROW_GFXFONT (&SkiGeoRow64)
#endif
#include <math.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <WebServer.h>
#include <ElegantOTA.h>
#include <stdarg.h>

// ── ESP-NOW / link config (must match aem_node v1.9.8) ──────────────────────
// RADIO MASTER SWITCH — the bisect lever. 0 = NO WiFi/web/ESP-NOW at all:
// the sketch becomes input-test + UI + state machine only. If scrolling works
// at 0 and breaks at 1, the fault is WiFi interaction (I2C/timing); if it
// breaks even at 0, the serial [EVT] trace shows exactly which state ate it.
#define RADIO_ENABLED         1
#define KNOB_ESPNOW_CHANNEL   1        // == AEM_ESPNOW_CHANNEL
#define KNOB_CONFIRM_VCU      0        // 0=AEM gearCmd echo (bench) 1=+M108 contacts (wired)
#define KNOB_CONFIRM_TIMEOUT  1500     // ms in ST_REQUESTED before giving up
#define KNOB_RESEND_MS        150      // [0xD3] retransmit period while REQUESTED
#define KNOB_LINK_TIMEOUT     1200     // ms without a valid AemStatusMsg -> LINKLOST
// BENCH MODE: run the dial standalone with NO AEM node present. The link
// watchdog is disabled and confirmation is faked locally so you can scroll,
// select, and confirm gears on the bench. On the car this MUST be 0 — with it
// on, the knob would happily "confirm" shifts the VCU never actually made.
//   1 = bench/solo (no AEM node needed — UI always live)
//   0 = real (link required to shift; LINKLOST when the node is absent/stale)
#define KNOB_BENCH_MODE       1        // v2.1: unused (no link concept) — left for reference
// v2.1 send-only reliability: broadcast has no ack, so a fresh commit fires a
// short burst and the selection is then re-broadcast periodically (idempotent).
// v3.3 BOUNDED RESEND (replaces the old indefinite 500ms re-broadcast).
//
// WHY: aem_node's D<->R interlock refuses a direction flip above 5 km/h. This
// node is send-only, so it never learns it was refused — and the old code kept
// re-broadcasting the same gear forever. Every repeat is a FRESH request at
// aem_node (it differs from the currently-asserted gear), so a refused shift
// became an indefinite auto-retry that would silently fire the moment the car
// dropped below 5 km/h. Backing up, asking for D, giving up, coming to a stop,
// and then having the car shift itself into D is not acceptable behaviour.
//
// NOW: a press sends once immediately, then repeats KNOB_RESEND_COUNT times at
// KNOB_RESEND_GAP_MS and STOPS. That still covers dropped ESP-NOW frames (~600ms
// of insurance) without ever becoming a latent pending command. A refused shift
// simply doesn't happen — press again if you still want it, which starts a new
// burst. Repeats within one burst are harmless: aem_node's pollGearSelect gates
// on (req != g_gearCmd), so once the gear is latched the extras are no-ops.
//
// KNOWN CONSEQUENCE: if aem_node reboots while driving it comes up in PARK and
// this node will NOT silently re-command the previous gear — the driver must
// select again. That is the safer direction: an ECU reset should not auto-resume
// drive. (The old rebroadcast would have restored it within 500ms.)
#define KNOB_RESEND_COUNT     5        // repeats after the immediate send
#define KNOB_RESEND_GAP_MS    120      // spacing between them (~600ms of cover)
static const uint8_t KNOB_BCAST[6] = {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF};

WebServer g_web(80);

#define PIN_BACKLIGHT   6
#define PIN_ENC_A       42
#define PIN_ENC_B       4
#define PIN_I2C_SDA     38
#define PIN_I2C_SCL     39
#define PIN_BOOT_BRAKE  0

#define PCF8574_ADDR    0x21
#define PCF_BIT_LCD_PWR 3
#define PCF_BIT_LCD_RST 4
#define PCF_BIT_ENC_BTN 5

// Encoder counts per physical detent. Input-test v1 showed this encoder does
// NOT deliver 4 counts/click (4 needed ~2.5 clicks per step). 2 is the tuned
// value; if a step still occasionally needs a second click, drop to 1.
// Verify with knob_input_test_v1 (serial '1'..'8' live-tunes) before changing.
#define DETENT_COUNTS   2

// v1.5 — ROTATION SENSE. Which physical turn direction walks the candidate
// toward D. The candidate index goes P(0)->R->N->D(3) for a POSITIVE delta;
// this constant chooses which way you turn to make delta positive.
//   +1 = native encoder sense (was v1.4: CCW reached Drive on this hardware)
//   -1 = flipped           (v1.5 default: CW now reaches Drive)
// Applied once to the detent delta below; the row follows candGear, so the
// slide animation stays consistent automatically. Does NOT touch encCount, so
// the rotation guard's "turned during press" check is unaffected. If the sense
// is backwards on a rebuilt encoder, flip this sign — nothing else.
#define ENC_DIR         (-1)

Arduino_DataBus *cfgBus = new Arduino_SWSPI(
  GFX_NOT_DEFINED, 16, 2, 1, GFX_NOT_DEFINED);

// Flicker levers (see v0_7 header notes). BOUNCE_PX=0 disables the bounce
// buffer; 480*10 was the starting point, 480*48 the big hammer.
// v1.3: HAMMER APPLIED. The v0_11 layout blits ~163KB of canvases; at select
// both fired in one pass, the scan-out starved on PSRAM and the picture
// shifted sideways. 1/10-frame bounce buffers (~46KB x2 internal SRAM) feed
// the LCD FIFO without racing the blit for PSRAM.
// v3.2 NOTE — this is the same fault as "the whole screen looks scrolled".
// The v1.3 note above already names it: PSRAM scan-out starvation during canvas
// blits shifts the picture sideways. BOUNCE_PX is already at the big hammer, so
// the remaining lever is PCLK: less pixel-clock demand = more slack for the
// bounce refill. If the shift SURVIVES turning off PARK_BREATHE, try
// PCLK_HZ 10000000L, then 9000000L. Lower PCLK costs refresh rate, nothing else
// -- on a static gear display that is a trade worth making.
#define PCLK_HZ    12000000L
#define BOUNCE_PX  (480 * 48)

Arduino_ESP32RGBPanel *rgbpanel = new Arduino_ESP32RGBPanel(
  40, 7, 15, 41,
  46, 3, 8, 18, 17,
  14, 13, 12, 11, 10, 9,
  5, 45, 48, 47, 21,
  1, 10, 4, 20,
  1, 10, 4, 20,
  0 /*pclk_active_neg*/, PCLK_HZ /*prefer_speed*/, false /*useBigEndian*/,
  0 /*de_idle_high*/, 0 /*pclk_idle_high*/, BOUNCE_PX /*bounce_buffer_size_px*/);

// Draw DIRECTLY to the single panel framebuffer (no canvas). auto_flush=true
// so each small partial draw is written through. We never clear the whole
// screen, so there is no black flash and no full-frame copy to fight the DMA.
Arduino_RGB_Display *gfx = new Arduino_RGB_Display(
  480, 480, rgbpanel, 0, true, cfgBus, GFX_NOT_DEFINED,
  st7701_type5_init_operations, sizeof(st7701_type5_init_operations));

enum Gear   : uint8_t { G_P = 0, G_R, G_N, G_D, GEAR_COUNT };
enum UiState: uint8_t { ST_IDLE, ST_CANDIDATE, ST_REQUESTED, ST_REJECT, ST_LINKLOST };

const char GEAR_CHAR[GEAR_COUNT] = { 'P', 'R', 'N', 'D' };

// v1.1: boot default is NEUTRAL — center of the P-R-N-D row, so D and R are
// each one click away. Matches the vehicle too: no park pawl, so "no drive
// direction" IS neutral. With radio on, the IDLE resync will snap this to the
// AEM/VCU truth as soon as the first broadcast lands.
// v2.1: boot to PARK (matches reality — aem_node asserts PARK at its own boot).
// curGear now means "the committed/selected gear"; candGear is the dial position.
Gear     curGear = G_P, candGear = G_P;
UiState  uiState = ST_IDLE;
char     rejectMsg[24] = "";
bool     everSent = false;    // stays false until first user commit — nothing
                              // is broadcast before then (see header boot note)

// Forward declarations — defined with the encoder ISR further down, but read
// by handleDiag() which appears earlier in the file.
extern volatile int32_t encCount;
extern volatile uint8_t encPrev;

// ── v0_12 EVENT TRACE ──────────────────────────────────────────────────────
// Rolling log of every input/state event, shown live on the web diag tab and
// mirrored to serial. Exists to catch what's eating the scroll: phantom
// button edges, missing detents, or unexpected state resets.
#define EVT_N   16
static char     g_evt[EVT_N][44];
static uint8_t  g_evtHead = 0;
static uint32_t g_evtCnt  = 0;
static const char *UI_NAME[5] = {"IDLE","CAND","REQ","REJ","LINKLOST"};
static void evtLog(const char *fmt, ...) {
  char *slot = g_evt[g_evtHead];
  uint32_t t = millis();
  int n = snprintf(slot, 44, "%6lu ", (unsigned long)(t % 1000000UL));
  va_list ap; va_start(ap, fmt);
  vsnprintf(slot + n, 44 - n, fmt, ap);
  va_end(ap);
  Serial.printf("[EVT] %s\n", slot);
  g_evtHead = (g_evtHead + 1) % EVT_N;
  g_evtCnt++;
}
uint32_t tStateEnter = 0, tRequestSent = 0;

bool needsFullRedraw = true;
bool g_rowDeferred   = false;   // v1.3: row blit staggered one pass after a box blit

#define CANDIDATE_TIMEOUT_MS 5000
// VCU_RESPONSE_MS retired in v0_9 — confirmation is real (KNOB_CONFIRM_*)
#define REJECT_SHOW_MS       2000
#define LONGPRESS_MS         2000
#define SPEED_LOCK_MPH        3.0f   // v0_10: unused (safety on AEM/VCU side) — kept for reinstatement

// ── AemStatusMsg mirror — MUST match aem_node v1.9.8 byte-for-byte ──────────
// Only a handful of fields are used here, but the WHOLE layout must match or
// everything after the first drift decodes garbage. static_assert enforces it.
#pragma pack(push, 1)
typedef struct {
  uint8_t  msgType;            // 0xAE
  uint8_t  protoVer;           // 1
  uint32_t uptimeS;
  uint32_t seq;
  int16_t  rpm;
  int16_t  torqueActualX10;
  int16_t  torqueCmdX10;
  int16_t  powerKwX100;
  int16_t  dcAX10;
  uint16_t dcVX10;
  uint8_t  throttlePctX2;
  uint8_t  regenPctX2;
  int16_t  motorTempX10;
  int16_t  invTempX10;
  int16_t  coolantTempX10;
  uint8_t  opState;
  uint8_t  faultLevel;
  uint8_t  contactorState;
  uint8_t  hvilState;
  uint8_t  imdState;
  uint8_t  chargeState;
  uint8_t  driveState;         // 0=INIT 1=PARK 2=NEUTRAL 3=DRIVE 4=REVERSE
  uint8_t  invState;
  uint16_t speedKphX100;
  uint16_t odomKm;
  uint16_t packVX10;
  int16_t  packIX10;
  int16_t  packPowerKwX100;
  uint16_t socX100;
  uint16_t dclX10;
  uint16_t cclX10;
  int16_t  coolant1TempX10;
  uint8_t  fault0;
  uint8_t  fault1;
  uint8_t  fault2;
  uint8_t  faultAny;
  int16_t  m2rpm;
  int16_t  m2torqueActualX10;
  int16_t  m2powerKwX100;
  int16_t  m2motorTempX10;
  int16_t  m2invTempX10;
  uint8_t  canActive;
  uint8_t  vcuOpState;
  uint8_t  vcuSubState;
  uint8_t  appRaw;
  uint8_t  app2Raw;
  uint8_t  brakeStatus;
  uint8_t  speedRaw;
  int16_t  torqueCmdRaw;
  uint8_t  torqueEnableFlags;
  uint8_t  regenInhibit;
  uint8_t  driveMode;
  uint8_t  driveModeConfirmed;
  uint8_t  k6Latch;
  uint8_t  gearRaw;            // @84 M108 selector contacts (P=0x20 N=0x10 D=0x08 R=0x04)
  uint8_t  gearXchk;
  uint8_t  gearAgree;
  uint8_t  parkBrake;          // @87
  uint16_t vcuMotorRpm;        // @88
  int16_t  invMotorRpm;        // @90
  uint8_t  gearCmd;            // @92 AEM node's asserted gear output (1=P 2=N 3=D 4=R, 0xFF released)
} AemStatusMsg;
#pragma pack(pop)
static_assert(sizeof(AemStatusMsg) == 93, "AemStatusMsg must be 93 bytes — match aem_node v1.9.8");

// Double-buffered receive: WiFi-task cb writes staging, loop() copies under a
// spinlock. Never read g_aemStage from loop directly.
static AemStatusMsg  g_aem = {};        // loop-side copy (safe to read anywhere in loop)
static AemStatusMsg  g_aemStage = {};   // cb-side staging
static volatile bool     g_aemFresh  = false;
static volatile uint32_t g_aemRxMs   = 0;    // millis() of last VALID frame
static volatile uint32_t g_aemRxCnt  = 0;
static portMUX_TYPE g_aemMux = portMUX_INITIALIZER_UNLOCKED;

// Gear code mapping: knob enum <-> AEM GEAR_* wire codes
static const uint8_t KNOB2AEM[GEAR_COUNT] = { 1, 4, 2, 3 };   // P,R,N,D -> PARK,REVERSE,NEUTRAL,DRIVE
static int aemToKnob(uint8_t a) {
  switch (a) { case 1: return 0; case 4: return 1; case 2: return 2; case 3: return 3; }
  return -1;                                    // INIT/unknown/0xFF
}

// M108 contact test — VCU-side proof the selector wire is actually asserted.
// N on this 3-wire car = no contact, so accept either the (unwired) N bit or
// all-contacts-clear.
static bool vcuContactShows(int knobGear, uint8_t gearRaw) {
  const uint8_t c = gearRaw & 0x3C;
  switch (knobGear) {
    case 0: return (c & 0x20) != 0;                      // P
    case 1: return (c & 0x04) != 0;                      // R
    case 2: return (c & 0x10) != 0 || c == 0;            // N
    case 3: return (c & 0x08) != 0;                      // D
  }
  return false;
}

static uint8_t g_sentAemCode = 0;         // wire code of the in-flight request
static uint32_t g_lastSendMs = 0;
static bool     g_linkForced = false;     // long-press preview flag (OR'd with real staleness)

static bool linkUp() {
#if KNOB_BENCH_MODE
  // Standalone: pretend the link is always good so the dial runs with no AEM
  // node. Long-press LINKLOST preview still works (it sets g_linkForced).
  return !g_linkForced;
#else
  return g_aemRxCnt > 0 && (millis() - g_aemRxMs) < KNOB_LINK_TIMEOUT && !g_linkForced;
#endif
}

static void sendGearRequest(uint8_t aemCode) {
  uint8_t pkt[2] = { 0xD3, aemCode };
  esp_now_send(KNOB_BCAST, pkt, sizeof(pkt));
  g_lastSendMs = millis();
}

// Signed speed in mph. speedKphX100 is unsigned; direction comes from the
// VCU-confirmed gear (REVERSE -> negative). Good enough for the lockout.
static float speedMph() {
  float mph = (float)g_aem.speedKphX100 * 0.01f * 0.621371f;
  return (g_aem.driveState == 4) ? -mph : mph;
}

bool brakePressed() {
  // v0_10: no longer gates anything. Kept only so the BOOT pin stays usable
  // as a bench input. Real brake state will come from the AEM broadcast
  // (M106/M112 decode) when the brake gate is reinstated.
  return digitalRead(PIN_BOOT_BRAKE) == LOW;
}

// v0_10: KNOB-SIDE SAFETY DROPPED (deliberate). The AEM node's interlock and
// the VCU itself are the shift authority — this node just asks. Padlocks and
// the rubber-band bounce disappear on their own since nothing is ever locked.
// NOTE the AEM v1.9.8 gate only refuses a D<->R flip above 5 km/h; anything
// beyond that is currently the VCU's problem. Reinstate here and/or widen the
// AEM gate when the brake signal lands in the broadcast.
bool gearLocked(Gear g) {
  (void)g;
  return false;
}

// Only functional requirement left: a link. Without it the request cannot be
// sent or confirmed, so there is nothing to press.
bool vcuEvaluate(Gear from, Gear to) {
  (void)from; (void)to;
  if (!linkUp()) {
    snprintf(rejectMsg, sizeof(rejectMsg), "link lost");
    return false;
  }
  return true;
}

// Has the in-flight request been confirmed?
static bool requestConfirmed() {
#if KNOB_BENCH_MODE
  return true;   // no AEM node on the bench — self-confirm so the UI completes
#else
  if (g_aem.gearCmd != g_sentAemCode) return false;   // AEM hasn't latched it
#if KNOB_CONFIRM_VCU
  return vcuContactShows((int)candGear, g_aem.gearRaw); // + VCU-side contact
#else
  return true;                                        // bench: AEM echo suffices
#endif
#endif
}

// ── ESP-NOW callbacks / init ────────────────────────────────────────────────
void onEspNowRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  (void)info;
  if (len != (int)sizeof(AemStatusMsg)) return;
  const AemStatusMsg *m = (const AemStatusMsg *)data;
  if (m->msgType != 0xAE || m->protoVer != 1) return;
  portENTER_CRITICAL(&g_aemMux);
  memcpy(&g_aemStage, data, sizeof(AemStatusMsg));
  g_aemFresh = true;
  portEXIT_CRITICAL(&g_aemMux);
  g_aemRxMs = millis();
  g_aemRxCnt = g_aemRxCnt + 1;
}

bool initEspNow() {
  WiFi.mode(WIFI_AP);                       // AP = ESP-NOW ifidx + OTA page, same as aem-node
  WiFi.softAP("ski-knob", "ski12345", KNOB_ESPNOW_CHANNEL);
  Serial.printf("[ESPNOW] AP MAC %s ch=%d\n", WiFi.softAPmacAddress().c_str(), KNOB_ESPNOW_CHANNEL);
  if (esp_now_init() != ESP_OK) { Serial.println("[ESPNOW] init FAILED"); return false; }
  // v2.1: SEND-ONLY — no recv callback registered on purpose.
  esp_now_peer_info_t bp = {};
  memcpy(bp.peer_addr, KNOB_BCAST, 6);
  bp.channel = KNOB_ESPNOW_CHANNEL;
  bp.ifidx   = WIFI_IF_AP;                  // MUST match WiFi.mode — silent tx fail otherwise
  bp.encrypt = false;
  if (!esp_now_is_peer_exist(KNOB_BCAST)) esp_now_add_peer(&bp);
  Serial.println("[ESPNOW] ready");
  return true;
}

// ── Web / OTA — tabbed diagnostics dashboard + ElegantOTA ──────────────────
// The round screen is the driver-facing UI; this is the bench/diag view on the
// "ski-knob" AP (http://192.168.4.1). Two tabs: DIAG (live) and OTA (/update).

// /diag — JSON snapshot: knob link stats + the decoded AEM fields we care about
void handleDiag() {
  static char buf[2048];
  int n = snprintf(buf, sizeof(buf),
    "{"
    "\"fw\":\"v3.3\",\"linkUp\":%s,\"linkForced\":%s,"
    "\"rxCnt\":%lu,\"rxAgeMs\":%ld,\"seq\":%lu,\"uptimeS\":%lu,"
    "\"uiState\":%d,\"curGear\":%d,\"candGear\":%d,\"sentCode\":%u,"
    "\"gearCmd\":%u,\"driveState\":%u,\"gearRaw\":%u,\"gearAgree\":%u,"
    "\"parkBrake\":%u,\"canActive\":%u,\"opState\":%u,\"faultLevel\":%u,"
    "\"faultAny\":%u,\"f0\":%u,\"f1\":%u,\"f2\":%u,"
    "\"speedKphX100\":%u,\"rpm\":%d,\"vcuMotorRpm\":%u,\"invMotorRpm\":%d,"
    "\"packVX10\":%u,\"packIX10\":%d,\"socX100\":%u,"
    "\"hvil\":%u,\"imd\":%u,\"contactor\":%u,\"driveMode\":%u,"
    "\"apMac\":\"%s\",\"chan\":%d,\"heapKB\":%u,"
    "\"encRaw\":%ld,\"btn\":%d,\"evtCnt\":%lu",
    linkUp() ? "true" : "false", g_linkForced ? "true" : "false",
    (unsigned long)g_aemRxCnt, g_aemRxCnt ? (long)(millis() - g_aemRxMs) : -1,
    (unsigned long)g_aem.seq, (unsigned long)g_aem.uptimeS,
    (int)uiState, (int)curGear, (int)candGear, g_sentAemCode,
    g_aem.gearCmd, g_aem.driveState, g_aem.gearRaw, g_aem.gearAgree,
    g_aem.parkBrake, g_aem.canActive, g_aem.opState, g_aem.faultLevel,
    g_aem.faultAny, g_aem.fault0, g_aem.fault1, g_aem.fault2,
    g_aem.speedKphX100, g_aem.rpm, g_aem.vcuMotorRpm, g_aem.invMotorRpm,
    g_aem.packVX10, g_aem.packIX10, g_aem.socX100,
    g_aem.hvilState, g_aem.imdState, g_aem.contactorState, g_aem.driveMode,
    WiFi.softAPmacAddress().c_str(), KNOB_ESPNOW_CHANNEL,
    (unsigned)(ESP.getFreeHeap() / 1024),
    (long)encCount, knobPressed() ? 1 : 0, (unsigned long)g_evtCnt);
  // Event trace, newest first
  n += snprintf(buf + n, sizeof(buf) - n, ",\"events\":[");
  for (int i = 0; i < EVT_N; i++) {
    int idx = (g_evtHead - 1 - i + 2 * EVT_N) % EVT_N;
    if (g_evt[idx][0] == 0) break;
    n += snprintf(buf + n, sizeof(buf) - n, "%s\"%s\"", i ? "," : "", g_evt[idx]);
    if (n >= (int)sizeof(buf) - 8) break;
  }
  snprintf(buf + n, sizeof(buf) - n, "]}");
  g_web.sendHeader("Access-Control-Allow-Origin", "*");
  g_web.send(200, "application/json", buf);
}

static const char DASH_HTML[] PROGMEM = R"rawhtml(
<!DOCTYPE html><html lang="en"><head><meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>SKI KNOB</title><style>
:root{--bg:#0a0c0f;--panel:#111318;--border:#1e2228;--accent:#e8a020;
--green:#39ff14;--red:#ff3030;--amber:#e8a020;--dim:#4a5060;--text:#c8cdd8;}
*{box-sizing:border-box;margin:0;padding:0}
body{background:var(--bg);color:var(--text);font-family:'Share Tech Mono',ui-monospace,monospace;font-size:14px;padding:12px;min-height:100vh}
.hdr{display:flex;align-items:center;gap:12px;padding:6px 0 12px;border-bottom:1px solid var(--border);margin-bottom:14px;flex-wrap:wrap}
.hdr h1{font-size:22px;letter-spacing:3px;color:var(--accent);text-transform:uppercase}
.hdr .v{color:var(--green);font-size:14px}
.pill{font-size:11px;padding:2px 9px;border-radius:2px;border:1px solid;white-space:nowrap}
.pill.ok{color:var(--green);border-color:var(--green)}
.pill.err{color:var(--red);border-color:var(--red)}
.pill.amb{color:var(--amber);border-color:var(--amber)}
.pill.dim{color:var(--dim);border-color:var(--dim)}
.right{margin-left:auto;display:flex;gap:8px;flex-wrap:wrap}
.tabs{display:flex;gap:4px;margin-bottom:16px}
.tab{padding:7px 18px;border:1px solid var(--border);background:var(--panel);color:var(--dim);
cursor:pointer;border-radius:2px 2px 0 0;letter-spacing:2px;text-transform:uppercase;font-size:12px}
.tab.on{color:var(--accent);border-color:var(--accent);border-bottom-color:var(--bg)}
.page{display:none}.page.on{display:block}
.sec{margin-bottom:20px}
.sec-t{font-size:10px;letter-spacing:3px;text-transform:uppercase;color:var(--accent);
margin-bottom:8px;padding-bottom:4px;border-bottom:1px solid var(--border)}
.grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(150px,1fr));gap:6px}
.f{background:var(--panel);border:1px solid var(--border);padding:8px 10px;border-radius:2px}
.f .l{font-size:9px;letter-spacing:1.5px;text-transform:uppercase;color:var(--dim);margin-bottom:2px}
.f .v{font-size:19px;color:var(--text)}.f .v.grn{color:var(--green)}.f .v.red{color:var(--red)}.f .v.amb{color:var(--amber)}
.f .u{font-size:10px;color:var(--dim);margin-left:3px}
.gearrow{display:flex;gap:8px;margin-bottom:14px;flex-wrap:wrap}
.gb{width:56px;height:56px;border:2px solid var(--border);border-radius:6px;display:flex;
align-items:center;justify-content:center;font-size:26px;color:var(--dim);background:var(--panel)}
.gb.cmd{border-color:var(--amber);color:var(--amber)}
.gb.conf{border-color:var(--green);color:var(--green);background:rgba(57,255,20,.06)}
.note{font-size:10px;color:var(--dim);margin-top:8px;line-height:1.5}
.otawrap{border:1px solid var(--border);border-radius:2px;overflow:hidden;background:var(--panel)}
.otawrap iframe{width:100%;height:360px;border:0;background:#fff}
.btn{display:inline-block;background:transparent;border:1px solid var(--border);color:var(--text);
font-family:inherit;font-size:12px;letter-spacing:1px;text-transform:uppercase;padding:8px 16px;
cursor:pointer;border-radius:2px;text-decoration:none}
.btn:hover{border-color:var(--accent);color:var(--accent)}
</style></head><body>
<div class="hdr">
  <h1>SKI KNOB <span class="v">v3.3</span></h1>
  <div class="right">
    <span class="pill dim" id="p-link">LINK —</span>
    <span class="pill dim" id="p-can">CAN —</span>
    <span class="pill dim" id="p-up">0s</span>
  </div>
</div>
<div class="tabs">
  <div class="tab on" id="t-diag" onclick="show('diag')">Diag</div>
  <div class="tab" id="t-ota" onclick="show('ota')">OTA Update</div>
</div>

<div class="page on" id="pg-diag">
  <div class="sec">
    <div class="sec-t">Gear — commanded vs VCU-confirmed</div>
    <div class="gearrow">
      <div class="gb" id="gb0">P</div><div class="gb" id="gb1">R</div>
      <div class="gb" id="gb2">N</div><div class="gb" id="gb3">D</div>
      <span class="pill dim" id="p-agree" style="align-self:center">—</span>
    </div>
    <div class="grid">
      <div class="f"><div class="l">Commanded (GPIO)</div><div class="v amb" id="d-cmd">—</div></div>
      <div class="f"><div class="l">VCU Drive State</div><div class="v grn" id="d-drv">—</div></div>
      <div class="f"><div class="l">M108 Contacts</div><div class="v" id="d-raw">—</div></div>
      <div class="f"><div class="l">Park Brake</div><div class="v" id="d-pb">—</div></div>
      <div class="f"><div class="l">UI State</div><div class="v" id="d-ui">—</div></div>
      <div class="f"><div class="l">Sent Code</div><div class="v" id="d-sent">—</div></div>
    </div>
  </div>
  <div class="sec">
    <div class="sec-t">Link / ESP-NOW</div>
    <div class="grid">
      <div class="f"><div class="l">Link</div><div class="v" id="d-link">—</div></div>
      <div class="f"><div class="l">Frames Rx</div><div class="v" id="d-rx">—</div></div>
      <div class="f"><div class="l">Last Frame</div><div class="v" id="d-age">—<span class="u">ms</span></div></div>
      <div class="f"><div class="l">AEM Seq</div><div class="v" id="d-seq">—</div></div>
      <div class="f"><div class="l">Channel</div><div class="v" id="d-ch">—</div></div>
      <div class="f"><div class="l">Free Heap</div><div class="v" id="d-heap">—<span class="u">KB</span></div></div>
    </div>
  </div>
  <div class="sec">
    <div class="sec-t">Powertrain (AEM broadcast)</div>
    <div class="grid">
      <div class="f"><div class="l">Speed</div><div class="v" id="d-spd">—<span class="u">km/h</span></div></div>
      <div class="f"><div class="l">Motor RPM</div><div class="v" id="d-rpm">—</div></div>
      <div class="f"><div class="l">VCU Motor RPM</div><div class="v" id="d-vrpm">—</div></div>
      <div class="f"><div class="l">Pack V</div><div class="v grn" id="d-pv">—<span class="u">V</span></div></div>
      <div class="f"><div class="l">Pack I</div><div class="v" id="d-pi">—<span class="u">A</span></div></div>
      <div class="f"><div class="l">SOC</div><div class="v grn" id="d-soc">—<span class="u">%</span></div></div>
      <div class="f"><div class="l">Op State</div><div class="v" id="d-op">—</div></div>
      <div class="f"><div class="l">HVIL / IMD</div><div class="v" id="d-hv">—</div></div>
      <div class="f"><div class="l">Contactor</div><div class="v" id="d-con">—</div></div>
      <div class="f"><div class="l">Drive Mode</div><div class="v" id="d-dm">—</div></div>
    </div>
  </div>
  <div class="sec">
    <div class="sec-t">Faults</div>
    <div class="grid">
      <div class="f"><div class="l">Fault Any</div><div class="v" id="d-fany">—</div></div>
      <div class="f"><div class="l">Level</div><div class="v" id="d-flvl">—</div></div>
      <div class="f"><div class="l">F0 / F1 / F2</div><div class="v" id="d-f">—</div></div>
    </div>
  </div>
  <div class="sec">
    <div class="sec-t">Input Event Trace (newest first)</div>
    <div class="grid" style="grid-template-columns:repeat(auto-fill,minmax(120px,1fr));margin-bottom:8px">
      <div class="f"><div class="l">Encoder Raw</div><div class="v" id="d-enc">—</div></div>
      <div class="f"><div class="l">Button Now</div><div class="v" id="d-btn">—</div></div>
      <div class="f"><div class="l">Events Total</div><div class="v" id="d-evc">—</div></div>
    </div>
    <div id="d-evts" style="background:var(--panel);border:1px solid var(--border);border-radius:2px;
      padding:10px 12px;font-size:12px;line-height:1.7;color:var(--text);min-height:120px;white-space:pre"></div>
    <div class="note">mv = candidate move (+1/-1, END=clamp) · st = state change · enc = detent delta ·
      btn = knob button edge. If gears confirm without you pressing, look for phantom "btn DOWN/UP" pairs.
      If turning shows no "enc" lines, the encoder counts aren't arriving.</div>
  </div>
</div>

<div class="page" id="pg-ota">
  <div class="sec">
    <div class="sec-t">Firmware Update — ElegantOTA</div>
    <div class="note" style="margin-bottom:10px">
      Upload a compiled .bin (Sketch &rarr; Export Compiled Binary in Arduino IDE).
      ESP-NOW keeps running during the page load; the device reboots after a
      successful flash. If the embedded view is blank, use the button.
    </div>
    <div class="otawrap"><iframe src="/update" title="OTA"></iframe></div>
    <div style="margin-top:10px"><a class="btn" href="/update" target="_blank">Open OTA full-page &#8599;</a></div>
  </div>
</div>

<script>
const OP=['INIT','PRECHG','HV_RDY','RUN','CHG','FAULT','SHTDN'];
const DR=['INIT','PARK','NEUTRAL','DRIVE','REVERSE','FAULT'];
const UI=['IDLE','CANDIDATE','REQUESTED','REJECT','LINKLOST'];
const GC={0:'—',1:'P',2:'N',3:'D',4:'R',255:'REL'};
function T(id,v){const e=document.getElementById(id);if(e)e.textContent=v}
function show(p){
  document.getElementById('pg-diag').className='page'+(p=='diag'?' on':'');
  document.getElementById('pg-ota').className='page'+(p=='ota'?' on':'');
  document.getElementById('t-diag').className='tab'+(p=='diag'?' on':'');
  document.getElementById('t-ota').className='tab'+(p=='ota'?' on':'');
}
function lbl(a,v){return a[v]!==undefined?a[v]:'?'+v}
function poll(){
  fetch('/diag').then(r=>r.json()).then(d=>{
    const lp=document.getElementById('p-link');
    lp.textContent=d.linkForced?'LINK FORCED':(d.linkUp?'LINK UP':'LINK LOST');
    lp.className='pill '+(d.linkForced?'amb':(d.linkUp?'ok':'err'));
    const cp=document.getElementById('p-can');
    cp.textContent=d.canActive?'CAN OK':'CAN STALE';
    cp.className='pill '+(d.canActive?'ok':'err');
    T('p-up',d.uptimeS+'s');
    // gear boxes: amber=commanded, green=VCU confirms same
    const cmdK={1:0,4:1,2:2,3:3}[d.gearCmd];
    const confK={1:0,4:1,2:2,3:3}[d.driveState];
    for(let i=0;i<4;i++){
      const b=document.getElementById('gb'+i);
      b.className='gb'+(i===confK?' conf':(i===cmdK?' cmd':''));
    }
    const ag=document.getElementById('p-agree');
    if(d.gearCmd==255){ag.textContent='OUTPUTS RELEASED';ag.className='pill dim';}
    else if(d.gearCmd==d.driveState){ag.textContent='✓ MATCH';ag.className='pill ok';}
    else if(d.gearCmd==1&&d.driveState==2&&!d.parkBrake){ag.textContent='P→N (no pawl)';ag.className='pill dim';}
    else{ag.textContent='cmd≠vcu';ag.className='pill err';}
    T('d-cmd',lbl(GC,d.gearCmd));
    T('d-drv',lbl(DR,d.driveState));
    T('d-raw','0x'+(d.gearRaw||0).toString(16).padStart(2,'0').toUpperCase()+(d.gearAgree?'':' ✗'));
    T('d-pb',d.parkBrake?'SET':'OFF');
    T('d-ui',lbl(UI,d.uiState));
    T('d-sent',d.sentCode);
    T('d-link',d.linkUp?'UP':'LOST');
    T('d-rx',d.rxCnt);
    T('d-age',d.rxAgeMs<0?'—':d.rxAgeMs);
    T('d-seq',d.seq);T('d-ch',d.chan);T('d-heap',(d.heapKB||0));
    T('d-spd',(d.speedKphX100/100).toFixed(1));
    T('d-rpm',d.rpm);T('d-vrpm',d.vcuMotorRpm);
    T('d-pv',(d.packVX10/10).toFixed(1));
    T('d-pi',(d.packIX10/10).toFixed(1));
    T('d-soc',(d.socX100/100).toFixed(1));
    T('d-op',lbl(OP,d.opState));
    T('d-hv',(d.hvil?'CLOSED':'OPEN')+' / '+(d.imd?'FAULT':'OK'));
    const cs=d.contactor||0;
    T('d-con',((cs&2)?'POS ':'')+((cs&1)?'NEG ':'')+((cs&4)?'PRE':'')||'OPEN');
    T('d-dm','L'+d.driveMode);
    const fa=document.getElementById('d-fany');
    fa.textContent=d.faultAny?'⚠ ACTIVE':'CLEAR';fa.className='v'+(d.faultAny?' red':' grn');
    T('d-flvl',['NONE','WARN','LIMP','SHUTDOWN'][d.faultLevel]||d.faultLevel);
    T('d-f','0x'+d.f0.toString(16).padStart(2,'0')+' 0x'+d.f1.toString(16).padStart(2,'0')+' 0x'+d.f2.toString(16).padStart(2,'0'));
    T('d-enc',d.encRaw);
    T('d-btn',d.btn?'PRESSED':'released');
    T('d-evc',d.evtCnt);
    T('d-evts',(d.events||[]).join('\n')||'(no events yet — turn the knob)');
  }).catch(()=>{
    const lp=document.getElementById('p-link');lp.textContent='NODE OFFLINE';lp.className='pill err';
  });
}
setInterval(poll,500);poll();
</script></body></html>
)rawhtml";

void initWebOta() {
  g_web.on("/", HTTP_GET, []() {
    g_web.send_P(200, "text/html", DASH_HTML);
  });
  g_web.on("/diag", HTTP_GET, handleDiag);
  ElegantOTA.begin(&g_web);        // /update
  g_web.begin();
  Serial.println("[WEB] http://192.168.4.1  (Diag + OTA tabs, /diag JSON, /update)");
}

volatile int32_t encCount = 0;
volatile uint8_t encPrev  = 0;

void IRAM_ATTR encoderISR() {
  static const int8_t t[16] = {0,-1,1,0, 1,0,0,-1, -1,0,0,1, 0,1,-1,0};
  uint8_t c = (digitalRead(PIN_ENC_A) << 1) | digitalRead(PIN_ENC_B);
  encCount += t[(encPrev << 2) | c];
  encPrev = c;
}

void pcfWrite(uint8_t v) {
  Wire.beginTransmission(PCF8574_ADDR);
  Wire.write(v);
  Wire.endTransmission();
}

uint8_t pcfRead() {
  Wire.requestFrom((uint8_t)PCF8574_ADDR, (uint8_t)1);
  return Wire.available() ? Wire.read() : 0xFF;
}

bool knobPressed() {
  return !(pcfRead() & (1 << PCF_BIT_ENC_BTN));
}

void lcdPowerUp() {
  uint8_t v = 0xFF;
  v |=  (1 << PCF_BIT_LCD_PWR);
  v &= ~(1 << PCF_BIT_LCD_RST);
  pcfWrite(v);
  delay(20);
  v |=  (1 << PCF_BIT_LCD_RST);
  pcfWrite(v);
  delay(120);
}

#define CX        240
#define CY        240
#define R_BEZEL   235
#define R_SCREEN  215

// v0_11 — big box up top, sliding P-R-N-D row below it (no more orbiting ring).
// v3.0: 340 -> 280. The pill's opaque CANVAS (not the visible pill) is what was
// cutting the ring — ringArcs() skips anything under a canvas rect, and at 340
// wide that rect reached radius 252, well past the innermost ring at 217.
// Narrowing + lowering pulls the whole rect inside the ring stack.
#define BOX_W     280
// v3.0: 150 -> 140, to keep a sane gap to the row now that the pill sits lower.
// Still 19px of padding around the 102px letter.
#define BOX_H     140
#define BOX_X     (CX - BOX_W / 2)
// v3.0 BALANCE: 44 -> 76 (v2.9) -> 110. Lowering is what clears the ring at the
// top of the dial; the canvas corner radius drops 252 -> 206, inside the 219
// innermost ring with 13px to spare. Verified: 0.0% of every ring now falls
// under a canvas, i.e. the rings are fully continuous.
#define BOX_Y     110
#define BOX_TXT_SIZE 16          // size-16 GFX glyph ~= 96x128 px — fills the box

// v3.0: 330 -> 320 (v2.9) -> 318, paired with the narrower row canvas below so
// the row clears the ring stack too.
#define ROW_Y     318            // vertical center of the row of letters

// v2.8: canvas GEOMETRY moved up here (from beside the canvas pointers) so that
// ringArcs() below can reference the rectangles it must draw around. The canvas
// objects themselves still live further down, unchanged.
#define CV_PAD  4
#define CV_W    (BOX_W + 2 * CV_PAD)
#define CV_H    (BOX_H + 2 * CV_PAD)
#define CV_X    (BOX_X - CV_PAD)
#define CV_Y    (BOX_Y - CV_PAD)
// v3.0: was "BOX_W" — the row inherited the pill's width. Now decoupled, so
// narrowing the pill to clear the ring doesn't also shrink the filmstrip.
#define ROW_CV_W   300
#define ROW_CV_H   84
#define ROW_CV_X   (CX - ROW_CV_W / 2)
#define ROW_CV_Y   (ROW_Y - ROW_CV_H / 2)

// Ring geometry / behaviour.
#define RING_CLEAR   7      // px margin kept between a canvas edge and the ring
// v2.9: the photo showed the rings floating ~25px inboard of the real aperture,
// reading as stray arcs rather than a bezel detail. R_SCREEN (215) is smaller
// than this panel's actual visible radius (~236), so the rings are pushed out
// to hug the rim. Measured effect: the fraction of each ring hidden behind a
// canvas drops from ~31-47% to ~6-12%, i.e. it now reads as a continuous ring
// passing behind the pill instead of a chopped-up arc.
// TUNE: if the outer ring clips off the edge of your glass, lower RING_R.
#define RING_R       230
#define RING_STEPS   2000   // angular samples (dense enough for a solid 1px arc)

#define ROW_SLOT  92             // horizontal px between adjacent gears
#define ROW_TXT_SIZE 9           // smaller than the box letter
#define ROW_HALF_W (BOX_W / 2)   // clip the row to the box width so letters fade at edges

#define C_BLACK 0x0000
#define C_WHITE 0xFFFF

// v0_11: repurposed. Was a ring angle in degrees; now the horizontal pixel
// offset of the row. rowOfs == -candGear*ROW_SLOT when settled, so the
// candidate letter sits centered under the box.
float rowOfs = 0.0f;

float slotAngle(Gear g) {          // kept name; now returns the settled offset
  return (float)g * ROW_SLOT;
}

// Ease the row toward the candidate slot. NO WRAP — a straight linear slide,
// clamped by tryMove() so it can't run past P (left end) or D (right end).
void ringAnimTick(float dt) {
  float target = -slotAngle(candGear);
  rowOfs += (target - rowOfs) * fminf(1.0f, 10.0f * dt);
}

// Which gear is currently framed in the box = whichever slot is nearest center.
int framedIndex() {
  int best = (int)(-rowOfs / ROW_SLOT + 0.5f);
  if (best < 0) best = 0;
  if (best >= GEAR_COUNT) best = GEAR_COUNT - 1;
  return best;
}

void centeredText(Arduino_GFX *g, int16_t x, int16_t y, uint8_t size, uint16_t col, const char *s) {
  int16_t w = strlen(s) * 6 * size;
  g->setTextSize(size);
  g->setTextColor(col);
  g->setCursor(x - w / 2, y - 4 * size);
  g->print(s);
}

// ── BIG GEAR LETTER — smooth vector font ────────────────────────────────────
// The Minecraft look came from the 6x8 bitmap font scaled 16x. This renders the
// big letter in a FreeFont (Adafruit GFXfont — real Helvetica-style letterforms)
// instead. ONLY the big letter changes; the P-R-N-D row stays on the bitmap path.
//
// v2.4: this GFX's setFont() accepts ONLY GFXfont (the compiler proved it —
// there is no u8g2 setFont overload in this library version), so BIG_FONT is a
// FreeFont pointer. FreeFonts ship with the Adafruit GFX Library and are pulled
// in by the <Fonts/...> include at the top.
//
// SAFETY HATCH: if anything's wrong, set USE_VECTOR_BIG 0 and the big letter
// reverts to the exact v2.1 bitmap render — nothing else depends on this.
//
// FreeFonts cap at 24pt, so we integer-scale to fill the box. Bump/lower SCALE
// to taste; swap BIG_FONT to FreeSansBold18pt7b / FreeSansBold12pt7b (and add the
// matching <Fonts/...> include) for a lighter look.
#define USE_VECTOR_BIG   1

// v2.8: fonts are drawn at NATIVE size, so scale is always 1. centeredVector now
// takes the font itself — the hero letter and the row use different native-size
// headers rather than one header scaled by different integers.
// v3.1 EXACT OPTICAL CENTRING.
// Was: getTextBounds() + centre on the returned box. That box is the ADVANCE
// box, which includes each glyph's side bearings and (vertically) can be the
// font's line height rather than the ink height. Our glyphs have unequal
// bearings — 'P' ink 84 / advance 99, 'R' 94/107, 'N' 87/107 — so every letter
// landed a slightly different amount off centre (measured 0 to 3.5px
// horizontally, and potentially ~32px vertically if line height is used).
//
// Now: read the glyph's own ink box straight out of the GFXfont and place the
// cursor so the INK is centred on (cx,cy). GFX draws a glyph's ink starting at
// (cursorX + xOffset, cursorY + yOffset) with cursorY on the baseline, so:
//     cursorX = cx - xOffset - width/2
//     cursorY = cy - yOffset - height/2
// Exact, identical for every letter, and independent of how the library happens
// to implement getTextBounds. Single-character strings take this path (every
// call site passes one gear letter); anything longer falls back to the old way.
static void centeredVector(Arduino_GFX *g, int16_t cx, int16_t cy,
                           uint16_t col, const char *s, const GFXfont *font) {
  g->setFont(font);
  g->setTextSize(1);                             // NATIVE — never integer-scaled
  g->setTextColor(col);

  uint8_t c     = (uint8_t)s[0];
  uint8_t first = pgm_read_byte(&font->first);
  uint8_t last  = pgm_read_byte(&font->last);

  if (c && s[1] == '\0' && c >= first && c <= last) {
    const GFXglyph *gl = &font->glyph[c - first];
    int16_t gw = (int16_t)pgm_read_byte(&gl->width);
    int16_t gh = (int16_t)pgm_read_byte(&gl->height);
    int8_t  xo = (int8_t) pgm_read_byte(&gl->xOffset);
    int8_t  yo = (int8_t) pgm_read_byte(&gl->yOffset);
    if (gw && gh) {
      g->setCursor(cx - xo - gw / 2, cy - yo - gh / 2);
      g->print((char)c);
      g->setFont();
      return;
    }
  }

  int16_t x1, y1; uint16_t w, h;                 // fallback: multi-char / no ink
  g->getTextBounds(s, 0, 0, &x1, &y1, &w, &h);
  g->setCursor(cx - w / 2 - x1, cy - h / 2 - y1);
  g->print(s);
  g->setFont();                                  // no-arg -> default NULL GFXfont =
}                                                // classic 6x8 font restored

// One switch drives every big-letter draw in drawBox(). LCX/LLY resolve at the
// call site (inside drawBox), where they're in scope.
#if USE_VECTOR_BIG
  #define bigLetter(cv, col, s)  centeredVector((cv), LCX, LLY, (col), (s), BIG_GFXFONT)
  #define rowLetter(cv, x, y, col, s)  centeredVector((cv), (x), (y), (col), (s), ROW_GFXFONT)
#else
  #define bigLetter(cv, col, s)  centeredText((cv), LCX, LLY, BOX_TXT_SIZE, (col), (s))
  #define rowLetter(cv, x, y, col, s)  centeredText((cv), (x), (y), ROW_TXT_SIZE, (col), (s))
#endif

void drawPadlockOn(Arduino_GFX *g, int16_t cx, int16_t cy, uint16_t col) {
  g->fillRoundRect(cx - 8, cy - 2, 16, 12, 2, col);
  g->drawCircle(cx, cy - 5, 5, col);
  g->drawCircle(cx, cy - 5, 6, col);
  g->fillRect(cx - 7, cy - 5, 14, 5, C_BLACK);
  g->drawFastVLine(cx - 5, cy - 8, 4, col);
  g->drawFastVLine(cx + 5, cy - 8, 4, col);
}
void drawPadlock(int16_t cx, int16_t cy, uint16_t col) {
  drawPadlockOn(gfx, cx, cy, col);
}

uint16_t C_BEZEL, C_DIM, C_GUIDE;

void staticColors() {
  C_BEZEL = gfx->color565(22, 22, 24);
  C_DIM   = gfx->color565(87, 87, 92);
  C_GUIDE = gfx->color565(35, 35, 37);
}

// v2.7: FLAT ROUNDED PILL. Was a 3-piece vertical gradient with a 16px radius —
// the seams and tight corners read "widget", not "product". Modern watch UI is
// flat fill + generous radius, which also matches the reference photo's buttons.
// SIGNATURE UNCHANGED so all five call sites in drawBox() are untouched; the
// bot* gradient args are now ignored (top* is the fill). Tune BOX_R to taste:
// BOX_H/2 (=75) gives a full stadium/pill, 0 gives a square box.
#define BOX_R 52
void drawGlassBox(Arduino_GFX *g, int16_t x, int16_t y, int16_t w, int16_t h,
                   uint8_t topR, uint8_t topG, uint8_t topB,
                   uint8_t botR, uint8_t botG, uint8_t botB,
                   uint16_t borderCol, bool filled) {
  (void)botR; (void)botG; (void)botB;              // flat now — gradient retired
  if (filled) g->fillRoundRect(x, y, w, h, BOX_R, g->color565(topR, topG, topB));
  g->drawRoundRect(x, y, w, h, BOX_R, borderCol);
  g->drawRoundRect(x + 1, y + 1, w - 2, h - 2, BOX_R - 1, borderCol);
}

// v2.7: the candidate (un-committed) state was a dashed SQUARE outline, which
// clashed with the new pill. Now it's the same rounded geometry as the engaged
// pill but as a hollow 2px outline — reads as "not selected yet" without a
// second shape language on screen. Signature unchanged.
void drawDashedBox(Arduino_GFX *g, int16_t x, int16_t y, int16_t w, int16_t h, uint16_t col) {
  g->drawRoundRect(x, y, w, h, BOX_R, col);
  g->drawRoundRect(x + 1, y + 1, w - 2, h - 2, BOX_R - 1, col);
}

// Static backdrop: bezel + inner screen ring. Drawn ONCE in setup and never
// cleared again. (Guide dots dropped in v0_6 — letters erase to black over
// their old cells, which would nibble dots away; a static solid ring/dots can
// be re-added later with per-cell restore if wanted.)
// v2.8: true if (x,y) sits inside a canvas rectangle (grown by RING_CLEAR).
// Those rectangles get fillScreen(BLACK)'d on every redraw, so anything drawn
// under them is erased — the ring must skip them rather than be painted over.
static bool underCanvas(int x, int y) {
  if (x >= CV_X - RING_CLEAR && x <= CV_X + CV_W + RING_CLEAR &&
      y >= CV_Y - RING_CLEAR && y <= CV_Y + CV_H + RING_CLEAR) return true;
  if (x >= ROW_CV_X - RING_CLEAR && x <= ROW_CV_X + ROW_CV_W + RING_CLEAR &&
      y >= ROW_CV_Y - RING_CLEAR && y <= ROW_CV_Y + ROW_CV_H + RING_CLEAR) return true;
  return false;
}

// Plot one ring as an arc, omitting whatever passes behind a canvas.
static void ringArc(int16_t r, uint16_t col) {
  for (int i = 0; i < RING_STEPS; i++) {
    float a = (float)i * (2.0f * PI / RING_STEPS);
    int x = CX + (int)lroundf(r * cosf(a));
    int y = CY + (int)lroundf(r * sinf(a));
    if (!underCanvas(x, y)) gfx->drawPixel(x, y, col);
  }
}

// Concentric perimeter rings: a bright 2px primary with dimmer companions
// inboard and outboard, so it reads as a machined bezel detail rather than a
// single stray circle. Neutral grey on purpose — nothing on the ring should
// imply a gear state; the pill and row carry all the state colour.
static void ringArcs() {
  // v3.0: stack compressed (-6/-7/-13 -> -5/-6/-11). Pulling the innermost ring
  // outward from 217 to 219 buys clearance without changing how it reads.
  ringArc(RING_R,      gfx->color565(30, 30, 33));
  ringArc(RING_R -  5, gfx->color565(58, 58, 63));   // primary
  ringArc(RING_R -  6, gfx->color565(58, 58, 63));   // 2px weight
  ringArc(RING_R - 11, gfx->color565(26, 26, 29));
}

void drawStaticBase() {
  gfx->fillScreen(C_BLACK);
  gfx->fillCircle(CX, CY, R_BEZEL, C_BEZEL);
  gfx->fillCircle(CX, CY, R_SCREEN, C_BLACK);
  // v2.8: was drawCircle() — same chopping problem as the rings, so it goes
  // through the canvas-aware arc plotter too.
  ringArc(RING_R + 5, gfx->color565(42, 42, 44));

  // v2.8: perimeter rings, drawn as ARCS THAT PASS BEHIND THE CANVASES.
  //
  // v2.7 used drawCircle(), which drew a full ring — but the box and row canvases
  // are opaque rectangles that fillScreen(BLACK) on every redraw, so they painted
  // over the ring wherever they overlapped it. That's the "row pill cutting into
  // the outer ring" artifact.
  //
  // Fix: plot the ring point-by-point and SKIP any point that falls inside a
  // canvas rectangle (plus RING_CLEAR margin). The ring then reads as passing
  // behind the pill and the row strip, which is the intended depth cue. This is
  // geometry-driven, so it self-corrects if BOX_R / ROW_CV_W / positions change.
  //
  // Still in the STATIC layer: painted once per full redraw, never during a gear
  // change, so nothing is added to the flicker-sensitive hot path.
  ringArcs();
}

// Per-letter last-drawn position so we can erase exactly the cell that moved.
// v0_11: the orbiting ring is gone (row is composed in rowCv), so these and
// eraseLetterCell() are retired.

// ---- Offscreen compose surface for the gear box (v0_8 flicker fix) --------
// The box is drawn fully into this small canvas, then blitted to the panel FB
// in ONE draw16bitRGBBitmap via flush(). The scan-out can no longer catch the
// erase/fill/border/letter sequence mid-paint. ~152*104*2 = ~31.6KB.
Arduino_Canvas *boxCv = nullptr;

// v0_11 — row compose surface. The P-R-N-D row is drawn into this off-screen
// band and blitted in one flush(), same anti-tear trick as the box. Sized to
// the box width (letters clip/fade at its edges) and tall enough for size-9
// glyphs (~54x72). ~340*80*2 = ~54KB PSRAM.
Arduino_Canvas *rowCv = nullptr;

// Canvas-local coordinates: box origin at (CV_PAD, CV_PAD).
#define LBOX_X  CV_PAD
#define LBOX_Y  CV_PAD
#define LCX     (CV_PAD + BOX_W / 2)
#define LLY     (CV_PAD + BOX_H / 2)

void drawBox(int framed, float pulseBrightness) {
  // LINK-LOST: amber (degraded), always shows the CONFIRMED gear — never a
  // candidate/request. Mirrors the real unit, which must only ever display
  // the VCU-confirmed gear from 0x02F0A008.
  if (uiState == ST_LINKLOST) {
    char sc[2] = { GEAR_CHAR[curGear], 0 };
    drawGlassBox(boxCv, LBOX_X, LBOX_Y, BOX_W, BOX_H, 220, 170, 60, 140, 100, 25,
                 boxCv->color565(220, 170, 60), true);
    bigLetter(boxCv, C_BLACK, sc);
    return;
  }

  char s[2] = { GEAR_CHAR[framed], 0 };
  bool isEngaged = ((Gear)framed == curGear) && (uiState == ST_IDLE || uiState == ST_REJECT);
  bool isRequested = (uiState == ST_REQUESTED);
  bool isCandidateMid = (!isEngaged && !isRequested);

  if (uiState == ST_REJECT) {
    drawGlassBox(boxCv, LBOX_X, LBOX_Y, BOX_W, BOX_H, 224, 74, 58, 150, 30, 24, boxCv->color565(224, 74, 58), true);
    bigLetter(boxCv, C_WHITE, s);
    return;
  }

  if (isRequested) {
    drawGlassBox(boxCv, LBOX_X, LBOX_Y, BOX_W, BOX_H, 90, 140, 235, 40, 80, 160, boxCv->color565(140, 190, 255), true);
    bigLetter(boxCv, C_WHITE, s);
    return;
  }

  if (isCandidateMid) {
    drawDashedBox(boxCv, LBOX_X, LBOX_Y, BOX_W, BOX_H, boxCv->color565(90, 140, 235));
    bigLetter(boxCv, boxCv->color565(140, 190, 255), s);
    return;
  }

  // v2.9: deepened from (79,228,151). The old mint sat near max saturation and
  // blew out on camera / read "hobby LCD". A deeper fill with a near-black letter
  // is what makes OEM clusters look expensive.
  uint8_t topR = (uint8_t)(44  * pulseBrightness);
  uint8_t topG = (uint8_t)(146 * pulseBrightness);
  uint8_t topB = (uint8_t)(98  * pulseBrightness);
  uint8_t botR = (uint8_t)(31  * pulseBrightness);
  uint8_t botG = (uint8_t)(157 * pulseBrightness);
  uint8_t botB = (uint8_t)(91  * pulseBrightness);
  drawGlassBox(boxCv, LBOX_X, LBOX_Y, BOX_W, BOX_H, topR, topG, topB, botR, botG, botB, boxCv->color565(96, 205, 152), true);
  bigLetter(boxCv, boxCv->color565(6, 26, 16), s);
}

char toastMsg[24] = "";
uint32_t tToast = 0;

void drawToast() {
  gfx->fillRect(120, 396, 240, 30, C_BLACK);
  if (uiState == ST_REJECT) {
    centeredText(gfx, CX, 412, 2, gfx->color565(224, 74, 58), rejectMsg);
  } else if (uiState == ST_LINKLOST) {
    centeredText(gfx, CX, 412, 2, gfx->color565(220, 170, 60), "link lost");
  } else if (tToast && millis() - tToast < 1200) {
    centeredText(gfx, CX, 412, 2, gfx->color565(220, 170, 60), toastMsg);
  } else {
    tToast = 0;
  }
}

// v3.2: PARK BREATHING DISABLED (PARK_BREATHE 0).
// Two reasons. (1) You asked for it off. (2) It is the prime suspect for the
// "whole screen looks scrolled" artifact: it re-rendered and re-blitted the pill
// canvas ~30x/sec CONTINUOUSLY the entire time the knob sat in Park. On this
// panel the framebuffer lives in PSRAM and the RGB peripheral streams it out
// through a small bounce buffer; sustained canvas blits compete for PSRAM
// bandwidth, the bounce refill misses its deadline, and the panel shifts the
// image. Constant idle redraws are exactly the load that provokes it.
// With this off, a parked knob draws ONCE and then sits completely still.
// Set to 1 to bring the breathing back.
#define PARK_BREATHE 0

float currentPulse() {
#if PARK_BREATHE
  if (curGear == G_P && uiState == ST_IDLE) {
    float phase = fmodf(millis(), 2400.0f) / 2400.0f * 2.0f * PI;
    return 0.86f + 0.14f * sinf(phase);
  }
#endif
  return 1.0f;                 // flat: pill is a constant, fully-lit green
}

// Compose the box offscreen, then blit it in one call. No live erase in the
// panel FB anymore — the old fillRect-to-black here was the static flicker.
void drawBoxRegion(int framed) {
  boxCv->fillScreen(C_BLACK);
  drawBox(framed, currentPulse());
  boxCv->flush();
}

// v0_11 — draw the sliding P-R-N-D row into rowCv and blit it. Letters sit on
// a straight horizontal line at rowOfs; the framed one (nearest center) is
// bright, neighbors dim, and anything past the box edge is naturally clipped by
// the canvas bounds. NO WRAP: only the 4 real gears are ever drawn, so past D
// or before P there is simply empty space.
void drawRowRegion() {
  rowCv->fillScreen(C_BLACK);
  int framed = framedIndex();
  const int lcx = ROW_CV_W / 2;
  const int lcy = ROW_CV_H / 2;
  for (int g = 0; g < GEAR_COUNT; g++) {
    int x = lcx + (int)(g * ROW_SLOT + rowOfs);
    if (x < -ROW_SLOT || x > ROW_CV_W + ROW_SLOT) continue;   // fully off-band
    char s[2] = { GEAR_CHAR[g], 0 };
    // v2.9: framed letter deepened to match the pill; inactive nudged cooler so
    // the active/inactive contrast comes from brightness, not raw saturation.
    uint16_t col = (g == framed) ? rowCv->color565(104, 210, 158)   // active
                                 : rowCv->color565(78, 80, 88);     // inactive
    rowLetter(rowCv, x, lcy, col, s);
    if (g != framed && gearLocked((Gear)g))
      drawPadlockOn(rowCv, x + 34, lcy - 30, rowCv->color565(70, 70, 76));
  }
  rowCv->flush();
}

// One animation frame: repaint the box (framed gear + state style) and the
// sliding row beneath it. Both are single-blit composites — no per-letter
// erase, no full-screen clear.
// One animation frame. v1.3: the row re-blits every frame (it's the thing
// moving, 56KB), but the BOX only re-blits when the framed gear actually
// changed — during a slide that's a handful of times, not 60/s. Halves the
// per-frame PSRAM burst and keeps the two big blits out of the same pass in
// the common case.
void renderMovers() {
  static int lastFramed = -1;
  int framed = framedIndex();
  if (framed != lastFramed) {
    drawBoxRegion(framed);
    lastFramed = framed;
  }
  drawRowRegion();
  drawToast();
}

void enterState(UiState s) {
  if (s != uiState)
    evtLog("st %s>%s cand=%c cur=%c", UI_NAME[uiState], UI_NAME[s],
           GEAR_CHAR[candGear], GEAR_CHAR[curGear]);
  uiState = s;
  tStateEnter = millis();
  needsFullRedraw = true;
}

void bounceLocked() {
  snprintf(toastMsg, sizeof(toastMsg), "stop to shift");
  tToast = millis();
  needsFullRedraw = true;
}

void tryMove(int dir) {
  int g = (int)candGear + dir;
  if (g < 0 || g >= GEAR_COUNT) {          // v0_11: NO WRAP — hard ends at P and D
    evtLog("mv %+d END cand=%c", dir, GEAR_CHAR[candGear]);
    return;
  }
  if (gearLocked((Gear)g)) {
    evtLog("mv %+d LOCK %c", dir, GEAR_CHAR[g]);
    bounceLocked();
    return;
  }
  evtLog("mv %+d %c>%c", dir, GEAR_CHAR[candGear], GEAR_CHAR[g]);
  candGear = (Gear)g;
  if (candGear == curGear) {
    enterState(ST_IDLE);
  } else if (uiState == ST_IDLE) {
    enterState(ST_CANDIDATE);
  } else {
    tStateEnter = millis();
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BOOT_BRAKE, INPUT_PULLUP);
  pinMode(PIN_ENC_A, INPUT_PULLUP);
  pinMode(PIN_ENC_B, INPUT_PULLUP);
  encPrev = (digitalRead(PIN_ENC_A) << 1) | digitalRead(PIN_ENC_B);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_A), encoderISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(PIN_ENC_B), encoderISR, CHANGE);

  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL, 400000);
  lcdPowerUp();
  gfx->begin();
  pinMode(PIN_BACKLIGHT, OUTPUT);
  digitalWrite(PIN_BACKLIGHT, HIGH);

  // Offscreen compose surface for the box (v0_8). GFX_SKIP_OUTPUT_BEGIN:
  // the panel is already up; this only allocates the ~32KB framebuffer.
  boxCv = new Arduino_Canvas(CV_W, CV_H, gfx, CV_X, CV_Y);
  if (!boxCv->begin(GFX_SKIP_OUTPUT_BEGIN)) {
    Serial.println("boxCv alloc FAILED");
  }
  // v0_11 — row compose surface (sliding P-R-N-D letters below the box)
  rowCv = new Arduino_Canvas(ROW_CV_W, ROW_CV_H, gfx, ROW_CV_X, ROW_CV_Y);
  if (!rowCv->begin(GFX_SKIP_OUTPUT_BEGIN)) {
    Serial.println("rowCv alloc FAILED");
  }

  staticColors();
  candGear = curGear;
  rowOfs = -slotAngle(curGear);
  drawStaticBase();               // bezel drawn ONCE

  // v0_9 — radio + OTA after the panel is up (WiFi init can brown-out a
  // marginal supply mid LCD init if done first)
#if RADIO_ENABLED
  initEspNow();
  initWebOta();
#else
  Serial.println("[RADIO] DISABLED (RADIO_ENABLED 0) — no WiFi/web/ESP-NOW this build");
#endif
  // v2.1: boot straight to IDLE showing PARK. No link concept, nothing to wait
  // for. Nothing is broadcast until the first press (everSent gates it).
  enterState(ST_IDLE);

  Serial.println("ski_knob_v3_3 up (send-only)");
  needsFullRedraw = true;
}

void loop() {
  static uint32_t tPrev = millis();
  static int32_t  encLastDetent = 0;
  static bool     btnPrev = false, longFired = false;
  static uint32_t tBtnDown = 0;
  static uint32_t tLastDraw = 0;
  static uint32_t tResend    = 0;   // v3.3: bounded resend scheduler
  static uint8_t  resendLeft = 0;   //       repeats still owed for this commit

  uint32_t now = millis();
  float dt = (now - tPrev) / 1000.0f;
  tPrev = now;

#if RADIO_ENABLED
  // v2.1: service web + OTA only. SEND-ONLY — there is no AEM frame to stage,
  // no link watchdog, and no IDLE resync. (That resync, reading g_aem.gearCmd,
  // was what yanked a committed D back to N in v1.x.) The info node is the
  // truth display; this dial shows only what YOU selected.
  g_web.handleClient();
  ElegantOTA.loop();
#endif

  ringAnimTick(dt);

  int32_t detents = encCount / DETENT_COUNTS;
  // v1.5: encLastDetent stays in NATIVE encoder space; ENC_DIR flips only the
  // reported delta, so a fast multi-detent spin still sweeps the candidate the
  // right way and one confirm press lands the final gear (P->D in one motion).
  int32_t delta = (detents - encLastDetent) * ENC_DIR;
  encLastDetent = detents;
  if (delta != 0) evtLog("enc d=%ld raw=%ld", (long)delta, (long)encCount);

  // v1.1 ROTATION GUARD — on this hardware the whole screen is the button, so
  // turning the knob can physically press it. A press that overlaps rotation
  // is a shifting hand, not a confirm. Track when the encoder last moved and
  // what the count was when the button went down; a release only counts as a
  // confirm if the knob was still the whole time and has been for ROT_GUARD_MS.
  #define ROT_GUARD_MS 300
  static uint32_t tLastEnc = 0;
  static int32_t  encAtBtnDown = 0;
  if (delta != 0) tLastEnc = now;

  // v1.0 BUTTON DEBOUNCE — the phantom-press killer. A single glitched I2C
  // read of the PCF8574 must NOT register as a press: in CANDIDATE a phantom
  // press CONFIRMS the gear, which (especially with bench self-confirm) makes
  // every scrolled gear instantly engage — i.e. "stops at each range". The
  // stable state only changes after AGREE consecutive identical reads (~15ms).
  static uint8_t btnAgree = 0;
  static bool    btnStable = false, btnRawPrev = false;
  {
    bool raw = knobPressed();
    if (raw == btnRawPrev) { if (btnAgree < 3) btnAgree++; }
    else                   { btnAgree = 1; btnRawPrev = raw; }
    if (btnAgree >= 3 && raw != btnStable) {
      btnStable = raw;
      evtLog("btn %s (debounced)", raw ? "DOWN" : "UP");
    }
  }
  bool btn = btnStable;
  bool btnEdgeUp = (!btn && btnPrev);
  if (btn && !btnPrev) {
    tBtnDown = now;
    encAtBtnDown = encCount;       // snapshot: did the knob turn during the press?
    longFired = false;
  }
  // Rotation guard verdict: a release is a CONFIRM only if the encoder never
  // moved during the press AND has been still for ROT_GUARD_MS before it.
  if (btnEdgeUp) {
    bool turnedDuring = (encCount != encAtBtnDown);
    bool tooSoon      = (now - tLastEnc) < ROT_GUARD_MS;
    if (turnedDuring || tooSoon) {
      evtLog("btn UP IGNORED (%s)", turnedDuring ? "turned during press" : "rotating");
      btnEdgeUp = false;           // swallow it — this was a shifting hand
    } else {
      evtLog("btn UP held=%lums CONFIRM", (unsigned long)(now - tBtnDown));
    }
  }
  bool longPress = (btn && !longFired && (now - tBtnDown > LONGPRESS_MS));
  btnPrev = btn;

  if (longPress) {
    longFired = true;
    // v0_9: long-press toggles a FORCED link-lost preview. The watchdog above
    // owns the actual state transition, so real link recovery can't fight it.
    g_linkForced = !g_linkForced;
  }

  // Free roam in BOTH states — the dial always follows the encoder. tryMove
  // flips us into ST_CANDIDATE when candGear != curGear (dashed box) and back
  // to ST_IDLE when it lands on the committed gear (green box).
  int32_t steps = delta < 0 ? -delta : delta;
  int     stepDir = delta > 0 ? 1 : -1;
  for (int32_t i = 0; i < steps; i++) tryMove(stepDir);

  // v2.1 COMMIT: a confirm press engages the candidate LOCALLY and broadcasts
  // it. No confirmation hop, no reject — the VCU (via aem_node) is the shift
  // authority and refuses invalid selections itself. There is no candidate
  // timeout: free roam means the dial can rest on an un-committed gear forever;
  // it only leaves CANDIDATE when you press.
  if (uiState == ST_CANDIDATE && btnEdgeUp && !longFired && candGear != curGear) {
    curGear  = candGear;
    everSent = true;
    // v3.3: send once now, then schedule the rest. The old loop used blocking
    // delay(40) calls, which stalled the web server, OTA and the encoder for
    // ~80ms on every shift; this is non-blocking.
    sendGearRequest(KNOB2AEM[curGear]);
    resendLeft = KNOB_RESEND_COUNT;
    tResend    = now;
    evtLog("commit %c code %u", GEAR_CHAR[curGear], KNOB2AEM[curGear]);
    enterState(ST_IDLE);
  }

  // v3.3: bounded resend. Runs down to zero and stops — never a standing command.
  if (resendLeft && now - tResend >= KNOB_RESEND_GAP_MS) {
    tResend = now;
    resendLeft--;
    sendGearRequest(KNOB2AEM[curGear]);
  }

  // -------- PARTIAL REDRAW (v0_11) ----------------------------------------
  // Box and row are each single-blit composites. While the row slides we
  // repaint both at ~60fps; state changes repaint box + row; the Park pulse
  // repaints just the box on a brightness step. Nothing clears the whole
  // screen (the bezel is static).
  bool rowMoving = fabsf((-slotAngle(candGear)) - rowOfs) > 0.5f;
  // v3.2: with PARK_BREATHE off this is always false, so the periodic parked
  // redraw branch below never runs and the display is genuinely static in Park.
  bool parkedIdle = PARK_BREATHE && (curGear == G_P && uiState == ST_IDLE);
  static bool     firstDraw  = true;
  static uint8_t  lastPulseQ = 255;

  if (firstDraw) {
    renderMovers();             // seed box + row + toast onto the base
    firstDraw = false;
    needsFullRedraw = false;
    lastPulseQ = 255;
    tLastDraw = now;
  } else if (rowMoving && (now - tLastDraw >= 16)) {   // ~60fps cap
    renderMovers();             // repaint box + sliding row
    needsFullRedraw = false;
    lastPulseQ = 255;
    tLastDraw = now;
  } else if (needsFullRedraw) {
    drawBoxRegion(framedIndex());  // state changed: box style this pass...
    drawToast();
    g_rowDeferred = true;          // ...row deferred ONE pass (~5ms) so the two
    needsFullRedraw = false;       //    big blits never share a burst (v1.3)
    lastPulseQ = 255;
  } else if (g_rowDeferred) {
    g_rowDeferred = false;
    drawRowRegion();
  } else if (parkedIdle && now - tLastDraw > 33) {
    tLastDraw = now;
    uint8_t q = (uint8_t)(currentPulse() * 48.0f);   // ~7 steps across the breath
    if (q != lastPulseQ) {
      lastPulseQ = q;
      drawBoxRegion(framedIndex());  // box region only
    }
  }

  delay(5);
}