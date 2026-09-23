// CAN logger (no touch) - ESP32-C6-LCD-1.47
//
// Sketch folder and file must both be named can_logger_notouch_4.0.0
//
// VERSION 5.0.0
//
// Changelog
//   5.0.0  SD RING. Capture writes continuously to a 64 MB ring file on the
//          card (ring_store.cpp) through a RAM staging buffer. RECORD extracts
//          60 s before + 10 s after into an event file; capture never pauses.
//          History persists across reboots. Dropped-frame count on screen.
//          The storage engine now lives in ring_store.h/.cpp - three files
//          must sit together in the sketch folder.
//   4.0.4  backlight blanks after 20 s idle and wakes on any press. Also adds
//          PWM brightness control - the panel was running hot enough to
//          delaminate, and less backlight current means less heat.
//   4.0.3  stop reading GPIO8 as a button. On the touch board that was BOOT;
//          on this board it drives the onboard RGB LED, and reading a WS2812
//          data line through a pull-up oscillates. That was the phantom
//          press source. BOOT here is GPIO9 alone. Also adds INPUT_DEBUG,
//          which names the source of every press.
//   4.0.2  three more causes of phantom presses closed off: serial input now
//          only accepts 'r' and 'u' (a floating UART RX pin was decoding
//          noise as keypresses), the button probe runs after Wi-Fi and CAN
//          are up so it samples under real noise, and a runaway input is
//          auto-disabled at runtime.
//   4.0.1  orientation locked. External button auto-detected at boot and
//          ignored if nothing is wired, plus a 3-sample debounce on all
//          inputs. An unconnected GPIO3 was picking up enough noise to look
//          like rapid presses, flipping between RECORD and CANCEL.
//   4.0.0  PORTED to ESP32-C6-LCD-1.47, the non-touch board. Different SPI
//          pins, ST7789 instead of JD9853 (so no register table), no touch
//          controller, no IMU, 4 MB flash. CAN moves to the free block of
//          GPIO18/19/20/23 on the right header.
//   3.1.6  footer reads "SD Card" in green or "No SD" in red
//   3.1.5  external momentary record button on GPIO16, in parallel with the
//          onboard BOOT button. Short press = the screen's main action,
//          hold 0.6 s = secondary.
//   3.1.4  footer just reports whether the card is mounted. Free space is no
//          longer displayed, so SD.usedBytes() - which walks the whole FAT and
//          stalls for seconds on a large volume - is called once at boot and
//          then tracked incrementally instead of on every save.
//   3.1.3  re-apply the MISO pull-up after SPI.begin(). SD cards in SPI mode
//          need it, this board may not fit an external resistor, and bringing
//          the SPI peripheral up discards any pinMode() pull-up set earlier.
//   3.1.2  SD mount hardened: MISO re-asserted explicitly, four clock speeds
//          tried in turn, detailed diagnostics on every attempt
//   3.1.1  move struct Frame above the first function - the IDE injects
//          prototypes there, so any type used in a signature must precede it
//   3.1.0  SD card mounted. Events written as candump .log files, listed and
//          served from the card, oldest pruned when space runs low. Capture
//          resumes immediately after a save instead of freezing. The RING is
//          still in RAM - moving it to the card is 3.2.0.
//   3.0.0  REAL CAPTURE. Both TWAI channels, listen-only, into a RAM ring.
//          Automatic bitrate detection at boot. Live frame rates on screen.
//          Downloads serve actual captured traffic, not the generator.
//   2.1.1  park the CAN TX pins recessive at boot
//   2.1.0  synthetic traffic generator, streamed downloads
//   2.0.0  SoftAP raised at boot, web server, SSID always visible
//   1.5.0  SAVE dropped, review is countdown + CANCEL
//   1.4.1  touch working, orientation locked rot1/mx0
//   1.3.4  JD9853 init table
//   1.2.0  landscape layout
//
// LISTEN-ONLY THROUGHOUT. The controllers never drive the bus dominant: no
// ACK, no error frames. A wrong bitrate shows up in our error counters and
// puts nothing on the wire. There is no transmit call anywhere in this file.
//
// The RING is still in RAM, so the pre-trigger window is SECONDS, not the 60
// the design targets - the screen shows what you actually got. Saved events
// go to the card, so there is no longer a one-event limit and capture is only
// paused for the fraction of a second it takes to write the file.
//
// If no card is present everything still works, falling back to holding one
// event in RAM until you discard it.
//
// SPI NOTE: the card shares SCK/MOSI/MISO with the display. No mutex is
// needed because every SPI user - rendering, SD writes and the web server -
// runs in loop(). The CAN task never touches SPI. Keep it that way.
//
// Requires: Arduino_GFX (moononournation), arduino-esp32 core 3.1.0+
//   Tools -> USB CDC On Boot  -> Enabled
//   Tools -> Flash Size       -> 4MB   (this board has 4 MB, not 8)
//   Tools -> Partition Scheme -> Huge APP (3MB No OTA)
//
// INPUT: no touchscreen on this board. The external button and BOOT are the
// only controls, which is why the button is no longer optional.
//
// FILES that must sit beside this .ino in the sketch folder:
//     ring_store.h          ring_store.cpp
//     FreeSansBold24pt7b.h  FreeSansBold12pt7b.h

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Arduino_GFX_Library.h>
#include <SPI.h>
#include <SD.h>
#include "driver/gpio.h"
#include "driver/twai.h"
#include "ring_store.h"
#include "FreeSansBold24pt7b.h"
#include "FreeSansBold12pt7b.h"

#define FW_VERSION "5.0.0"

#define ORIENTATION_HUNT 0    // solved: rot 1, mx 0, my 0 carried over

enum State  { IDLE, REVIEW, SAVING, SAVED, NETINFO };
enum Action { ACT_NONE, ACT_PRIMARY, ACT_SECONDARY };

// Frame is defined in ring_store.h.


// ---------------------------------------------------------------- pins
// Shared SPI bus: LCD and TF card. GPIO4 and GPIO5 appear on the left header
// but are the card's chip-select and MISO - do not reuse them.
#define PIN_LCD_SCK   7
#define PIN_LCD_MOSI  6
#define PIN_LCD_MISO  5
#define PIN_SD_CS     4
#define PIN_LCD_CS   14
#define PIN_LCD_DC   15
#define PIN_LCD_RST  21
#define PIN_LCD_BL   22

// BOOT is GPIO9 on this board. GPIO8 drives the onboard RGB LED - do NOT
// read it as a button: a WS2812 data line held by a pull-up oscillates and
// reads as a stream of phantom presses.
#define PIN_BOOT      9

// External momentary record button: one leg to GPIO16, the other to GND,
// with a 1k resistor in series.
//
// The resistor is not optional. GPIO16 is U0TXD, and the ROM bootloader
// writes its startup log out of that pin on every reset - before any of our
// code runs. Holding the button through a reset would otherwise put the ROM's
// output driver into a dead short; 1k limits it to a harmless few mA.
//
// Set to -1 to wire in parallel with BOOT instead. GPIO3 is clean here - no
// boot function - so the 1k series resistor is belt-and-braces rather than
// strictly required, but keep it for the long dash run.
#define PIN_EXT_BTN   3

#define INPUT_DEBUG   0   // 1 = name the source of every press, and dump levels

// Backlight. The panel on this unit was overheating badly enough to
// delaminate, so it is blanked when idle and run below full brightness.
//   BL_TIMEOUT_MS  0 disables blanking entirely
//   BL_BRIGHTNESS  0-255. Lower is cooler; 160 is still clearly readable
#define BL_TIMEOUT_MS   20000
#define BL_BRIGHTNESS   160

// Bus A on the clean pair; bus B shares the (unused) IMU interrupt lines.
// Four consecutive free pins on the right header. No strapping pins, no boot
// functions, no shared peripherals - much cleaner than the touch board.
#define CAN0_TX GPIO_NUM_18
#define CAN0_RX GPIO_NUM_19
#define CAN1_TX GPIO_NUM_20
#define CAN1_RX GPIO_NUM_23

#define LCD_ROTATION  1
#define LCD_MIRROR_X  0
#define LCD_MIRROR_Y  0
#define LCD_INVERT    1
#define LCD_BGR       0

#define AP_SSID  "CANLOG"
#define AP_PASS  "canlogger"
#define AP_URL   "192.168.4.1"

Arduino_DataBus *bus = new Arduino_HWSPI(PIN_LCD_DC, PIN_LCD_CS,
                                         PIN_LCD_SCK, PIN_LCD_MOSI, PIN_LCD_MISO);
Arduino_GFX *gfx = new Arduino_ST7789(bus, PIN_LCD_RST, 0, false, 172, 320,
                                      34, 0, 34, 0);

static const int16_t SCR_W = 320;
static const int16_t SCR_H = 172;

static const uint16_t C_BG    = 0x0000;
static const uint16_t C_PANEL = 0x2124;
static const uint16_t C_TEXT  = 0xFFFF;
static const uint16_t C_DIM   = 0x630C;
static const uint16_t C_GREEN = 0x2D08;
static const uint16_t C_RED   = 0xD9C6;
static const uint16_t C_AMBER = 0xF504;
static const uint16_t C_BLUE  = 0x341A;
static const uint16_t C_OK    = 0x5710;   // brighter than C_GREEN, for text

// This board uses a genuine ST7789, so the JD9853 register table from the
// touch board is gone - Arduino_ST7789's own init is all that is needed.
static void lcd_reg_init() { }

static void applyOrientation(uint8_t rot, uint8_t mx, uint8_t my) {
  gfx->setRotation(rot & 3);

  uint8_t madctl;
  switch (rot & 3) {
    case 0:  madctl = 0x00; break;
    case 1:  madctl = 0x60; break;
    case 2:  madctl = 0xC0; break;
    default: madctl = 0xA0; break;
  }
  if (mx) madctl ^= 0x40;
  if (my) madctl ^= 0x80;
  if (LCD_BGR) madctl |= 0x08;

  bus->beginWrite();
  bus->writeC8D8(0x36, madctl);
  bus->endWrite();

  gfx->invertDisplay(LCD_INVERT);
}

// ---------------------------------------------------------------- touch
// No touch controller on this board. The stub keeps the input plumbing
// identical to the touch build, so pollTouch() simply never fires.
//
// This is also why GPIO18/19 are free for CAN here: on the touch board they
// carried the I2C bus for the touch controller and IMU.
static bool touchRead(int16_t &x, int16_t &y) {
  (void)x; (void)y;
  return false;
}
static void touchInit() { }

// ---------------------------------------------------------------- text
// Custom GFX fonts position by baseline, not top-left, so every label is
// placed via getTextBounds rather than arithmetic on character cells.
static void textCentred(const char *txt, const GFXfont *f, int16_t cx,
                        int16_t cy, uint16_t colour) {
  gfx->setFont(f);
  gfx->setTextSize(1);
  gfx->setTextColor(colour);
  int16_t x1, y1;
  uint16_t w, h;
  gfx->getTextBounds(txt, 0, 0, &x1, &y1, &w, &h);
  gfx->setCursor(cx - w / 2 - x1, cy - h / 2 - y1);
  gfx->print(txt);
}

static void textLeft(const char *txt, const GFXfont *f, int16_t x, int16_t cy,
                     uint16_t colour) {
  gfx->setFont(f);
  gfx->setTextSize(1);
  gfx->setTextColor(colour);
  int16_t x1, y1;
  uint16_t w, h;
  gfx->getTextBounds(txt, 0, 0, &x1, &y1, &w, &h);
  gfx->setCursor(x - x1, cy - h / 2 - y1);
  gfx->print(txt);
}

static void textRight(const char *txt, const GFXfont *f, int16_t xr,
                      int16_t cy, uint16_t colour) {
  gfx->setFont(f);
  gfx->setTextSize(1);
  gfx->setTextColor(colour);
  int16_t x1, y1;
  uint16_t w, h;
  gfx->getTextBounds(txt, 0, 0, &x1, &y1, &w, &h);
  gfx->setCursor(xr - w - x1, cy - h / 2 - y1);
  gfx->print(txt);
}


// ============================================================== CAN capture
//

// Capture plumbing only. The ring itself is in ring_store.cpp; the CAN task
// hands frames to ringPush(), which touches RAM only - never SPI.
static twai_handle_t canBus[2] = {nullptr, nullptr};
static int      canRate[2]     = {-1, -1};   // index into RATE_BPS, -1 = none
static uint32_t canFrames[2]   = {0, 0};     // running totals
static uint32_t canRateHz[2]   = {0, 0};     // frames/sec, recomputed each second

static const uint32_t RATE_BPS[]  = {125000, 250000, 500000, 1000000};
static const char    *RATE_NAME[] = {"125k", "250k", "500k", "1M"};

static twai_timing_config_t timingFor(int i) {
  switch (i) {
    case 0: { twai_timing_config_t t = TWAI_TIMING_CONFIG_125KBITS(); return t; }
    case 1: { twai_timing_config_t t = TWAI_TIMING_CONFIG_250KBITS(); return t; }
    case 2: { twai_timing_config_t t = TWAI_TIMING_CONFIG_500KBITS(); return t; }
    default:{ twai_timing_config_t t = TWAI_TIMING_CONFIG_1MBITS();   return t; }
  }
}

// A floating TXD can read as dominant and jam the bus. Hold both recessive
// before anything else runs; the TWAI driver remaps these pins on install.
static void parkTxRecessive() {
  pinMode(CAN0_TX, OUTPUT); digitalWrite(CAN0_TX, HIGH);
  pinMode(CAN1_TX, OUTPUT); digitalWrite(CAN1_TX, HIGH);
}

static bool canStart(uint8_t id, gpio_num_t tx, gpio_num_t rx, int rateIdx) {
  twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT(tx, rx, TWAI_MODE_LISTEN_ONLY);
  g.controller_id = id;
  g.rx_queue_len  = 256;
  twai_timing_config_t t = timingFor(rateIdx);
  twai_filter_config_t f = TWAI_FILTER_CONFIG_ACCEPT_ALL();
  if (twai_driver_install_v2(&g, &t, &f, &canBus[id]) != ESP_OK) return false;
  if (twai_start_v2(canBus[id]) != ESP_OK) {
    twai_driver_uninstall_v2(canBus[id]);
    canBus[id] = nullptr;
    return false;
  }
  return true;
}

static void canStop(uint8_t id) {
  if (!canBus[id]) return;
  twai_stop_v2(canBus[id]);
  twai_driver_uninstall_v2(canBus[id]);
  canBus[id] = nullptr;
}

// Sweeps the four standard rates listen-only and keeps the first that yields
// clean frames. Wrong rates produce errors in our counters and nothing on the
// wire, so this is safe to run against a live vehicle.
static int canDetect(uint8_t id, gpio_num_t tx, gpio_num_t rx) {
  for (int r = 0; r < 4; r++) {
    if (!canStart(id, tx, rx, r)) continue;
    uint32_t seen = 0, deadline = millis() + 700;
    twai_message_t m;
    while ((int32_t)(deadline - millis()) > 0) {
      while (twai_receive_v2(canBus[id], &m, 0) == ESP_OK) seen++;
      delay(2);
    }
    twai_status_info_t st;
    twai_get_status_info_v2(canBus[id], &st);
    canStop(id);
    Serial.printf("  CAN%u @ %-5s frames %5lu  errors %5lu\n", id, RATE_NAME[r],
                  (unsigned long)seen, (unsigned long)st.bus_error_count);
    if (seen > 8 && st.bus_error_count < seen / 4) return r;
  }
  return -1;
}

// Runs above the Arduino loop so Wi-Fi and rendering cannot starve capture.
static void canTask(void *) {
  twai_message_t m;
  for (;;) {
    for (uint8_t b = 0; b < 2; b++) {
      if (!canBus[b]) continue;
      while (twai_receive_v2(canBus[b], &m, 0) == ESP_OK) {
        canFrames[b]++;
        ringPush(b, m);
      }
    }
    vTaskDelay(1);
  }
}

// ============================================================== storage
// Events are written as candump text rather than packed binary. Three times
// the size, but the card can be pulled and read in any text editor without
// this firmware in the loop - worth it for a file you only write on demand.
// The continuous ring in 3.2.0 will be binary, where the size matters.
#define EVT_DIR   "/events"
#define KEEP_FREE_MB 8             // prune oldest below this much free space.
                                   // (the 64 MB ring already lives on the card)

static bool needsRedraw = true;   // declared here: the web handlers touch it

static bool     sdReady   = false;
static uint32_t sdFreeMB  = 0;      // cached, see sdMeasureFree()

// Free space is expensive to measure: SD.usedBytes() walks the entire FAT,
// which on a large volume takes seconds. Nothing on screen needs it, and only
// pruning cares, so it is measured once and then tracked as files come and go.
static void sdMeasureFree() {
  if (!sdReady) { sdFreeMB = 0; return; }
  uint64_t total = SD.totalBytes(), used = SD.usedBytes();
  sdFreeMB = (uint32_t)((total > used ? total - used : 0) / 1048576ULL);
}

static const char *cardTypeName(uint8_t t) {
  switch (t) {
    case CARD_NONE:    return "none";
    case CARD_MMC:     return "MMC";
    case CARD_SD:      return "SDSC";
    case CARD_SDHC:    return "SDHC/SDXC";
    default:           return "unknown";
  }
}

// Mounting shares the display's SPI bus, which causes two specific problems.
//
// First, the panel is write-only, so depending on how the graphics library
// brought the bus up, MISO (GPIO3) may never have been attached to the SPI
// peripheral at all. The card would then be selected, receive commands and
// reply into a pin nobody is listening to. So the bus pins are re-asserted
// here, explicitly including MISO.
//
// Second, 20 MHz is optimistic over shared traces with a card socket on the
// end. We walk down through slower clocks rather than declaring failure.
static bool sdInit() {
  SPI.begin(PIN_LCD_SCK, PIN_LCD_MISO, PIN_LCD_MOSI, -1);

  // Raw SPI probing showed the card only answers with MISO pulled up. Setting
  // it via pinMode() before SPI.begin() does not survive: handing the pin to
  // the SPI peripheral discards it. Applying it at the GPIO layer here does
  // survive, and SD.begin() brings the bus up again, so re-apply per attempt.
  gpio_set_pull_mode((gpio_num_t)PIN_LCD_MISO, GPIO_PULLUP_ONLY);

  pinMode(PIN_SD_CS, OUTPUT);
  digitalWrite(PIN_SD_CS, HIGH);
  delay(10);

  static const uint32_t speeds[] = {20000000, 10000000, 4000000, 1000000};

  for (int i = 0; i < 4; i++) {
    Serial.printf("SD: trying %lu kHz ... ", (unsigned long)(speeds[i] / 1000));
    gpio_set_pull_mode((gpio_num_t)PIN_LCD_MISO, GPIO_PULLUP_ONLY);

    if (!SD.begin(PIN_SD_CS, SPI, speeds[i])) {
      Serial.println("begin() failed");
      SD.end();
      delay(20);
      continue;
    }

    uint8_t t = SD.cardType();
    if (t == CARD_NONE) {
      // begin() succeeded but no card responded - almost always wiring,
      // an empty slot, or a filesystem the driver cannot read.
      Serial.println("mounted, but card type reports NONE");
      SD.end();
      delay(20);
      continue;
    }

    Serial.printf("OK  type %s  size %lu MB\n", cardTypeName(t),
                  (unsigned long)(SD.cardSize() / 1048576ULL));
    sdReady = true;
    if (!SD.exists(EVT_DIR) && !SD.mkdir(EVT_DIR))
      Serial.println("SD: could not create " EVT_DIR);
    sdMeasureFree();               // once, at boot
    Serial.printf("SD: %lu MB free\n", (unsigned long)sdFreeMB);
    return true;
  }

  Serial.println("SD: no card mounted at any speed.");
  Serial.println("    check: card seated fully");
  Serial.println("           formatted FAT32 or FAT16, NOT exFAT");
  Serial.println("           card is 32 GB or smaller");
  return false;
}

static uint16_t nextEventIndex() {
  uint16_t hi = 0;
  File dir = SD.open(EVT_DIR);
  if (!dir) return 1;
  for (File f = dir.openNextFile(); f; f = dir.openNextFile()) {
    const char *n = strrchr(f.name(), '/');
    n = n ? n + 1 : f.name();
    if (!strncmp(n, "evt_", 4)) {
      uint16_t v = (uint16_t)atoi(n + 4);
      if (v > hi) hi = v;
    }
    f.close();
  }
  dir.close();
  return hi + 1;
}

// Deletes the lowest-numbered event, which is the oldest since indices only
// ever increase. Returns false when there is nothing left to remove.
static bool deleteOldestEvent() {
  uint16_t lo = 0xFFFF;
  char victim[48] = {0};
  File dir = SD.open(EVT_DIR);
  if (!dir) return false;
  for (File f = dir.openNextFile(); f; f = dir.openNextFile()) {
    const char *n = strrchr(f.name(), '/');
    n = n ? n + 1 : f.name();
    if (!strncmp(n, "evt_", 4)) {
      uint16_t v = (uint16_t)atoi(n + 4);
      if (v < lo) { lo = v; snprintf(victim, sizeof(victim), EVT_DIR "/%s", n); }
    }
    f.close();
  }
  dir.close();
  if (!victim[0]) return false;
  Serial.printf("pruning %s\n", victim);
  return SD.remove(victim);
}

static void pruneIfNeeded() {
  if (!sdReady) return;
  // The running figure drifts, so re-measure before acting on it - but only
  // when it claims we are getting close, not on every save.
  if (sdFreeMB > KEEP_FREE_MB * 2) return;
  sdMeasureFree();

  int guard = 0;
  while (sdFreeMB < KEEP_FREE_MB && guard++ < 20) {
    if (!deleteOldestEvent()) break;
    sdMeasureFree();
  }
}

// ============================================================== network
static WebServer server(80);
static bool clientConnected() { return WiFi.softAPgetStationNum() > 0; }

static String statusHtml() {
  char b[400];
  snprintf(b, sizeof(b),
    "<table><tr><td>bus A</td><td>%s</td><td>%lu frames</td><td>%lu/s</td></tr>"
    "<tr><td>bus B</td><td>%s</td><td>%lu frames</td><td>%lu/s</td></tr></table>",
    canRate[0] < 0 ? "no traffic" : RATE_NAME[canRate[0]],
    (unsigned long)canFrames[0], (unsigned long)canRateHz[0],
    canRate[1] < 0 ? "no traffic" : RATE_NAME[canRate[1]],
    (unsigned long)canFrames[1], (unsigned long)canRateHz[1]);
  return String(b);
}

static String eventListHtml() {
  if (!sdReady) return "<p class=empty>No card - capture is disabled.</p>";

  File dir = SD.open(EVT_DIR);
  if (!dir) return "<p class=empty>Could not open " EVT_DIR "</p>";

  String s2 = "<ul>";
  uint16_t n = 0;
  for (File f = dir.openNextFile(); f; f = dir.openNextFile()) {
    if (!f.isDirectory()) {
      const char *nm = strrchr(f.name(), '/');
      nm = nm ? nm + 1 : f.name();
      char row[300];
      snprintf(row, sizeof(row),
               "<li><div class=n><b>%s</b><span>%lu.%lu MB</span></div>"
               "<a href='/download?f=%s'>get</a>"
               "<a class=x href='/delete?f=%s'>delete</a></li>",
               nm, (unsigned long)(f.size() / 1048576UL),
               (unsigned long)((f.size() % 1048576UL) * 10 / 1048576UL), nm, nm);
      s2 += row;
      n++;
    }
    f.close();
  }
  dir.close();
  s2 += "</ul>";
  if (!n) s2 = "<p class=empty>No events yet. Press RECORD on the device.</p>";
  return s2;
}

static void handleRoot() {
  String p =
    "<!doctype html><meta charset=utf-8>"
    "<meta name=viewport content='width=device-width,initial-scale=1'>"
    "<title>CAN logger</title><style>"
    "body{font-family:system-ui,sans-serif;margin:0;padding:1.5rem;"
    "background:#14161a;color:#e8e8e6;line-height:1.6}"
    "h1{font-size:1.25rem;margin:0 0 .25rem}"
    ".sub{color:#8a8a86;font-size:.85rem;margin:0 0 1.5rem}"
    "table{border-collapse:collapse;margin:0 0 1.5rem;font-size:.9rem}"
    "td{padding:.3rem 1.2rem .3rem 0;border-bottom:1px solid #2a2d33}"
    "ul{list-style:none;padding:0;margin:0}"
    "li{display:flex;align-items:center;gap:1rem;padding:.8rem 0;"
    "border-bottom:1px solid #2a2d33}"
    ".n{flex:1;min-width:0}"
    ".n b{display:block;font-weight:500;font-family:ui-monospace,monospace}"
    ".n span{color:#8a8a86;font-size:.8rem}"
    "a{color:#6cb6ff;text-decoration:none}"
    "a.x{color:#d97070}"
    "a.dl{display:inline-block;background:#2d6cdf;color:#fff;padding:.6rem 1.2rem;"
    "border-radius:6px}"
    ".empty{color:#8a8a86}"
    "</style><h1>CAN logger</h1><p class=sub>firmware " FW_VERSION "</p>";
  p += statusHtml();
  {
    RingStats rs = ringStats();
    char card[260];
    if (rs.ready)
      snprintf(card, sizeof(card),
               "<p class=sub>ring: %.0f s of history this boot &middot; "
               "%lu / %lu records &middot; dropped %lu &middot; boot #%lu</p>",
               rs.spanSeconds, (unsigned long)rs.records,
               (unsigned long)rs.capacity, (unsigned long)rs.dropped,
               (unsigned long)rs.bootCount);
    else
      snprintf(card, sizeof(card), "<p class=sub>no card - capture disabled</p>");
    p += card;
  }
  p += eventListHtml();
  server.send(200, "text/html", p);
}

// Rejects anything with a path separator: filenames come from a query string,
// so they are untrusted input even on our own access point.
static bool safeName(const String &n) {
  if (!n.length() || n.length() > 40) return false;
  if (n.indexOf('/') >= 0 || n.indexOf('\\') >= 0 || n.indexOf("..") >= 0)
    return false;
  return true;
}

static void handleDelete() {
  String n = server.arg("f");
  if (!sdReady || !safeName(n)) { server.send(400, "text/plain", "bad request"); return; }
  char path[64];
  snprintf(path, sizeof(path), EVT_DIR "/%s", n.c_str());
  File victim = SD.open(path, FILE_READ);
  uint32_t mb = victim ? (uint32_t)(victim.size() / 1048576ULL) : 0;
  if (victim) victim.close();
  SD.remove(path);
  sdFreeMB += mb;
  server.sendHeader("Location", "/");
  server.send(303, "text/plain", "");
}

static void handleDownload() {
  String n = server.arg("f");
  if (!sdReady || !safeName(n)) { server.send(400, "text/plain", "bad name"); return; }
  char path[64];
  snprintf(path, sizeof(path), EVT_DIR "/%s", n.c_str());
  File f = SD.open(path, FILE_READ);
  if (!f) { server.send(404, "text/plain", "not found"); return; }
  char disp[80];
  snprintf(disp, sizeof(disp), "attachment; filename=%s", n.c_str());
  server.sendHeader("Content-Disposition", disp);
  server.streamFile(f, "text/plain");
  f.close();
}

static void startAP() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  server.on("/", handleRoot);
  server.on("/download", handleDownload);
  server.on("/delete", handleDelete);
  server.begin();
  Serial.printf("SoftAP %s  pass %s  http://%s\n", AP_SSID, AP_PASS,
                WiFi.softAPIP().toString().c_str());
}


// ============================================================== layout
static const int16_t HDR_Y = 15, DIV_Y = 30;
static const int16_t STAT_Y = 44;
static const int16_t REC_X = 16, REC_Y = 58, REC_W = 288, REC_H = 76;
static const int16_t FTR_X = 16, FTR_Y = 140, FTR_W = 288, FTR_H = 28;
static const int16_t CD_Y = 48, CD_BAND_Y = 34, CD_BAND_H = 30;
static const int16_t CAN_X = 16, CAN_Y = 70, CAN_W = 288, CAN_H = 92;
static const int16_t STP_X = 16, STP_Y = 110, STP_W = 288, STP_H = 50;

// ============================================================== state
static State state = IDLE;
static uint32_t stateEnteredAt = 0;
static uint32_t lastSecShown = 0xFFFFFFFF;
static char     lastEventName[24] = "";
static uint32_t lastEventFrames  = 0;

static const uint32_t POST_TRIGGER_MS = 10000;
static const uint32_t LONG_PRESS_MS   = 600;

static void enter(State s) {
  state = s;
  stateEnteredAt = millis();
  lastSecShown = 0xFFFFFFFF;
  needsRedraw = true;
}
static uint32_t elapsed() { return millis() - stateEnteredAt; }

// ============================================================== render
static void drawHeader() {
  textLeft("CAN LOGGER", &FreeSansBold12pt7b, 8, HDR_Y, C_TEXT);
  textRight("v" FW_VERSION, &FreeSansBold12pt7b, SCR_W - 8, HDR_Y, C_DIM);
  gfx->drawFastHLine(8, DIV_Y, SCR_W - 16, C_DIM);
}

static void drawCountdown() {
  uint32_t left = (POST_TRIGGER_MS - elapsed() + 999) / 1000;
  char b[32];
  snprintf(b, sizeof(b), "capturing  %lus", (unsigned long)left);
  gfx->fillRect(0, CD_BAND_Y, SCR_W, CD_BAND_H, C_BG);
  textCentred(b, &FreeSansBold12pt7b, SCR_W / 2, CD_Y, C_AMBER);
}

// Live rates, redrawn once a second as a strip so the screen never flashes.
static void drawStats() {
  RingStats rs = ringStats();
  char b[48];
  if (rs.dropped)
    snprintf(b, sizeof(b), "A %lu/s  B %lu/s  drop %lu",
             (unsigned long)canRateHz[0], (unsigned long)canRateHz[1],
             (unsigned long)rs.dropped);
  else
    snprintf(b, sizeof(b), "A %lu/s     B %lu/s",
             (unsigned long)canRateHz[0], (unsigned long)canRateHz[1]);
  gfx->fillRect(0, STAT_Y - 12, SCR_W, 26, C_BG);
  bool live = (canRateHz[0] + canRateHz[1]) > 0;
  textCentred(b, &FreeSansBold12pt7b, SCR_W / 2, STAT_Y,
              rs.dropped ? C_AMBER : (live ? C_OK : C_DIM));
}

static void render() {
  gfx->fillScreen(C_BG);
  drawHeader();
  char b[48];

  switch (state) {
    case IDLE:
      drawStats();
      gfx->fillRoundRect(REC_X, REC_Y, REC_W, REC_H, 14, C_GREEN);
      textCentred("RECORD", &FreeSansBold24pt7b, SCR_W / 2,
                  REC_Y + REC_H / 2, C_TEXT);
      gfx->fillRoundRect(FTR_X, FTR_Y, FTR_W, FTR_H, 8, C_PANEL);
      textLeft(AP_SSID, &FreeSansBold12pt7b, FTR_X + 12, FTR_Y + FTR_H / 2,
               clientConnected() ? C_GREEN : C_BLUE);
      textRight(sdReady ? "SD Card" : "No SD", &FreeSansBold12pt7b,
                FTR_X + FTR_W - 12, FTR_Y + FTR_H / 2,
                sdReady ? C_OK : C_RED);
      break;

    case REVIEW:
      drawCountdown();
      gfx->fillRoundRect(CAN_X, CAN_Y, CAN_W, CAN_H, 16, C_RED);
      textCentred("CANCEL", &FreeSansBold24pt7b, SCR_W / 2,
                  CAN_Y + CAN_H / 2, C_TEXT);
      break;

    case SAVING:
      textCentred("writing", &FreeSansBold24pt7b, SCR_W / 2, 100, C_AMBER);
      break;

    case SAVED: {
      textCentred("SAVED", &FreeSansBold24pt7b, SCR_W / 2, 70, C_GREEN);
      textCentred(lastEventName, &FreeSansBold12pt7b, SCR_W / 2, 108, C_TEXT);
      snprintf(b, sizeof(b), "%lu frames", (unsigned long)lastEventFrames);
      textCentred(b, &FreeSansBold12pt7b, SCR_W / 2, 136, C_DIM);
      break;
    }

    case NETINFO:
      textCentred("wifi    " AP_SSID, &FreeSansBold12pt7b, SCR_W / 2, 46, C_TEXT);
      textCentred("pass    " AP_PASS, &FreeSansBold12pt7b, SCR_W / 2, 72, C_DIM);
      textCentred(AP_URL, &FreeSansBold12pt7b, SCR_W / 2, 96,
                  clientConnected() ? C_GREEN : C_BLUE);
      gfx->fillRoundRect(STP_X, STP_Y, STP_W, STP_H, 12, C_PANEL);
      textCentred("BACK", &FreeSansBold24pt7b, SCR_W / 2,
                  STP_Y + STP_H / 2, C_TEXT);
      break;
  }
  needsRedraw = false;
}

// ============================================================== input
#if PIN_EXT_BTN >= 0
static bool extBtnPresent = false;

// A wired, unpressed button holds the pin solidly high through the pull-up.
// A bare header pin next to a switching regulator does not - it picks up
// enough noise to cross the logic threshold, and every dip reads as a press.
// So sample it for a moment at boot and only trust the pin if it is rock
// steady. This also means one binary serves units with and without a button.
static void extBtnProbe() {
  pinMode(PIN_EXT_BTN, INPUT_PULLUP);
  delay(20);
  int lows = 0;
  for (int i = 0; i < 50; i++) {
    if (digitalRead(PIN_EXT_BTN) == LOW) lows++;
    delay(2);
  }
  extBtnPresent = (lows == 0);
  Serial.printf("external button GPIO%d: %s  (%d/50 low samples)\n",
                PIN_EXT_BTN,
                extBtnPresent ? "detected, enabled"
                              : "not detected, ignored", lows);
  if (lows == 50)
    Serial.println("   held down or shorted to ground at boot - release and reset");
}
#endif

// Any input must read the same for five consecutive polls before it counts.
// At a 20 ms loop that is 100 ms of stability: still far shorter than a real
// press, but long enough to reject sustained interference.
// ---------------------------------------------------------- backlight
// PWM rather than a plain digitalWrite, so brightness can be reduced. The
// panel gets hot at full drive; this cuts current roughly proportionally.
static bool blOn = false;
static uint32_t blLastActivity = 0;

static void backlightSet(bool on) {
  if (on == blOn) return;
  blOn = on;
  ledcWrite(PIN_LCD_BL, on ? BL_BRIGHTNESS : 0);
}

// Called on any input, and whenever the device does something worth seeing.
static void backlightWake() {
  blLastActivity = millis();
  backlightSet(true);
}

static void backlightTick() {
#if BL_TIMEOUT_MS > 0
  // Never blank mid-capture: the countdown is the one thing you need to see.
  if (state == REVIEW || state == SAVING) { blLastActivity = millis(); return; }
  if (blOn && (millis() - blLastActivity) > BL_TIMEOUT_MS) backlightSet(false);
#endif
}

static const char *lastPressSource = "?";

static bool buttonDown() {
  static bool state = false;
  static uint8_t agree = 0;

  bool boot = (digitalRead(PIN_BOOT) == LOW);
  bool ext  = false;
#if PIN_EXT_BTN >= 0
  ext = extBtnPresent && (digitalRead(PIN_EXT_BTN) == LOW);
#endif
  bool raw = boot || ext;
  if (raw) lastPressSource = boot ? "BOOT (GPIO9)" : "button (GPIO3)";

  if (raw == state) { agree = 0; return state; }
  if (++agree >= 5) { state = raw; agree = 0; }
  return state;
}

// Last line of defence. If the input produces presses faster than a human
// could, something is oscillating - stop trusting it rather than making the
// UI unusable.
#if PIN_EXT_BTN >= 0
static void extBtnWatchdog() {
  static uint32_t windowStart = 0, count = 0;
  if (!extBtnPresent) return;
  uint32_t now = millis();
  if (now - windowStart > 3000) { windowStart = now; count = 0; }
  if (++count > 6) {
    extBtnPresent = false;
    Serial.println("external button disabled: implausible press rate, "
                   "treating GPIO3 as unconnected");
  }
}
#endif

static Action pollButton() {
  static bool wasDown = false;
  static uint32_t downAt = 0;
  static bool fired = false;

  bool down = buttonDown();
  Action a = ACT_NONE;
  if (down && !wasDown) { downAt = millis(); fired = false; }
  if (down && !fired && (millis() - downAt) >= LONG_PRESS_MS) { fired = true; a = ACT_SECONDARY; }
  if (!down && wasDown && !fired) a = ACT_PRIMARY;
  wasDown = down;
  if (a != ACT_NONE) backlightWake();
  if (a != ACT_NONE) {
#if INPUT_DEBUG
    Serial.printf("press: %s -> %s\n", lastPressSource,
                  a == ACT_PRIMARY ? "PRIMARY" : "SECONDARY");
#endif
#if PIN_EXT_BTN >= 0
    extBtnWatchdog();
#endif
    return a;
  }

  // Only these two characters do anything. Previously any byte counted as a
  // press, which meant that if Serial were mapped to UART0 with its RX pin
  // floating, decoded line noise would fire presses continuously.
  while (Serial.available()) {
    int c = Serial.read();
    if (c == 'u' || c == 'U') { lastPressSource = "serial"; return ACT_SECONDARY; }
    if (c == 'r' || c == 'R') { lastPressSource = "serial"; return ACT_PRIMARY; }
#if INPUT_DEBUG
    Serial.printf("serial byte ignored: 0x%02X\n", c);
#endif
  }
  return ACT_NONE;
}

static bool inRect(int16_t x, int16_t y, int16_t rx, int16_t ry, int16_t rw, int16_t rh) {
  return x >= rx && x < rx + rw && y >= ry && y < ry + rh;
}

static Action pollTouch() {
  int16_t x, y;
  if (!touchRead(x, y)) return ACT_NONE;
  static uint32_t lastTap = 0;
  if (millis() - lastTap < 250) return ACT_NONE;

  Action a = ACT_NONE;
  switch (state) {
    case IDLE:
      if (inRect(x, y, REC_X, REC_Y, REC_W, REC_H))      a = ACT_PRIMARY;
      else if (inRect(x, y, FTR_X, FTR_Y, FTR_W, FTR_H)) a = ACT_SECONDARY;
      break;
    case REVIEW:
      if (inRect(x, y, CAN_X, CAN_Y, CAN_W, CAN_H))      a = ACT_PRIMARY;
      break;
    case NETINFO:
      if (inRect(x, y, STP_X, STP_Y, STP_W, STP_H))      a = ACT_PRIMARY;
      break;
    default:
      break;
  }
  if (a != ACT_NONE) lastTap = millis();
  return a;
}


// ============================================================== lifecycle
void setup() {
  parkTxRecessive();
  Serial.begin(115200);

  pinMode(PIN_SD_CS, OUTPUT); digitalWrite(PIN_SD_CS, HIGH);
  pinMode(PIN_BOOT, INPUT_PULLUP);
  // 5 kHz, 8-bit PWM. Well above audible, and the panel does not care.
  ledcAttach(PIN_LCD_BL, 5000, 8);
  backlightWake();

  if (!gfx->begin()) Serial.println("gfx begin failed");
  lcd_reg_init();
  touchInit();
  applyOrientation(LCD_ROTATION, LCD_MIRROR_X, LCD_MIRROR_Y);

  Serial.println("\nCAN logger v" FW_VERSION " - listen-only, cannot transmit");


  // Mount before the first real draw: if re-asserting the SPI pins upsets the
  // panel, it shows up here rather than being blamed on something later.
  sdInit();

  // First boot allocates a 64 MB ring file, which takes about a minute over
  // SPI. Say so on screen rather than looking hung. Every later boot resumes
  // the existing ring in a fraction of a second.
  gfx->fillScreen(C_BG);
  drawHeader();
  if (sdReady) {
    textCentred("preparing storage", &FreeSansBold12pt7b, SCR_W / 2, 80, C_AMBER);
    textCentred("first boot takes a minute", &FreeSansBold12pt7b, SCR_W / 2, 110, C_DIM);
    if (!ringBegin()) Serial.println("ring: unavailable - capture disabled");
    sdMeasureFree();               // ring file now exists; re-measure once
  } else {
    Serial.println("no card - capture disabled");
  }

  gfx->fillScreen(C_BG);
  drawHeader();
  textCentred("detecting buses", &FreeSansBold12pt7b, SCR_W / 2, 90, C_AMBER);

  startAP();

  Serial.println("detecting bitrates:");
  canRate[0] = canDetect(0, CAN0_TX, CAN0_RX);
  canRate[1] = canDetect(1, CAN1_TX, CAN1_RX);

  // Nothing found means the bus may simply be asleep. Sit at 500k listening
  // so traffic is captured if it starts later.
  for (uint8_t b = 0; b < 2; b++) {
    int r = (canRate[b] < 0) ? 2 : canRate[b];
    gpio_num_t tx = b ? CAN1_TX : CAN0_TX;
    gpio_num_t rx = b ? CAN1_RX : CAN0_RX;
    if (canStart(b, tx, rx, r))
      Serial.printf("CAN%u listening at %s%s\n", b, RATE_NAME[r],
                    canRate[b] < 0 ? "  (nothing detected, default)" : "");
    else
      Serial.printf("CAN%u failed to start\n", b);
  }

  xTaskCreate(canTask, "can", 4096, nullptr, 5, nullptr);

  // Probed last, deliberately: the radio and both CAN channels are running by
  // now, so the pin is sampled under the same interference it will face in
  // use. Probing in a quiet system was declaring a floating pin healthy.
#if PIN_EXT_BTN >= 0
  extBtnProbe();
#endif

  enter(IDLE);
}

void loop() {
  ringService();                   // drain staging to the card
  server.handleClient();

  // Recompute frame rates once a second
  static uint32_t lastRate = 0, lastCount[2] = {0, 0};
  if (millis() - lastRate >= 1000) {
    lastRate = millis();
    for (uint8_t b = 0; b < 2; b++) {
      canRateHz[b] = canFrames[b] - lastCount[b];
      lastCount[b] = canFrames[b];
    }
    if (state == IDLE) drawStats();
  }

#if INPUT_DEBUG
  static uint32_t lastDump = 0;
  if (millis() - lastDump >= 2000) {
    lastDump = millis();
    Serial.printf("levels: GPIO9=%d GPIO3=%d extPresent=%d state=%d\n",
                  digitalRead(PIN_BOOT),
#if PIN_EXT_BTN >= 0
                  digitalRead(PIN_EXT_BTN), (int)extBtnPresent,
#else
                  -1, 0,
#endif
                  (int)state);
  }
#endif

  backlightTick();

  Action a = pollButton();
  if (a == ACT_NONE) a = pollTouch();

  switch (state) {
    case IDLE:
      if (a == ACT_PRIMARY) {
        if (!ringIsReady()) {
          Serial.println("RECORD ignored - no ring (card missing?)");
          break;
        }
        ringMarkTrigger();               // t=0 is right now
        Serial.println("RECORD - post-trigger window open");
        enter(REVIEW);
      } else if (a == ACT_SECONDARY) {
        enter(NETINFO);
      }
      break;

    case REVIEW:
      if (a == ACT_PRIMARY) {
        Serial.println("CANCELLED - ring keeps running");
        enter(IDLE);
      } else if (elapsed() >= POST_TRIGGER_MS) {
        enter(SAVING);
      } else {
        uint32_t s = elapsed() / 1000;
        if (s != lastSecShown) { lastSecShown = s; drawCountdown(); }
      }
      break;

    case SAVING: {
      // By now POST_TRIGGER_MS has elapsed since the press, so the "after"
      // half of the window is already on the card. Capture keeps running
      // the entire time - extraction only reads.
      pruneIfNeeded();
      uint16_t idx = nextEventIndex();
      char path[48];
      snprintf(path, sizeof(path), EVT_DIR "/evt_%03u.log", idx);

      uint32_t began  = millis();
      uint32_t frames = ringExtract(PRE_TRIGGER_MS, POST_TRIGGER_MS, path);

      if (frames) {
        snprintf(lastEventName, sizeof(lastEventName), "evt_%03u.log", idx);
        lastEventFrames = frames;
        File f = SD.open(path, FILE_READ);
        uint32_t bytes = f ? f.size() : 0;
        if (f) f.close();
        uint32_t mb = bytes / 1048576UL;
        sdFreeMB = (sdFreeMB > mb) ? (sdFreeMB - mb) : 0;
        Serial.printf("wrote %s  %lu frames  %lu KB  in %lu ms\n",
                      lastEventName, (unsigned long)frames,
                      (unsigned long)(bytes / 1024),
                      (unsigned long)(millis() - began));
        enter(SAVED);
      } else {
        Serial.println("extract produced no frames - nothing saved");
        SD.remove(path);
        enter(IDLE);
      }
      break;
    }

    case SAVED:
      if (a != ACT_NONE || elapsed() >= 2200) enter(IDLE);
      break;

    case NETINFO:
      if (a == ACT_PRIMARY) enter(IDLE);
      break;
  }

  if (needsRedraw) render();
  delay(20);
}
