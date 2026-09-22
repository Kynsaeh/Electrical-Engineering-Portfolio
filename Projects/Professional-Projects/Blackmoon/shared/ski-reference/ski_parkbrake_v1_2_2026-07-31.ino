// ============================================================================
// ski_parkbrake_v1_2.ino
// SKI Range Rover — Park Brake relay node
// Board: Waveshare ESP32-S3-Relay-6CH   (ESP32-S3-WROOM-1U)
//
// ROLE: receive a park-brake command over ESP-NOW and HOLD one relay to match.
//   The relay is wired in PARALLEL across the dash park-brake button:
//       keyed 12V ──┬── button (maintained) ──┬── controller LOCK input
//                   └── relay COM ── relay NO ─┘
//   Relay ENERGIZED  = contact closed = 12V reaches controller = LOCKED
//   Relay DE-ENERGIZED = open = 0V = UNLOCKED
//
// CONTROLLER MODEL (confirmed on the car, v1.2): the park-brake controller is a
//   LEVEL-FOLLOWER WITH POWER-OFF MEMORY. While running it tracks the line:
//   12V = locked, 0V = released. At key-off it remembers its state; at key-on it
//   briefly restores the memory, then resumes following the line. Consequences:
//     * LOCK must be HELD at 12V the whole time the car is on. There is no
//       fail-locked: if this board dies while the car is ON, the line drops and
//       the brake RELEASES. The dash button (parallel) is the manual backup.
//     * car OFF: everything unpowered, controller memory holds — parking is safe.
//     * a repeat command is harmless (same level re-asserted)
//     * v1.2: last commanded state is persisted to NVS and re-asserted at boot,
//       so a node reboot RESUMES the level instead of dropping it (which was
//       releasing the brake on every board power-up — the v1.0/v1.1 bug).
//
// WIRE CONTRACT (new opcode, independent of the gear path):
//     packet: { 0xD4, state }   state: 1 = LOCK, 0 = UNLOCK
//   0xD3 (gear) is unaffected; this node ignores it. aem_node / knob / info /
//   EAS need no change for this node to exist — it only ADDS a receiver.
//
// NO FEEDBACK by design: the sender is not told the true brake state (matches
//   the project decision that the dial won't know when it's locked). This node
//   knows only what it last commanded, exposed on serial + the web page.
//
// SAFETY NOTE: this holds a real brake with no visual feedback of its own.
//   Boot state is UNLOCK (relay open) so a reset never asserts lock on its own.
// ---------------------------------------------------------------------------
// BOARD SETTINGS (Arduino IDE):
//   Board: ESP32S3 Dev Module     USB CDC On Boot: Enabled (for serial)
//   This board is NOT the CrowPanel — no OPI PSRAM / 16MB requirement.
// ============================================================================

#include <Preferences.h>
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>
#include <WebServer.h>
#include <ElegantOTA.h>

// ── Config ──────────────────────────────────────────────────────────────────
#define PB_ESPNOW_CHANNEL   1        // MUST match the rest of the SKI mesh
#define PB_MSG_TYPE         0xD4     // park-brake opcode (0xD3 is gear — separate)

// Waveshare ESP32-S3-Relay-6CH channel -> GPIO (from the board schematic):
//   CH1=1  CH2=2  CH3=41  CH4=42  CH5=45  CH6=0(strap - avoid)
// Park brake is on CH1. Relays are ACTIVE-HIGH (GPIO HIGH = coil on = closed).
#define RELAY_PIN           1        // CH1 = GPIO1
#define RELAY_ACTIVE_HIGH   1        // 1 = HIGH energizes (Waveshare default)

#define PB_LOCK             1
#define PB_UNLOCK           0
// v1.2: boot state is RESTORED FROM NVS (last commanded state), so a reboot
// resumes holding whatever it was holding. PB_BOOT_FALLBACK applies only on
// first-ever boot / empty NVS: UNLOCK, so a fresh board never asserts the brake.
#define PB_BOOT_FALLBACK    PB_UNLOCK

// Optional: re-assert the current level periodically so a relay that somehow
// dropped (brownout glitch) is restored. Pure insurance; the relay is already
// a held contact. Set 0 to disable.
#define PB_REASSERT_MS      1000

// ── State ───────────────────────────────────────────────────────────────────
static uint8_t  g_brakeState = PB_BOOT_FALLBACK; // last COMMANDED state
Preferences     g_prefs;                          // NVS: survives reboot/power loss
static uint32_t g_rxCount    = 0;
static uint32_t g_lastRxMs   = 0;

WebServer g_web(80);

// ── Relay ───────────────────────────────────────────────────────────────────
static void applyRelay(uint8_t state) {
  bool energize = (state == PB_LOCK);
#if RELAY_ACTIVE_HIGH
  digitalWrite(RELAY_PIN, energize ? HIGH : LOW);
#else
  digitalWrite(RELAY_PIN, energize ? LOW : HIGH);
#endif
}

static void setBrake(uint8_t state, const char *src) {
  state = (state == PB_LOCK) ? PB_LOCK : PB_UNLOCK;   // sanitize anything != 1 to unlock
  bool changed = (state != g_brakeState);
  g_brakeState = state;
  applyRelay(state);
  if (changed) g_prefs.putUChar("state", state);      // persist only on change —
                                                      // NVS wear stays negligible
  Serial.printf("[PBRK] %s -> %s%s\n", src, state == PB_LOCK ? "LOCK" : "UNLOCK",
                changed ? " (saved)" : "");
}

// ── ESP-NOW receive ─────────────────────────────────────────────────────────
// arduino-esp32 3.x signature.
void onEspNowRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  if (len < 2)                return;
  if (data[0] != PB_MSG_TYPE) return;               // ignore gear (0xD3) etc.
  g_rxCount++;
  g_lastRxMs = millis();
  setBrake(data[1] ? PB_LOCK : PB_UNLOCK, "espnow");
}

static void initEspNow() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP("ski-parkbrake", "ski12345", PB_ESPNOW_CHANNEL);
  if (esp_now_init() != ESP_OK) { Serial.println("[ESPNOW] init FAILED"); return; }
  esp_now_register_recv_cb(onEspNowRecv);
  Serial.printf("[ESPNOW] ready ch=%d  AP MAC %s\n",
                PB_ESPNOW_CHANNEL, WiFi.softAPmacAddress().c_str());
}

// ── Web (status + manual override + OTA) ────────────────────────────────────
void handleStatus() {
  char buf[192];
  snprintf(buf, sizeof(buf),
    "{\"fw\":\"pb_v1.2\",\"commanded\":\"%s\",\"rxCount\":%lu,"
    "\"lastRxMsAgo\":%lu,\"note\":\"commanded state only; true brake state not sensed\"}",
    g_brakeState == PB_LOCK ? "LOCK" : "UNLOCK",
    (unsigned long)g_rxCount,
    (unsigned long)(g_lastRxMs ? millis() - g_lastRxMs : 0));
  g_web.sendHeader("Access-Control-Allow-Origin", "*");
  g_web.send(200, "application/json", buf);
}

// Manual override from the web page — for bench test / limp-home if the mesh is
// down. Same effect as an ESP-NOW command.
void handleSet() {
  if (g_web.hasArg("s")) {
    setBrake(g_web.arg("s").toInt() ? PB_LOCK : PB_UNLOCK, "web");
    g_web.send(200, "text/plain", g_brakeState == PB_LOCK ? "LOCK" : "UNLOCK");
  } else {
    g_web.send(400, "text/plain", "need ?s=0|1");
  }
}

static const char PAGE[] PROGMEM = R"rawhtml(
<!DOCTYPE html><html><head><meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>SKI Park Brake</title><style>
body{background:#0a0c0f;color:#c8cdd8;font-family:ui-monospace,monospace;padding:18px}
h1{color:#e8a020;letter-spacing:2px;font-size:20px}
.s{font-size:44px;margin:10px 0}
.lock{color:#e8503a}.unlock{color:#39ff14}
button{font-size:20px;padding:14px 26px;margin:6px;border:0;border-radius:10px;cursor:pointer}
.bl{background:#e8503a;color:#fff}.bu{background:#2a2d33;color:#c8cdd8}
.k{color:#4a5060;font-size:12px;max-width:520px;line-height:1.6;margin-top:14px}
a{color:#e8a020}
</style></head><body>
<h1>SKI PARK BRAKE</h1>
<div class="s" id="st">--</div>
<button class="bl" onclick="set(1)">LOCK</button>
<button class="bu" onclick="set(0)">UNLOCK</button>
<div class="row" style="margin-top:12px"><a href="/update">OTA update &#8599;</a></div>
<div class="k">This shows the COMMANDED state only — the true brake position is
not sensed (by design). The relay is wired in parallel with the dash button; the
button remains an independent emergency override.</div>
<script>
function set(s){fetch('/set?s='+s).then(()=>upd());}
function upd(){fetch('/status').then(r=>r.json()).then(j=>{
  const e=document.getElementById('st');
  e.textContent=j.commanded; e.className='s '+(j.commanded=='LOCK'?'lock':'unlock');});}
setInterval(upd,1000); upd();
</script></body></html>
)rawhtml";

void handleRoot() { g_web.send_P(200, "text/html", PAGE); }

// ── Setup / loop ────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);

  // v1.2: restore the last commanded state from NVS FIRST, then drive the pin
  // to it immediately — minimizing the window where the line sits at 0V during
  // a reboot (the controller follows the line, so a long 0V gap = brake release).
  g_prefs.begin("pbrk", false);
  g_brakeState = g_prefs.getUChar("state", PB_BOOT_FALLBACK);
  pinMode(RELAY_PIN, OUTPUT);
  applyRelay(g_brakeState);
  delay(300);
  Serial.printf("\n[PBRK NODE v1.2] boot state=%s (NVS-restored) pin=GPIO%d %s\n",
    g_brakeState == PB_LOCK ? "LOCK" : "UNLOCK", RELAY_PIN,
    RELAY_ACTIVE_HIGH ? "active-HIGH" : "active-LOW");

  initEspNow();

  g_web.on("/",       handleRoot);
  g_web.on("/status", handleStatus);
  g_web.on("/set",    handleSet);
  ElegantOTA.begin(&g_web);
  g_web.begin();

  Serial.println("ski_parkbrake_v1_2 up");
}

void loop() {
  g_web.handleClient();
  ElegantOTA.loop();

#if PB_REASSERT_MS
  static uint32_t tReassert = 0;
  if (millis() - tReassert >= PB_REASSERT_MS) {
    tReassert = millis();
    applyRelay(g_brakeState);   // idempotent: re-hold the current level
  }
#endif

  delay(2);
}
