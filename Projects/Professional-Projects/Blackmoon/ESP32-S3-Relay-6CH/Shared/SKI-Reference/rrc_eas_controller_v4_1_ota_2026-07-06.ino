// =============================================================
//  RRC EAS INTEGRATION CONTROLLER  v4
//  Hardware: Waveshare ESP32-S3 6-Channel Relay Board
//
//  Behaviour:
//    UP / DOWN buttons  — momentary relay pulse output (CH1/CH2)
//                       — status LED latches ON showing last
//                         selected direction (CH4/CH5)
//                       — pressing opposite clears previous latch
//    INHIBIT (latching) — cuts ignition sense (CH3)
//                       — clears both status LEDs
//
//  Relay map:
//    CH1 — UP command    (momentary pulse)
//    CH2 — DOWN command  (momentary pulse)
//    CH3 — INHIBIT / ignition sense cut (latched while switch active)
//    CH4 — UP status LED (latched — stays on until DOWN pressed)
//    CH5 — DOWN status LED (latched — stays on until UP pressed)
//    CH6 — SPARE
//
//  WiFi AP: "RoverAirRide" / "rover1995" → http://192.168.4.1
//
//  v4 — MASTER EAS PROTOCOL (ESP-NOW, mirror of can_sniffer):
//    • Broadcasts EasStatusMsg (0x01) every EAS_STATUS_TX_MS so the master
//      (can_sniffer) auto-discovers this node's MAC and mirrors our state.
//    • Receives EasCmdMsg (0x02) from the master (UP/DOWN/INHIBIT*), executes
//      it via the SAME paths as the local buttons, and replies with
//      EasAckMsg (0x03: OK/BLOCKED/NOOP/INVALID) unicast back to the master.
//    • Command execution + ACK are DEFERRED from the recv callback to loop()
//      (the cb only captures the frame) — keeps the WiFi task light & avoids
//      esp_now_send reentrancy inside the recv context.
//    • The legacy [0xD1,mode] drive-mode broadcast → AEM node is unchanged.
//    • Master link runs on the SAME channel (1) as the AEM drive-mode link.
// =============================================================

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <esp_now.h>
#include <esp_wifi.h>   // wifi_tx_info_t (send-cb signature, arduino-esp32 3.3.x)
#include <ElegantOTA.h> // v4.1 — browser-based /update page (customer OTA)

// =============================================================
//  !! VERIFY PINS AGAINST YOUR BOARD SCHEMATIC !!
// =============================================================
#define RELAY_CH1   1
#define RELAY_CH2   2
#define RELAY_CH3   41
#define RELAY_CH4   42
#define RELAY_CH5   45
#define RELAY_CH6   46

#define PIN_BTN_UP       4
#define PIN_BTN_DOWN     5
#define PIN_BTN_INHIBIT  6

#define RELAY_ACTIVE   HIGH
#define RELAY_INACTIVE LOW

// =============================================================
//  TUNING
// =============================================================
const unsigned long PULSE_MS    = 400;   // relay command pulse duration
const unsigned long DEBOUNCE_MS = 50;

const char* WIFI_SSID = "RoverAirRide";
const char* WIFI_PASS = "rover1995";

// =============================================================
//  ESP-NOW → AEM node (drive-mode notify)
// =============================================================
// This module owns the raise/lower latch, which IS the drive-mode state:
//   raised (DIR_UP)   = ECO
//   lowered (DIR_DOWN)= SPORT
// On every latch change we broadcast the mode to the AEM node, which toggles
// K6 on the VCU (closed-loop on its confirmation LED). EAS does the air ride;
// AEM does the drive map. Both APs must be on the SAME channel (1).
#define EAS_ESPNOW_CHANNEL 1
#define DM_MSG_TYPE        0xD1
static const uint8_t BCAST_ADDR[6] = {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF};
#pragma pack(push,1)
typedef struct { uint8_t msgType; uint8_t mode; } DriveModeCmdMsg; // mode: 0=ECO 1=SPORT
#pragma pack(pop)
static bool g_espNowReady = false;

// =============================================================
//  MASTER EAS PROTOCOL  (mirror of can_sniffer — keep in sync!)
// =============================================================
//  We are the SLAVE/node: we broadcast STATUS, receive CMD, reply ACK.
//  The master (can_sniffer) discovers us from STATUS broadcasts and then
//  unicasts CMDs to our AP MAC; we unicast ACKs back to its AP MAC.
#define EAS_PROTO_VERSION       1

#define EAS_MSG_STATUS          0x01
#define EAS_MSG_CMD             0x02
#define EAS_MSG_ACK             0x03

#define EAS_CMD_UP              0x01
#define EAS_CMD_DOWN            0x02
#define EAS_CMD_INHIBIT_ON      0x03
#define EAS_CMD_INHIBIT_OFF     0x04
#define EAS_CMD_INHIBIT_TOGGLE  0x05
// Drive-mode commands: these run setDriveMode() — ride height AND the [0xD1,mode]
// AEM drive-map notify. Distinct from UP/DOWN, which are pure height trim.
#define EAS_CMD_MODE_ECO        0x06   // raise + AEM ECO
#define EAS_CMD_MODE_SPORT      0x07   // lower + AEM SPORT

#define EAS_ACK_OK              0x00
#define EAS_ACK_BLOCKED         0x01   // refused (e.g. INHIBIT active)
#define EAS_ACK_NOOP            0x02   // already in requested state / ignored
#define EAS_ACK_INVALID         0x03   // unknown command

#define EAS_DIR_NONE            0
#define EAS_DIR_UP              1
#define EAS_DIR_DOWN            2

#define EAS_STATUS_TX_MS        250    // broadcast period (master stale = 1500ms)

#pragma pack(push,1)
typedef struct {
  uint8_t  msgType;     // EAS_MSG_STATUS
  uint8_t  protoVer;    // EAS_PROTO_VERSION
  uint8_t  inhibit;
  uint8_t  relayUp;
  uint8_t  relayDown;
  uint8_t  statusUp;    // CH4 latched (lastDir==UP)
  uint8_t  statusDown;  // CH5 latched (lastDir==DOWN)
  uint8_t  lastDir;     // EAS_DIR_*
  uint32_t uptimeS;
  uint32_t seq;
} EasStatusMsg;         // 16 bytes

typedef struct {
  uint8_t  msgType;     // EAS_MSG_CMD
  uint8_t  protoVer;
  uint8_t  cmd;         // EAS_CMD_*
  uint8_t  flags;
  uint32_t seq;
} EasCmdMsg;            // 8 bytes

typedef struct {
  uint8_t  msgType;     // EAS_MSG_ACK
  uint8_t  protoVer;
  uint8_t  result;      // EAS_ACK_*
  uint8_t  cmd;         // echo of commanded cmd
  uint32_t cmdSeq;      // echo of commanded seq
} EasAckMsg;            // 8 bytes
#pragma pack(pop)

// ── Master link state ────────────────────────────────────────────
static bool          g_masterKnown = false;
static uint8_t       g_masterMac[6] = {0,0,0,0,0,0};
static uint32_t      g_easSeq       = 0;
static unsigned long g_lastStatusTx = 0;

// Deferred-command handoff: recv cb captures, loop() executes + ACKs.
static portMUX_TYPE  g_easMux      = portMUX_INITIALIZER_UNLOCKED;
static volatile bool g_cmdPending  = false;
static EasCmdMsg     g_pendingCmd  = {};
static uint8_t       g_pendingSrc[6] = {0,0,0,0,0,0};

// Forward declarations (definitions live after the action functions).
void    onEasCmdRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len);
void    onEasSent(const wifi_tx_info_t *tx_info, esp_now_send_status_t status);
void    broadcastEasStatus();
void    processEasCmd();
uint8_t dispatchEasCmd(uint8_t cmd);
uint8_t easDirCode();

// =============================================================
//  STATE
// =============================================================
struct ButtonState { bool pressed; bool lastRaw; unsigned long lastDebounce; };
ButtonState btnUp      = {false, HIGH, 0};
ButtonState btnDown    = {false, HIGH, 0};
ButtonState btnInhibit = {false, HIGH, 0};

bool inhibitActive    = false;
bool lastInhibitLevel = false;

// Relay pulse state (momentary)
bool relayUpActive   = false;
bool relayDownActive = false;
unsigned long relayUpStart   = 0;
unsigned long relayDownStart = 0;

// Status LED latch — independent of relay pulse
// Stays on until opposite direction pressed or inhibit activates
enum Direction { DIR_NONE, DIR_UP, DIR_DOWN };
Direction lastDir = DIR_NONE;

struct LogEntry { String msg; unsigned long ts; };
LogEntry eventLog[10];
int logHead = 0;

WebServer server(80);

// =============================================================
//  HELPERS
// =============================================================
void addLog(const String& msg) {
  eventLog[logHead] = {msg, millis()};
  logHead = (logHead + 1) % 10;
  Serial.println("[" + String(millis()) + "] " + msg);
}

void setRelay(int pin, bool on) {
  digitalWrite(pin, on ? RELAY_ACTIVE : RELAY_INACTIVE);
}

// ESP-NOW init — AP mode peer (ifidx MUST be WIFI_IF_AP or sends silently fail)
void initEspNow() {
  if (esp_now_init() != ESP_OK) { addLog("ESP-NOW init FAILED"); return; }
  esp_now_register_recv_cb(onEasCmdRecv);   // master EAS CMD in (0x02)
  esp_now_register_send_cb(onEasSent);
  esp_now_peer_info_t bp = {};
  memcpy(bp.peer_addr, BCAST_ADDR, 6);
  bp.channel = EAS_ESPNOW_CHANNEL;
  bp.ifidx   = WIFI_IF_AP;
  bp.encrypt = false;
  if (!esp_now_is_peer_exist(BCAST_ADDR)) esp_now_add_peer(&bp);
  g_espNowReady = true;
  addLog("ESP-NOW ready (ch1: AEM drive-mode + master EAS link)");
}

// Broadcast drive mode to the AEM node (0=ECO/raised, 1=SPORT/lowered)
void notifyDriveMode(uint8_t mode) {
  if (!g_espNowReady) return;
  DriveModeCmdMsg m = { DM_MSG_TYPE, mode };
  esp_now_send(BCAST_ADDR, (uint8_t*)&m, sizeof(m));
  addLog(mode ? "→ AEM: SPORT" : "→ AEM: ECO");
}

// Set status LED latch — clears opposite, does not affect command relays.
// PURE height state — does NOT touch drive mode (ride height is independent).
void setStatusLatch(Direction dir) {
  lastDir = dir;
  setRelay(RELAY_CH4, dir == DIR_UP);
  setRelay(RELAY_CH5, dir == DIR_DOWN);
}

// ── Drive mode (Sport/Eco) — commands BOTH this module's height AND the AEM ──
// This is the master mode action, separate from manual UP/DOWN ride-height.
//   ECO  (0) → raise (DIR_UP)   + AEM K6 eco
//   SPORT(1) → lower (DIR_DOWN) + AEM K6 sport
// Deterministic SET (not a toggle): goes to the target height if not already
// there. Manual UP/DOWN afterward can re-trim height without changing the mode.
void setDriveMode(uint8_t mode) {
  notifyDriveMode(mode);                         // always tell AEM (drive map)
  Direction want = mode ? DIR_DOWN : DIR_UP;
  if (lastDir == want) { addLog(mode?"MODE SPORT (height already low)":"MODE ECO (height already up)"); return; }
  if (inhibitActive)  { addLog("MODE height move blocked — INHIBIT (AEM still notified)"); return; }
  if (want == DIR_DOWN) { setRelay(RELAY_CH2, true); relayDownActive = true; relayDownStart = millis(); }
  else                  { setRelay(RELAY_CH1, true); relayUpActive   = true; relayUpStart   = millis(); }
  setStatusLatch(want);
  addLog(mode ? "MODE SPORT → lower + AEM" : "MODE ECO → raise + AEM");
}

// Returns an EAS_ACK_* result so the master link can report the outcome.
// Behaviour is identical to a physical UP press (idempotent toggle latch).
uint8_t fireUpRelay() {
  if (inhibitActive) { addLog("UP blocked — INHIBIT"); return EAS_ACK_BLOCKED; }
  if (relayUpActive) return EAS_ACK_NOOP;     // mid-pulse — press ignored
  // Second press while already latched UP → release latch, no relay pulse
  if (lastDir == DIR_UP) {
    setStatusLatch(DIR_NONE);
    addLog("UP — latch released");
    return EAS_ACK_OK;
  }
  // First press (or switching from DOWN) → pulse relay + latch
  setRelay(RELAY_CH1, true);
  relayUpActive = true;
  relayUpStart  = millis();
  setStatusLatch(DIR_UP);
  addLog("UP — relay pulse + status latched");
  return EAS_ACK_OK;
}

uint8_t fireDownRelay() {
  if (inhibitActive) { addLog("DOWN blocked — INHIBIT"); return EAS_ACK_BLOCKED; }
  if (relayDownActive) return EAS_ACK_NOOP;   // mid-pulse — press ignored
  // Second press while already latched DOWN → release latch, no relay pulse
  if (lastDir == DIR_DOWN) {
    setStatusLatch(DIR_NONE);
    addLog("DOWN — latch released");
    return EAS_ACK_OK;
  }
  // First press (or switching from UP) → pulse relay + latch
  setRelay(RELAY_CH2, true);
  relayDownActive = true;
  relayDownStart  = millis();
  setStatusLatch(DIR_DOWN);
  addLog("DOWN — relay pulse + status latched");
  return EAS_ACK_OK;
}

void setInhibit(bool active) {
  inhibitActive = active;
  setRelay(RELAY_CH3, active);
  if (active) {
    // Kill any in-flight command pulses
    setRelay(RELAY_CH1, false); relayUpActive   = false;
    setRelay(RELAY_CH2, false); relayDownActive = false;
    // Clear status latch while inhibited
    setStatusLatch(DIR_NONE);
    addLog("INHIBIT ON — ign sense CUT, status cleared");
  } else {
    addLog("INHIBIT OFF — ign sense LIVE");
  }
}

void toggleInhibit() { setInhibit(!inhibitActive); }

// =============================================================
//  MASTER EAS PROTOCOL — implementation
// =============================================================
uint8_t easDirCode() {
  switch (lastDir) {
    case DIR_UP:   return EAS_DIR_UP;
    case DIR_DOWN: return EAS_DIR_DOWN;
    default:       return EAS_DIR_NONE;
  }
}

// Execute a master command via the same paths as the local controls.
// Returns the EAS_ACK_* result to report back to the master.
uint8_t dispatchEasCmd(uint8_t cmd) {
  switch (cmd) {
    case EAS_CMD_UP:            return fireUpRelay();
    case EAS_CMD_DOWN:          return fireDownRelay();
    case EAS_CMD_INHIBIT_ON:
      if (inhibitActive) return EAS_ACK_NOOP;
      setInhibit(true);  return EAS_ACK_OK;
    case EAS_CMD_INHIBIT_OFF:
      if (!inhibitActive) return EAS_ACK_NOOP;
      setInhibit(false); return EAS_ACK_OK;
    case EAS_CMD_INHIBIT_TOGGLE:
      toggleInhibit();   return EAS_ACK_OK;
    case EAS_CMD_MODE_ECO:
      setDriveMode(0);   return EAS_ACK_OK;   // raise + notify AEM (ECO)
    case EAS_CMD_MODE_SPORT:
      setDriveMode(1);   return EAS_ACK_OK;   // lower + notify AEM (SPORT)
    default:             return EAS_ACK_INVALID;
  }
}

// Broadcast current state so the master can discover us and mirror it.
void broadcastEasStatus() {
  if (!g_espNowReady) return;
  EasStatusMsg s = {};
  s.msgType    = EAS_MSG_STATUS;
  s.protoVer   = EAS_PROTO_VERSION;
  s.inhibit    = inhibitActive   ? 1 : 0;
  s.relayUp    = relayUpActive   ? 1 : 0;
  s.relayDown  = relayDownActive ? 1 : 0;
  s.statusUp   = (lastDir == DIR_UP)   ? 1 : 0;
  s.statusDown = (lastDir == DIR_DOWN) ? 1 : 0;
  s.lastDir    = easDirCode();
  s.uptimeS    = millis() / 1000;
  s.seq        = ++g_easSeq;
  esp_now_send(BCAST_ADDR, (uint8_t*)&s, sizeof(s));
}

// Recv callback (arduino-esp32 3.3.x signature). Keep this LIGHT: validate and
// capture the frame, then defer execution + ACK to processEasCmd() in loop().
void onEasCmdRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  if (!info || len < (int)sizeof(EasCmdMsg)) return;
  if (data[0] != EAS_MSG_CMD || data[1] != EAS_PROTO_VERSION) return;  // ignore STATUS/ACK/0xD1
  portENTER_CRITICAL(&g_easMux);
  memcpy(&g_pendingCmd, data, sizeof(EasCmdMsg));
  memcpy(g_pendingSrc, info->src_addr, 6);
  g_cmdPending = true;
  portEXIT_CRITICAL(&g_easMux);
}

void onEasSent(const wifi_tx_info_t *tx_info, esp_now_send_status_t status) {
  (void)tx_info; (void)status;   // optional debug hook
}

// Consume a captured CMD: learn/refresh the master MAC, execute, unicast ACK.
void processEasCmd() {
  if (!g_cmdPending) return;

  EasCmdMsg c;
  uint8_t   src[6];
  portENTER_CRITICAL(&g_easMux);
  memcpy(&c, &g_pendingCmd, sizeof(c));
  memcpy(src, g_pendingSrc, 6);
  g_cmdPending = false;
  portEXIT_CRITICAL(&g_easMux);

  // Learn / refresh the master's MAC so we can unicast the ACK back to it.
  if (!g_masterKnown || memcmp(g_masterMac, src, 6) != 0) {
    if (g_masterKnown && esp_now_is_peer_exist(g_masterMac)) esp_now_del_peer(g_masterMac);
    memcpy(g_masterMac, src, 6);
    g_masterKnown = true;
    esp_now_peer_info_t p = {};
    memcpy(p.peer_addr, src, 6);
    p.channel = EAS_ESPNOW_CHANNEL;
    p.ifidx   = WIFI_IF_AP;
    p.encrypt = false;
    if (!esp_now_is_peer_exist(src)) esp_now_add_peer(&p);
    char b[48];
    snprintf(b, sizeof(b), "Master linked %02X:%02X:%02X:%02X:%02X:%02X",
             src[0],src[1],src[2],src[3],src[4],src[5]);
    addLog(b);
  }

  uint8_t result = dispatchEasCmd(c.cmd);

  EasAckMsg a = {};
  a.msgType  = EAS_MSG_ACK;
  a.protoVer = EAS_PROTO_VERSION;
  a.result   = result;
  a.cmd      = c.cmd;
  a.cmdSeq   = c.seq;
  esp_now_send(g_masterMac, (uint8_t*)&a, sizeof(a));

  char lb[56];
  snprintf(lb, sizeof(lb), "CMD %u seq=%lu -> ack=%u",
           (unsigned)c.cmd, (unsigned long)c.seq, (unsigned)result);
  addLog(lb);
}

bool debounce(ButtonState& btn, int pin) {
  bool raw  = digitalRead(pin);
  bool edge = false;
  if (raw != btn.lastRaw) btn.lastDebounce = millis();
  if ((millis() - btn.lastDebounce) > DEBOUNCE_MS) {
    if (raw == LOW && !btn.pressed) { btn.pressed = true; edge = true; }
    if (raw == HIGH) btn.pressed = false;
  }
  btn.lastRaw = raw;
  return edge;
}

// =============================================================
//  JSON
// =============================================================
String buildJSON() {
  String j = "{";
  j += "\"inhibit\":"      + String(inhibitActive    ? "true":"false") + ",";
  j += "\"relay_up\":"     + String(relayUpActive    ? "true":"false") + ",";
  j += "\"relay_down\":"   + String(relayDownActive  ? "true":"false") + ",";
  j += "\"status_up\":"    + String(lastDir==DIR_UP  ? "true":"false") + ",";
  j += "\"status_down\":"  + String(lastDir==DIR_DOWN? "true":"false") + ",";
  j += "\"last_dir\":\"";
  if      (lastDir==DIR_UP)   j += "up";
  else if (lastDir==DIR_DOWN) j += "down";
  else                        j += "none";
  j += "\",";
  j += "\"uptime\":"  + String(millis()/1000) + ",";
  j += "\"log\":[";
  bool first = true;
  for (int i = 0; i < 10; i++) {
    int idx = ((logHead-1-i)+10)%10;
    if (eventLog[idx].msg.length()==0) continue;
    if (!first) j += ",";
    first = false;
    j += "{\"t\":" + String(eventLog[idx].ts/1000) + ",\"m\":\"" + eventLog[idx].msg + "\"}";
  }
  j += "]}";
  return j;
}

// =============================================================
//  HTML PAGE
// =============================================================
const char PAGE[] PROGMEM = R"rawhtml(<!DOCTYPE html>
<html lang="en"><head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1,maximum-scale=1">
<title>RRC Air Ride</title>
<style>
*{box-sizing:border-box;margin:0;padding:0;-webkit-tap-highlight-color:transparent}
body{font-family:monospace;background:#0d0d0d;color:#ccc;padding:14px;max-width:440px;margin:auto;user-select:none}
h1{color:#c8a000;font-size:1.05em;letter-spacing:2px;padding-bottom:10px;
   border-bottom:1px solid #2a2a2a;margin-bottom:14px;display:flex;align-items:center;gap:8px}
.conn{width:7px;height:7px;border-radius:50%;background:#2a2a2a;flex-shrink:0;transition:background .4s}
.conn.live{background:#4caf50}

/* ---- button pad ---- */
.btn-pad{display:grid;grid-template-columns:1fr 1fr 1fr;gap:10px;margin-bottom:14px}

.vbtn{
  display:flex;flex-direction:column;align-items:center;justify-content:center;
  border-radius:10px;padding:14px 8px 12px;cursor:pointer;
  min-height:96px;position:relative;
  transition:transform .1s,border-color .25s,background .25s;
  /* default: inactive */
  background:#141414;border:2px solid #222;
}
.vbtn:active{transform:scale(0.93)}

/* icon and label */
.vbtn .icon{font-size:2.2em;line-height:1;margin-bottom:7px;transition:color .25s;color:#333}
.vbtn .lbl{font-size:0.6em;letter-spacing:2px;color:#2a2a2a;transition:color .25s}

/* indicator dot top-right */
.vbtn .dot{
  width:7px;height:7px;border-radius:50%;
  position:absolute;top:8px;right:8px;
  background:#1e1e1e;transition:background .3s,box-shadow .3s
}

/* ---- LATCHED state (last selected direction) ---- */
.vbtn.latched{
  border-color:#4caf50;
  background:#0a1a0a;
}
.vbtn.latched .icon{color:#4caf50}
.vbtn.latched .lbl{color:#4caf50}
.vbtn.latched .dot{background:#4caf50;box-shadow:0 0 5px #4caf5088}

/* ---- FIRING state (relay pulse active) ---- */
.vbtn.firing{
  border-color:#ffcc00;
  background:#1a1800;
}
.vbtn.firing .icon{color:#ffcc00}
.vbtn.firing .lbl{color:#ffcc00}
.vbtn.firing .dot{background:#ffcc00;box-shadow:0 0 6px #ffcc0088}

/* ---- INHIBIT active ---- */
.vbtn.inh-on{
  border-color:#ff6b35;
  background:#1a0b06;
}
.vbtn.inh-on .icon{color:#ff6b35}
.vbtn.inh-on .lbl{color:#ff6b35}
.vbtn.inh-on .dot{background:#ff6b35;box-shadow:0 0 5px #ff6b3588}

/* ---- cards ---- */
.card{background:#0f0f0f;border:1px solid #1c1c1c;border-radius:7px;margin-bottom:8px;padding:10px 12px}
.stitle{color:#383838;font-size:0.63em;letter-spacing:2px;margin-bottom:7px}
.row{display:flex;justify-content:space-between;align-items:center;padding:5px 0}
.row+.row{border-top:1px solid #171717}
.rlbl{color:#404040;font-size:0.78em}
.badge{font-size:0.64em;padding:2px 8px;border-radius:3px;font-weight:bold;
       letter-spacing:.5px;transition:all .2s;min-width:54px;text-align:center;display:inline-block}
.b-on  {background:#081808;color:#4caf50;border:1px solid #1c3a1c}
.b-off {background:#0c0c0c;color:#2e2e2e;border:1px solid #1a1a1a}
.b-warn{background:#1a0a04;color:#ff6b35;border:1px solid #3a1808}
.b-fire{background:#1a1600;color:#ffcc00;border:1px solid #3a3200}
.b-latch{background:#091409;color:#3a9a3a;border:1px solid #183018}

/* ---- log ---- */
.log-wrap{max-height:116px;overflow:hidden}
.log-wrap div{font-size:0.68em;padding:3px 0;border-bottom:1px solid #141414;
  white-space:nowrap;overflow:hidden;text-overflow:ellipsis;color:#353535}
.log-wrap div span{color:#4a4a4a}

footer{color:#222;font-size:0.6em;margin-top:10px;text-align:center}
</style></head><body>

<h1><span class="conn" id="dot"></span>RRC AIR RIDE <span style="color:#39ff14;font-size:14px;vertical-align:middle">v4.1</span></h1>

<!-- Virtual button pad -->
<div class="btn-pad">
  <div class="vbtn" id="vb-down" onclick="press('down')" ontouchstart="">
    <div class="dot"></div>
    <div class="icon">&#x2B07;&#xFE0E;</div>
    <div class="lbl">DOWN</div>
  </div>
  <div class="vbtn" id="vb-up" onclick="press('up')" ontouchstart="">
    <div class="dot"></div>
    <div class="icon">&#x2B06;&#xFE0E;</div>
    <div class="lbl">UP</div>
  </div>
  <div class="vbtn" id="vb-inhibit" onclick="press('inhibit')" ontouchstart="">
    <div class="dot"></div>
    <div class="icon">&#x2298;&#xFE0E;</div>
    <div class="lbl">INHIBIT</div>
  </div>
</div>

<!-- System -->
<div class="card">
  <div class="stitle">SYSTEM</div>
  <div class="row"><span class="rlbl">Last direction</span><span class="badge b-off" id="s-dir">—</span></div>
  <div class="row"><span class="rlbl">Aftermarket controller</span><span class="badge b-off" id="s-ctrl">—</span></div>
  <div class="row"><span class="rlbl">Ignition sense</span><span class="badge b-off" id="s-ign">—</span></div>
</div>

<!-- Relays -->
<div class="card">
  <div class="stitle">RELAYS</div>
  <div class="row"><span class="rlbl">CH1 — UP pulse</span><span class="badge b-off" id="r-up">idle</span></div>
  <div class="row"><span class="rlbl">CH2 — DOWN pulse</span><span class="badge b-off" id="r-dn">idle</span></div>
  <div class="row"><span class="rlbl">CH3 — INHIBIT / ign cut</span><span class="badge b-off" id="r-inh">idle</span></div>
  <div class="row"><span class="rlbl">CH4 — UP status (latched)</span><span class="badge b-off" id="r-sup">off</span></div>
  <div class="row"><span class="rlbl">CH5 — DOWN status (latched)</span><span class="badge b-off" id="r-sdn">off</span></div>
</div>

<!-- Log -->
<div class="card">
  <div class="stitle">EVENT LOG</div>
  <div class="log-wrap" id="log"><div style="color:#1e1e1e">waiting...</div></div>
</div>

<footer id="foot">connecting...</footer>

<script>
function $(id){ return document.getElementById(id); }

function badge(id,cls,txt){
  var el=$(id); el.className='badge '+cls; el.textContent=txt;
}

// Fire virtual press — give tap visual feedback immediately
function press(btn){
  fetch('/press/'+btn).catch(function(){});
}

function update(d){
  $('dot').className = 'conn live';

  var inh  = d.inhibit;
  var rup  = d.relay_up;
  var rdn  = d.relay_down;
  var sup  = d.status_up;    // CH4 latched
  var sdn  = d.status_down;  // CH5 latched
  var dir  = d.last_dir;     // "up" | "down" | "none"

  // ---- Virtual buttons ----
  // Priority: firing > latched > inhibit-on > inactive
  var upCls   = 'vbtn';
  var dnCls   = 'vbtn';
  var inhCls  = 'vbtn';

  if (inh) {
    // Inhibit active — show inhibit button lit, others dim
    inhCls = 'vbtn inh-on';
  } else {
    // UP button
    if      (rup) upCls = 'vbtn firing';   // pulse in progress — gold
    else if (sup) upCls = 'vbtn latched';  // latched — green

    // DOWN button
    if      (rdn) dnCls = 'vbtn firing';
    else if (sdn) dnCls = 'vbtn latched';
  }

  $('vb-up').className      = upCls;
  $('vb-down').className    = dnCls;
  $('vb-inhibit').className = inhCls;

  // ---- System ----
  var dirTxt = dir==='up' ? '&#x2B06; UP' : dir==='down' ? '&#x2B07; DOWN' : '—';
  var dirEl  = $('s-dir');
  dirEl.className  = 'badge ' + (dir!=='none' ? (inh?'b-off':'b-latch') : 'b-off');
  dirEl.innerHTML  = inh ? '—' : dirTxt;

  badge('s-ctrl', inh?'b-warn':'b-on',  inh?'INHIBITED':'ACTIVE');
  badge('s-ign',  inh?'b-warn':'b-on',  inh?'CUT':'LIVE');

  // ---- Relays ----
  badge('r-up',  rup ? 'b-fire':'b-off',  rup ? 'PULSE':'idle');
  badge('r-dn',  rdn ? 'b-fire':'b-off',  rdn ? 'PULSE':'idle');
  badge('r-inh', inh ? 'b-warn':'b-off',  inh ? 'ACTIVE':'idle');
  badge('r-sup', sup ? 'b-latch':'b-off', sup ? 'LATCHED':'off');
  badge('r-sdn', sdn ? 'b-latch':'b-on',  sdn ? 'LATCHED':'off');
  // fix DOWN latch badge color
  if(sdn) $('r-sdn').className='badge b-latch';

  // ---- Log ----
  var html='';
  if(d.log && d.log.length){
    d.log.forEach(function(e){
      html+='<div><span>+'+e.t+'s</span>  '+e.m+'</div>';
    });
  } else { html='<div style="color:#1e1e1e">no events yet</div>'; }
  $('log').innerHTML=html;

  $('foot').textContent='uptime: '+d.uptime+'s  |  192.168.4.1';
}

function poll(){
  fetch('/json')
    .then(function(r){return r.json();})
    .then(update)
    .catch(function(){ $('dot').className='conn'; });
}

poll();
setInterval(poll,1000);
</script>
</body></html>)rawhtml";

// =============================================================
//  HANDLERS
// =============================================================
void handleRoot()         { server.send_P(200,"text/html",PAGE); }
void handleJSON()         { server.send(200,"application/json",buildJSON()); }
void handlePressUp()      { fireUpRelay();   server.send(200,"application/json",buildJSON()); }
void handlePressDown()    { fireDownRelay(); server.send(200,"application/json",buildJSON()); }
void handlePressInhibit() { toggleInhibit(); server.send(200,"application/json",buildJSON()); }
void handleModeSport()    { setDriveMode(1); server.send(200,"application/json",buildJSON()); }
void handleModeEco()      { setDriveMode(0); server.send(200,"application/json",buildJSON()); }
void handleNotFound()     { server.send(404,"text/plain","Not found"); }

// =============================================================
//  SETUP
// =============================================================
void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n=== RRC EAS CONTROLLER v4.1 ===");

  int relays[]={RELAY_CH1,RELAY_CH2,RELAY_CH3,RELAY_CH4,RELAY_CH5,RELAY_CH6};
  for(int r:relays){ pinMode(r,OUTPUT); setRelay(r,false); }

  pinMode(PIN_BTN_UP,      INPUT_PULLUP);
  pinMode(PIN_BTN_DOWN,    INPUT_PULLUP);
  pinMode(PIN_BTN_INHIBIT, INPUT_PULLUP);

  for(int i=0;i<10;i++) eventLog[i]={"",0};

  WiFi.mode(WIFI_AP);
  WiFi.softAP(WIFI_SSID,WIFI_PASS,EAS_ESPNOW_CHANNEL);  // ch1 — must match AEM node
  Serial.println("AP: "+String(WIFI_SSID)+"  IP: "+WiFi.softAPIP().toString());
  initEspNow();   // drive-mode broadcast → AEM node

  server.on("/",              handleRoot);
  server.on("/json",          handleJSON);
  server.on("/press/up",      handlePressUp);
  server.on("/press/down",    handlePressDown);
  server.on("/press/inhibit", handlePressInhibit);
  server.on("/mode/sport",    handleModeSport);   // Sport: lower + notify AEM
  server.on("/mode/eco",      handleModeEco);      // Eco: raise + notify AEM
  server.onNotFound(handleNotFound);

  // v4.1 — ElegantOTA browser update page at /update.
  // Force relays to a safe idle state before a flash starts — we don't want
  // a mid-write brownout/reset leaving CH1-3 latched (UP/DOWN pulse or the
  // INHIBIT ignition-cut relay) in an unknown state while the MCU is busy
  // writing flash.
  ElegantOTA.begin(&server);
  ElegantOTA.onStart([]() {
    int relays[]={RELAY_CH1,RELAY_CH2,RELAY_CH3,RELAY_CH4,RELAY_CH5,RELAY_CH6};
    for(int r:relays) setRelay(r,false);
    addLog("OTA /update start — relays forced idle");
  });
  ElegantOTA.onEnd([](bool ok) {
    Serial.printf("[OTA] /update end ok=%d\n", ok);
  });

  server.begin();

  addLog("Boot OK v4.1");

  delay(100);
  if(digitalRead(PIN_BTN_INHIBIT)==LOW) setInhibit(true);
}

// =============================================================
//  LOOP
// =============================================================
void loop() {
  server.handleClient();
  ElegantOTA.loop();   // v4.1 — services the reboot after a successful upload
  unsigned long now = millis();

  // ── Master EAS link: handle any queued CMD, then heartbeat STATUS ──
  processEasCmd();
  if (now - g_lastStatusTx >= EAS_STATUS_TX_MS) {
    g_lastStatusTx = now;
    broadcastEasStatus();
  }

  // Physical UP (momentary)
  if(debounce(btnUp,PIN_BTN_UP)) fireUpRelay();

  // Physical DOWN (momentary)
  if(debounce(btnDown,PIN_BTN_DOWN)) fireDownRelay();

  // Physical INHIBIT (latching)
  {
    bool raw=digitalRead(PIN_BTN_INHIBIT);
    if(raw!=btnInhibit.lastRaw) btnInhibit.lastDebounce=now;
    if((now-btnInhibit.lastDebounce)>DEBOUNCE_MS){
      bool level=(raw==LOW);
      if(level!=lastInhibitLevel){ lastInhibitLevel=level; setInhibit(level); }
    }
    btnInhibit.lastRaw=raw;
  }

  // Release UP command relay after pulse (status latch stays!)
  if(relayUpActive && (now-relayUpStart>=PULSE_MS)){
    setRelay(RELAY_CH1,false);
    relayUpActive=false;
    addLog("UP pulse complete — status remains latched");
  }

  // Release DOWN command relay after pulse (status latch stays!)
  if(relayDownActive && (now-relayDownStart>=PULSE_MS)){
    setRelay(RELAY_CH2,false);
    relayDownActive=false;
    addLog("DOWN pulse complete — status remains latched");
  }
  // Note: CH4/CH5 status LEDs are NOT on a timer — they stay
  // latched until the opposite direction is pressed or inhibit activates
}
