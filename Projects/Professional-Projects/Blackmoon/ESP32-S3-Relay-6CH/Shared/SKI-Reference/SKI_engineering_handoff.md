# SKI EV — Engineering Handoff

**Vehicle:** 1995 Range Rover, EV conversion
**Org:** Electric Supercar
**Doc status:** current as of the v2.7.2 info-node firmware

This document covers what is *not* obvious from reading the code. The code tells
you what it does; this tells you why, and where the traps are.

---

## 1. System overview

An **AEM VCU275** is the vehicle control unit. It owns PRND, torque, and — via
the AEM VCU — the HV contactors. Three ESP32 nodes hang off it in an always-on
ESP-NOW mesh:

| Node | Hardware | Role |
|---|---|---|
| **Info node** (`can_sniffer`) | ESP32-C6 + touchscreen | ESP-NOW master, WiFi AP, dashboard, TWAI CAN sniffer |
| **AEM node** (`aem_node`) | ESP32-S3 Zero + SN65HVD230 | Decodes VCU275 CAN3; owns drive-mode + gear state |
| **EAS node** (`rrc_eas_controller`) | ESP32-S3 | Range Rover air suspension (EAS) |

The info node serves its web UI at `192.168.4.1` (AP SSID `skidemo`). Every node
runs ElegantOTA at `/update`.

### Message flow

```
                    ┌─────────────────┐
                    │   AEM VCU275    │   Sole authority: PRND, torque
                    │                 │   (AEM VCU owns HV contactors)
                    └────────┬────────┘
                     CAN3    │  ▲  K6 pulses (requests)
                     decode  ▼  │
                    ┌─────────────────┐
                    │    AEM node     │  Owns drive-mode + gear state
                    └───┬─────────┬───┘
              0xAE      │         │      0xAE
        (AemStatusMsg)  │         │  (AemStatusMsg)
                        ▼         ▼
        ┌───────────────────┐   ┌───────────────────┐
        │  Info node (mstr) │   │     EAS node      │
        │  dashboard, R/O   │◄─►│  air suspension   │
        └───────────────────┘   └───────────────────┘
              0x02 cmd  ──►
              0x01 status / 0x03 ack  ◄──
              EAS ──► AEM: 0xD1 drive-mode notify
```

**The rule that matters:** every arrow pointing at the VCU275 is a *request*. The
VCU can refuse it. **Nothing in the ESP32 mesh commands anything that moves the
car.** The info node's PRND display is read-only, deliberately, and must stay
that way.

---

## 2. The struct contract — READ THIS FIRST

`AemStatusMsg` is `#pragma pack(push,1)` and gets `memcpy`'d **raw off the wire**
by every consumer. There is no schema, no version negotiation, no runtime check.

**`aem_node` is the author of the wire format. Everyone else mirrors it.**

Current layout (v1.9.5 / info node v2.7.2) — **87 bytes**:

| Offset | Field | Notes |
|---|---|---|
| 0 | `msgType` | `0xAE` |
| 1 | `protoVer` | |
| … | … | |
| **36** | **`driveState`** | **THE AUTHORITATIVE GEAR** — see §3 |
| 38 | `speedKphX100` | |
| … | … | |
| 81 | `driveMode` | performance LEVEL 0..N-1, `0xFF` unknown |
| 82 | `driveModeConfirmed` | 1 = synced to a CAN readback, 0 = dead-reckoned |
| 83 | `k6Latch` | last raw K6 LED-latch byte |
| **84** | `gearRaw` | raw M108 selector contact bits — **NOT a gear enum** |
| **85** | `gearXchk` | gear derived independently from M100 (0..4) |
| **86** | `gearAgree` | 1 = M108 and M100 agree, **0 = MISMATCH** |

Both sides carry `static_assert(sizeof(AemStatusMsg) == 87)`. That assert is the
*only* tripwire, and it only fires if someone remembers to update both files.

### The byte-84 collision — a worked example

This actually happened, and it is the canonical failure of this codebase.

The info node needed a PRND readout. A `gear` (0–3 enum) and `gearValid` (bool)
field were added **at the tail** of `AemStatusMsg`, at bytes 84 and 85. Textbook
correct — append at the tail, never insert in the middle.

But `aem_node` v1.9.5 had **already** appended `gearRaw`, `gearXchk`, `gearAgree`
at bytes 84, 85, 86. Both sides appended to the same tail.

**Nothing errored.** `memcpy` doesn't care. The info node read raw selector
contact bits (`gearRaw`) as a PRND enum. The values didn't map to 0–3, so the
PRND strip rendered blank.

And here is why it took hours to find: **`driveState` lives at byte 36**, far
ahead of the collision. So the serial log printed `Drive: DRIVE` perfectly, in
real time, tracking the shifter — while the display showed nothing. Correct data,
correct print, broken render, all from the same packet.

**Lessons, in order of importance:**

1. **Grep the other node before adding a field.** The gear signal already existed.
   The entire bug was inventing a field instead of looking for one.
2. Appending at the tail is necessary but **not sufficient** — you must confirm
   nobody else has appended there too.
3. A struct mismatch presents as *correct logs and a broken UI*. If those two
   disagree, suspect the struct before you suspect the UI.

---

## 3. Gear / PRND

**`driveState` (byte 36) is the single source of truth.** It comes from the VCU,
via `aem_node`, and it is already debounced and cross-checked upstream.

```
driveState:  0 = INIT    1 = PARK   2 = NEUTRAL
             3 = DRIVE   4 = REVERSE   5 = FAULT
```

`aem_node` derives it from **M108** (`0x2F0A008`) byte1 discrete selector
contacts:

| Bit | Mask | Gear |
|---|---|---|
| 5 | `0x20` | PARK |
| 4 | `0x10` | NEUTRAL — **NOT WIRED on this car** |
| 3 | `0x08` | DRIVE |
| 2 | `0x04` | REVERSE |

It **debounces** the transition (`GEAR_DEBOUNCE_MS`) so make-before-break contact
overlap during a shift can't flash a wrong gear. It also derives the gear
*independently* from **M100** and sets `gearAgree = 0` if the two disagree.

**Things that will bite you:**

- **Do not read `gearRaw` as a gear.** It's raw contact bits, undebounced.
- **Do not derive gear from the Blink keypad broadcast (`0x18EFFF21`).** That is
  "a button was pressed," not "the VCU confirmed a gear." It goes stale the moment
  analog inputs drive the shifts. Getting this wrong builds a gear display that
  lies — which is precisely the failure the display exists to catch.
- **NEUTRAL is not wired.** It's inferred from "no contact closed," so the N
  indication may also appear transiently mid-shift or on a dropped contact. If N
  behaves oddly, look at the contact wiring, not the firmware.
- **`gearAgree == 0` is an electrical fault**, not a display glitch. The UI shows
  it as `DRIVE ?`. A selector contact going intermittent surfaces here first.

The info node collapses staleness into the value at JSON-emit time: if the AEM
link goes quiet (>1500 ms), it publishes *no gear* rather than the last known one.
A readout that confidently says `D` on a dead bus is worse than one that says
`--`.

---

## 4. Drive mode (performance level) — OPEN-LOOP, KNOWN WEAK

Separate from PRND. This is the performance/drive-map level, selected via the
**Blink Marine PKP keypad** K6 button.

- 4-position ring. Boot level is forced to **1**, deterministically.
- K6 **only increments** — it cannot go backwards. To reach a target level, the
  AEM node computes `n = (target - current + 4) mod 4` and pulses K6 `n` times,
  360 ms apart.
- Then it **assumes** the new level. There is no confirmed readback.

`driveModeConfirmed` (byte 82) is the honesty flag. When it's `0`, the level is
dead-reckoned and the dashboard appends `~`. If a K6 pulse is dropped on the bus,
the assumed level drifts from reality and **nothing corrects it** until a manual
resync.

**This is the highest-value open thread in the mesh.** Two readback candidates
have been watched and neither is confirmed:

- **M100 byte 7** — captured raw as `g_m100b7`; watch it on the dashboard while
  tapping K6. If it tracks the level, set `g_dmReadback = DM_RB_M100B7` to enable
  auto-sync.
- **K6 LED-latch byte 4** (`0x18EF2100`) — captured as `k6Latch`.

Closing this converts drive mode from open-loop to closed-loop. Worth doing.

---

## 5. Build environment and traps

- **arduino-esp32 3.3.10.** TWAI **v2** API — not the legacy driver.
- **ArduinoJson v7** — `JsonDocument`, no fixed sizing.
- **GFX Library for Arduino 1.6.x.**
- **ElegantOTA 3.1.7** — every node has OTA at `/update`. Standard, not optional.
- Info node FQBN: `esp32:esp32:esp32c6`.
- ESP-NOW peers use `WIFI_IF_AP` for `ifidx`.

### The Arduino auto-prototype trap — this WILL bite you

The Arduino IDE injects **all** auto-generated function prototypes immediately
before the **first function definition in the sketch**.

If you define a function near the top of the file — above where your types are
declared — Arduino hoists every other prototype up there too, and the build dies
with a bizarre error about an unrelated struct:

```
error: 'KnownID' does not name a type
```

…pointing at a line that has nothing to do with your change.

**Rule:** anything that must live near the top of an `.ino` is a `#define`, never
a function. Function *bodies* go below the type declarations.

(Same family as the known `SET_LOOP_TASK_STACK_SIZE()` trap — it must not be in
the include block.)

### Demo mode

The info node's web UI has a **demo mode** that replaces all data with synthetic
values. It's triggered by `?demo=1` / `#demo` in the URL — **or by tapping the
status badge in the top-right corner.** That's a one-tap target on a touchscreen
with no confirmation, and it's easy to hit by accident. In demo mode the badge
reads `DEMO` in amber. Air-ride data is left real.

If the dashboard is showing implausible values, check the badge before you debug
anything.

---

## 6. Conventions

- **Complete files, not diffs.** Every version ships as a whole file.
- **OTA on every node.** Non-negotiable.
- Packed fixed-point structs for ESP-NOW (`X10`, `X100` scaling).
- Simulation / test fixtures live in the **display layer only** — never broadcast,
  never written to CAN, never persisted, always visually distinct from real data,
  and always interlocked against the vehicle actually moving.

---

## 7. Open threads, ranked

1. **`HVIL OPEN` + inverter stuck at `PRECHG`.** The inverter attempts precharge
   and drops back to `OFF` with the HVIL fault latched. Nothing drives until this
   is resolved. **Start here.**
2. **Drive-mode readback (§4).** Converts open-loop dead reckoning to closed-loop.
   Candidates identified, neither confirmed.
3. **Fellten CCS ECU CP/PP detection failure** (solid white Stop LED). Suspected
   hardware fault in the unit; vendor support unresponsive. Foccci CCS (open
   source Clara firmware) evaluated as a replacement; integration architecture
   already designed — dedicated charge-control ESP32-C6 node on the BMS CAN, with
   SW1/SW2 wired to AEM VCU275 HS inputs as *request* signals only (AEM retains
   sole authority over HV contactors).
4. **Thunderstruck `0x351` CCL stuck at 0 A** — unconfigured temperature-derate
   curve and unconfigured DHAB S137 current sensor.

---

## 8. If you're picking this up cold

Read, in order:

1. §2 (the struct contract) — this is the trap that costs the most hours.
2. §3 (gear) — because the gear display looks finished and is easy to "improve"
   in exactly the wrong direction.
3. §1 (ownership) — internalize that the mesh has no authority over the car.

Then grep `aem_node` before you add anything to `AemStatusMsg`.
