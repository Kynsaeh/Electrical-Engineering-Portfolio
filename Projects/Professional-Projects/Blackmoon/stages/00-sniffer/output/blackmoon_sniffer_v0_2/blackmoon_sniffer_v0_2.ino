// =============================================================================
//  blackmoon_sniffer_v0_2.ino
//  Black Moon PRND shifter node — Stage 0: CAN3 sniffer
//
//  Board:  Waveshare ESP32-S3-Relay-6CH  (build as "ESP32S3 Dev Module",
//          USB CDC On Boot: Enabled, arduino-esp32 3.3.10)
//  Bus:    AEM VCU275 CAN3, 500 kbps, terminated at the VCU.
//          SN65HVD230 on GPIO 15 (TX -> D) / 16 (RX <- R). Remove the 120R.
//
//  What it does
//    * TWAI in LISTEN_ONLY. The node is electrically incapable of sending.
//    * Per-ID bus census with frame rate and an estimated bus load.
//    * Decodes 0x2F0A000 (M100, 100 ms) per the VCU275 manual bit table and
//      prints every change of Run_Mode_State / Drive_Mode_State / OPState /
//      Start_Safe. Counts every Drive_Mode_State value seen (bench test 1).
//    * Captures 0x2F0A048 byte 0 (DG1..DG8 digital input states).
//
//  What it never does
//    * Touch a relay pin. GPIO 1/2/41/42/45/46 are left high-impedance.
//    * Transmit on CAN.
//
//  Serial commands (115200, USB CDC)
//    b  bus census (per-ID counts, Hz, DLC, last data, load estimate)
//    g  gear census (histogram of Drive_Mode_State, Run_Mode, OPState, Start_Safe)
//    d  raw dump of the last 0x2F0A000 and 0x2F0A048 with bit fields
//    c  clear census counters
//    p  toggle the 5 s periodic status line
//    h  help
//
//  Gear numbering is VCU native: 0=P 1=R 2=N 3=D. Not the Build A mesh numbering.
// =============================================================================

#include <Arduino.h>
#include "driver/twai.h"

// ------------------------------------------------------------------ identity
#define FW_NAME     "blackmoon_sniffer"
#define FW_VERSION  "0.2"
#define FW_STAGE    "0 (sniffer) - RELAYS NOT DRIVEN - CAN LISTEN_ONLY"

// ------------------------------------------------------------------ pins
#define PIN_CAN_TX   15
#define PIN_CAN_RX   16
#define PIN_RGB      38     // onboard WS2812B, node health


// ------------------------------------------------------------------ CAN
#define CAN_BITRATE          500000UL
#define CAN_RX_QUEUE_LEN     256
#define VCU_ID_STATE         0x2F0A000UL   // M100: Run/Drive mode, OPState, Start_Safe
#define VCU_ID_DG            0x2F0A048UL   // byte 0 = DG1..DG8 (DG1 = bit 7)

// ------------------------------------------------------------------ timing
#define STALE_MS             3000
#define STATUS_PERIOD_MS     5000
#define SERIAL_WAIT_MS       2000

// ------------------------------------------------------------------ census
#define MAX_IDS              128
#define STUFF_FACTOR         1.2f          // flat bit-stuffing over-estimate

// ------------------------------------------------------------------ types
struct IdStat {
  uint32_t id;
  bool     ext;
  uint8_t  dlc;
  uint32_t count;
  uint32_t lastMs;
  uint32_t minGapMs;
  uint8_t  data[8];
};

struct VcuFields {
  uint8_t runMode;     // bits 8..9    d[1] & 0x03
  uint8_t driveMode;   // bits 10..13  (d[1] >> 2) & 0x0F
  uint8_t opState;     // bits 18..23  (d[2] >> 2) & 0x3F
  uint8_t mc1Enable;   // bit 30       (d[3] >> 6) & 1
  uint8_t startSafe;   // bit 31       (d[3] >> 7) & 1
};

struct VcuTruth {
  bool      seen;
  uint32_t  frames;
  uint32_t  lastMs;
  uint8_t   dlc;
  uint8_t   data[8];
  VcuFields f;
};

struct GearCensus {
  uint32_t frames;
  uint32_t dm[16];
  uint32_t rm[4];
  uint32_t op[64];
  uint32_t ss[2];
};

struct DgState {
  bool     seen;
  uint32_t lastMs;
  uint8_t  byte0;
};

// ------------------------------------------------------------------ globals
static twai_handle_t g_can   = nullptr;
static portMUX_TYPE  g_lock  = portMUX_INITIALIZER_UNLOCKED;

static IdStat        g_ids[MAX_IDS];
static IdStat        g_idsCopy[MAX_IDS];
static int           g_idCount     = 0;
static bool          g_idOverflow  = false;
static uint32_t      g_frames      = 0;
static uint32_t      g_censusStart = 0;

static VcuTruth      g_vcu;
static GearCensus    g_census;
static DgState       g_dg;

static bool          g_periodic     = true;
static uint32_t      g_lastStatusMs = 0;
static bool          g_printedOnce  = false;
static VcuFields     g_lastPrinted;
static bool          g_dgPrintedOnce = false;
static uint8_t       g_dgLastPrinted = 0;
static int8_t        g_rgbState     = -1;   // 0 never, 1 fresh, 2 stale

// ------------------------------------------------------------------ RGB helper
// Bench finding 2026-09-22: this board's WS2812 takes its bytes in RGB order,
// not the GRB order the core's rgbLedWrite() assumes. Writing pure red lit the
// LED green. Swap R and G here so every colour in this file reads as written.
static void rgbWrite(uint8_t r, uint8_t g, uint8_t b) { rgbLedWrite(PIN_RGB, g, r, b); }

// ------------------------------------------------------------------ names
static const char *gearName(uint8_t v) {
  switch (v) { case 0: return "P"; case 1: return "R"; case 2: return "N"; case 3: return "D"; default: return "?"; }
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

// ------------------------------------------------------------------ decode
// Big-endian frame. Within byte N, mask = 1 << (startbit - 8N).
static void decodeVcuState(const uint8_t *d, VcuFields &f) {
  f.runMode   =  d[1]       & 0x03;
  f.driveMode = (d[1] >> 2) & 0x0F;
  f.opState   = (d[2] >> 2) & 0x3F;
  f.mc1Enable = (d[3] >> 6) & 0x01;
  f.startSafe = (d[3] >> 7) & 0x01;
}

static bool fieldsEqual(const VcuFields &a, const VcuFields &b) {
  return a.runMode == b.runMode && a.driveMode == b.driveMode &&
         a.opState == b.opState && a.mc1Enable == b.mc1Enable &&
         a.startSafe == b.startSafe;
}

static uint32_t frameBits(bool ext, uint8_t dlc) {
  // SOF + ID + control + data + CRC + ACK + EOF + IFS, before stuffing.
  return (ext ? 67u : 47u) + 8u * dlc;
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

static void censusRecord(const twai_message_t &m, uint32_t now) {
  int i = 0;
  for (; i < g_idCount; i++) {
    if (g_ids[i].id == m.identifier && g_ids[i].ext == (bool)m.extd) break;
  }
  if (i == g_idCount) {
    if (g_idCount >= MAX_IDS) { g_idOverflow = true; return; }
    g_idCount++;
    g_ids[i].id       = m.identifier;
    g_ids[i].ext      = m.extd;
    g_ids[i].count    = 0;
    g_ids[i].lastMs   = now;
    g_ids[i].minGapMs = 0xFFFFFFFF;
  } else {
    uint32_t gap = now - g_ids[i].lastMs;
    if (gap < g_ids[i].minGapMs) g_ids[i].minGapMs = gap;
    g_ids[i].lastMs = now;
  }
  g_ids[i].dlc = m.data_length_code;
  g_ids[i].count++;
  memcpy(g_ids[i].data, m.data, 8);
}

// Runs above the Arduino loop so serial printing can never drop frames.
static void canTask(void *) {
  twai_message_t m;
  for (;;) {
    if (twai_receive_v2(g_can, &m, pdMS_TO_TICKS(20)) != ESP_OK) continue;
    uint32_t now = millis();
    portENTER_CRITICAL(&g_lock);
    g_frames++;
    censusRecord(m, now);
    if (m.extd && !m.rtr) {
      if (m.identifier == VCU_ID_STATE && m.data_length_code >= 4) {
        g_vcu.seen   = true;
        g_vcu.frames++;
        g_vcu.lastMs = now;
        g_vcu.dlc    = m.data_length_code;
        memcpy(g_vcu.data, m.data, 8);
        decodeVcuState(m.data, g_vcu.f);
        g_census.frames++;
        g_census.dm[g_vcu.f.driveMode]++;
        g_census.rm[g_vcu.f.runMode]++;
        g_census.op[g_vcu.f.opState]++;
        g_census.ss[g_vcu.f.startSafe]++;
      } else if (m.identifier == VCU_ID_DG && m.data_length_code >= 1) {
        g_dg.seen   = true;
        g_dg.lastMs = now;
        g_dg.byte0  = m.data[0];
      }
    }
    portEXIT_CRITICAL(&g_lock);
  }
}

// Listen-only cannot go bus-off (no TX errors), but keep the same watchdog
// the vehicle nodes use so a stopped controller restarts itself.
static void canWatchdog() {
  if (!g_can) return;
  twai_status_info_t st;
  if (twai_get_status_info_v2(g_can, &st) != ESP_OK) return;
  if (st.state == TWAI_STATE_BUS_OFF)      twai_initiate_recovery_v2(g_can);
  else if (st.state == TWAI_STATE_STOPPED) twai_start_v2(g_can);
}

// ------------------------------------------------------------------ printing
static void printHelp() {
  Serial.println();
  Serial.println("Commands:");
  Serial.println("  b  bus census (per-ID counts, Hz, load estimate)");
  Serial.println("  g  gear census (Drive_Mode_State / Run_Mode / OPState / Start_Safe histogram)");
  Serial.println("  d  raw dump of last 0x2F0A000 and 0x2F0A048 with bit fields");
  Serial.println("  c  clear census counters");
  Serial.println("  p  toggle 5 s periodic status line");
  Serial.println("  h  this help");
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

static void clearCensus() {
  portENTER_CRITICAL(&g_lock);
  g_idCount     = 0;
  g_idOverflow  = false;
  g_frames      = 0;
  g_censusStart = millis();
  memset(&g_census, 0, sizeof(g_census));
  portEXIT_CRITICAL(&g_lock);
  Serial.println("[census] cleared");
}

static void printBusCensus() {
  int      n;
  bool     overflow;
  uint32_t frames, startMs;
  portENTER_CRITICAL(&g_lock);
  n        = g_idCount;
  overflow = g_idOverflow;
  frames   = g_frames;
  startMs  = g_censusStart;
  memcpy(g_idsCopy, g_ids, sizeof(IdStat) * n);
  portEXIT_CRITICAL(&g_lock);

  // insertion sort by ID for a stable, readable table
  for (int i = 1; i < n; i++) {
    IdStat key = g_idsCopy[i];
    int j = i - 1;
    while (j >= 0 && g_idsCopy[j].id > key.id) { g_idsCopy[j + 1] = g_idsCopy[j]; j--; }
    g_idsCopy[j + 1] = key;
  }

  float windowS = (millis() - startMs) / 1000.0f;
  if (windowS < 0.001f) windowS = 0.001f;
  float totalBits = 0;

  Serial.println();
  Serial.printf("Bus census: %d IDs, %lu frames over %.1f s%s\n",
                n, (unsigned long)frames, windowS, overflow ? " (TABLE FULL - some IDs dropped)" : "");
  Serial.println("  ID          T DLC     count      Hz  minGap  last data");
  for (int i = 0; i < n; i++) {
    const IdStat &s = g_idsCopy[i];
    float hz = s.count / windowS;
    totalBits += (float)s.count * frameBits(s.ext, s.dlc);
    Serial.printf("  0x%08lX %c  %u  %8lu  %6.1f  %5lu   ",
                  (unsigned long)s.id, s.ext ? 'X' : 'S', s.dlc,
                  (unsigned long)s.count, hz,
                  (unsigned long)(s.minGapMs == 0xFFFFFFFF ? 0 : s.minGapMs));
    for (int b = 0; b < s.dlc && b < 8; b++) Serial.printf("%02X ", s.data[b]);
    if (s.id == VCU_ID_STATE) Serial.print(" <- M100 VCU states");
    if (s.id == VCU_ID_DG)    Serial.print(" <- DG1..DG8 inputs");
    Serial.println();
  }
  float load = totalBits * STUFF_FACTOR / windowS / (float)CAN_BITRATE * 100.0f;
  Serial.printf("  Estimated load: %.1f%%  (flat %.1fx stuffing; <30%% comfortable, >60%% keypad latency at risk)\n",
                load, STUFF_FACTOR);
  twai_status_info_t st;
  if (g_can && twai_get_status_info_v2(g_can, &st) == ESP_OK) {
    Serial.printf("  TWAI: state %d  rx_missed %lu  rx_overrun %lu  bus_err %lu  rx_err_cnt %lu\n",
                  (int)st.state, (unsigned long)st.rx_missed_count, (unsigned long)st.rx_overrun_count,
                  (unsigned long)st.bus_error_count, (unsigned long)st.rx_error_counter);
  }
  Serial.println();
}

static void printGearCensus() {
  GearCensus c;
  portENTER_CRITICAL(&g_lock);
  c = g_census;
  portEXIT_CRITICAL(&g_lock);

  Serial.println();
  Serial.printf("Gear census: %lu x 0x2F0A000 frames\n", (unsigned long)c.frames);
  Serial.println("  Drive_Mode_State  (4-bit field, d[1]>>2 & 0x0F)");
  for (int i = 0; i < 16; i++) {
    if (c.dm[i]) Serial.printf("    %2d (%s)  %8lu\n", i, gearName(i), (unsigned long)c.dm[i]);
  }
  Serial.println("  Run_Mode_State");
  for (int i = 0; i < 4; i++) {
    if (c.rm[i]) Serial.printf("    %2d (%s)  %8lu\n", i, runName(i), (unsigned long)c.rm[i]);
  }
  Serial.println("  OPState");
  for (int i = 0; i < 64; i++) {
    if (c.op[i]) Serial.printf("    %2d (%s)  %8lu\n", i, opName(i), (unsigned long)c.op[i]);
  }
  Serial.printf("  Start_Safe        0: %lu   1: %lu\n", (unsigned long)c.ss[0], (unsigned long)c.ss[1]);

  bool sawP = c.dm[0] > 0, sawN = c.dm[2] > 0;
  if (sawP && sawN) {
    Serial.println("  => Both 0x0 (Park) and 0x2 (Neutral) seen: the VCU reports P and N distinctly.");
  } else if (c.frames) {
    Serial.println("  => Cycle the selector through P, R, N, D and press g again to answer bench test 1.");
  }
  Serial.println();
}

static void printBits(uint8_t v) {
  for (int b = 7; b >= 0; b--) Serial.print((v >> b) & 1 ? '1' : '0');
}

static void printRawDump() {
  VcuTruth v;
  DgState  dg;
  portENTER_CRITICAL(&g_lock);
  v  = g_vcu;
  dg = g_dg;
  portEXIT_CRITICAL(&g_lock);

  Serial.println();
  if (!v.seen) {
    Serial.println("0x2F0A000: never received");
  } else {
    Serial.printf("0x2F0A000  age %lu ms  dlc %u  data:", (unsigned long)(millis() - v.lastMs), v.dlc);
    for (int b = 0; b < 8; b++) Serial.printf(" %02X", v.data[b]);
    Serial.println();
    for (int b = 0; b < 4; b++) {
      Serial.printf("  d[%d] = ", b); printBits(v.data[b]); Serial.printf("  (0x%02X)\n", v.data[b]);
    }
    Serial.printf("  Run_Mode_State   = %u (%s)      d[1] & 0x03\n", v.f.runMode, runName(v.f.runMode));
    Serial.printf("  Drive_Mode_State = %u (%s)      (d[1] >> 2) & 0x0F\n", v.f.driveMode, gearName(v.f.driveMode));
    Serial.printf("  OPState          = %u (%s)      (d[2] >> 2) & 0x3F\n", v.f.opState, opName(v.f.opState));
    Serial.printf("  MC1Enable        = %u            (d[3] >> 6) & 1   (not a gear field)\n", v.f.mc1Enable);
    Serial.printf("  Start_Safe       = %u            (d[3] >> 7) & 1\n", v.f.startSafe);
  }
  if (!dg.seen) {
    Serial.println("0x2F0A048: never received");
  } else {
    Serial.printf("0x2F0A048  age %lu ms  byte0 = ", (unsigned long)(millis() - dg.lastMs));
    printBits(dg.byte0);
    Serial.print("  DG:");
    for (int i = 0; i < 8; i++) Serial.printf(" %d=%d", i + 1, (dg.byte0 >> (7 - i)) & 1);
    Serial.println("   (DG1 = bit 7 ... DG8 = bit 0)");
  }
  Serial.println();
}

static void printStatusLine(uint32_t now) {
  uint32_t frames, vcuFrames, vcuLast;
  bool     seen;
  portENTER_CRITICAL(&g_lock);
  frames    = g_frames;
  vcuFrames = g_vcu.frames;
  vcuLast   = g_vcu.lastMs;
  seen      = g_vcu.seen;
  portEXIT_CRITICAL(&g_lock);
  Serial.printf("[%8.1f s] frames %lu  M100 %lu  VCU %s\n",
                now / 1000.0f, (unsigned long)frames, (unsigned long)vcuFrames,
                !seen ? "never heard" : (now - vcuLast > STALE_MS ? "STALE" : "fresh"));
}

// Prints a line whenever a decoded field changes. This is the live view for
// bench test 1: watch Drive_Mode_State step through 0,1,2,3.
static void printChanges(uint32_t now) {
  VcuTruth v;
  DgState  dg;
  portENTER_CRITICAL(&g_lock);
  v  = g_vcu;
  dg = g_dg;
  portEXIT_CRITICAL(&g_lock);

  if (v.seen && (!g_printedOnce || !fieldsEqual(v.f, g_lastPrinted))) {
    Serial.printf("[%8.1f s] Run=%u(%s) Gear=%u(%s) OP=%u(%s) MC1En=%u Start_Safe=%u   raw",
                  now / 1000.0f,
                  v.f.runMode, runName(v.f.runMode),
                  v.f.driveMode, gearName(v.f.driveMode),
                  v.f.opState, opName(v.f.opState),
                  v.f.mc1Enable, v.f.startSafe);
    for (int b = 0; b < 8; b++) Serial.printf(" %02X", v.data[b]);
    Serial.println();
    g_lastPrinted = v.f;
    g_printedOnce = true;
  }
  if (dg.seen && (!g_dgPrintedOnce || dg.byte0 != g_dgLastPrinted)) {
    Serial.printf("[%8.1f s] DG inputs:", now / 1000.0f);
    for (int i = 0; i < 8; i++) Serial.printf(" DG%d=%d", i + 1, (dg.byte0 >> (7 - i)) & 1);
    Serial.println();
    g_dgLastPrinted  = dg.byte0;
    g_dgPrintedOnce  = true;
  }
}

static void updateRgb(uint32_t now) {
  bool     seen;
  uint32_t last;
  portENTER_CRITICAL(&g_lock);
  seen = g_vcu.seen;
  last = g_vcu.lastMs;
  portEXIT_CRITICAL(&g_lock);
  int8_t s = !seen ? 0 : ((now - last > STALE_MS) ? 2 : 1);
  if (s == g_rgbState) return;
  g_rgbState = s;
  if (s == 0)      rgbWrite(0, 0, 12);   // blue: never heard the VCU
  else if (s == 1) rgbWrite(0, 12, 0);   // green: M100 fresh
  else             rgbWrite(12, 0, 0);   // red: M100 stale
}

static void handleSerial() {
  while (Serial.available()) {
    char c = (char)Serial.read();
    switch (c) {
      case 'b': printBusCensus();  break;
      case 'g': printGearCensus(); break;
      case 'd': printRawDump();    break;
      case 'c': clearCensus();     break;
      case 'p': g_periodic = !g_periodic;
                Serial.printf("[status] periodic line %s\n", g_periodic ? "on" : "off"); break;
      case 'h': case '?': printHelp(); break;
      default: break;
    }
  }
}

// ------------------------------------------------------------------ arduino
void setup() {
  parkTxRecessive();
  rgbWrite(0, 0, 0);

  Serial.begin(115200);
  uint32_t t0 = millis();
  while (!Serial && millis() - t0 < SERIAL_WAIT_MS) delay(10);

  printBanner();
  memset(g_ids, 0, sizeof(g_ids));
  memset(&g_vcu, 0, sizeof(g_vcu));
  memset(&g_census, 0, sizeof(g_census));
  memset(&g_dg, 0, sizeof(g_dg));
  g_censusStart = millis();

  if (!canStart()) {
    Serial.println("[CAN] driver install/start FAILED - check pins and core version");
    rgbWrite(12, 0, 12);
    for (;;) delay(1000);
  }
  Serial.println("[CAN] listening");
  xTaskCreatePinnedToCore(canTask, "can", 4096, nullptr, 3, nullptr, 0);
  printHelp();
}

void loop() {
  uint32_t now = millis();
  handleSerial();
  printChanges(now);
  updateRgb(now);
  if (g_periodic && now - g_lastStatusMs >= STATUS_PERIOD_MS) {
    g_lastStatusMs = now;
    printStatusLine(now);
    canWatchdog();
  }
  delay(5);
}
