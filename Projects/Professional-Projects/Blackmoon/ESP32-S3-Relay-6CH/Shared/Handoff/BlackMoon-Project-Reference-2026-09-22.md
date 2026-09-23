# Black Moon — Project Reference

Electric Supercar · as of 2026-09-22 · unknowns marked **?**

Two linked electronics projects on the Black Moon EV conversion (Wingho Concordia II, movie car): a **PRND gear shifter panel** and a **custom digital instrument cluster (dash)**. Both sit on the AEM VCU275's CAN3. An earlier AEM VCU275 build ("Build A") is the reference pattern — port its lessons, not its architecture.

In this document **MCU means microcontroller** (the ESP32), not a motor controller or the Thunderstruck MCU.

---

## 1. People and contacts

- **Calibration lead** — owns the AEM VCU275 configuration (AEMCal): input assignments, keypad mapping, speed thresholds.
- **AEM EV engineering** — emstech@aemelectronics.com, gen.tech@aemelectronics.com. Send the dual-Mini-BMS-Master question (§12).

## 2. Vehicle and AEM stack

- **Direct drive** — no gearbox, no manual transmission, fully AEM-controlled. `Run_Mode_State` = 2. Keypad PRND and discrete PRND are both available only in direct drive.
  - Indirect drive (for reference) = motor into a retained gearbox; VCU emulates an engine (`Start_Command_State`, `Idle_Mode`, start switch) and owns no PRND.
- **AEM VCU275** — owns PRND, torque, contactors.
- **BMS** — two AEM Mini BMS Masters (30-8407) on parallel packs, 6 satellites each (§12).
- **CAN channels** (VCU275 manual p.11), all 500 kbps, internally terminated:
  - CAN2 — inverter, EMP pump(s), PDU-8(s), AEM CD Dash Port 1
  - CAN3 — CAN keypad, AEM EV BMS, OBC/DCDC (CCU), VCU Data Transmit, AEM CD Dash Port 2, IVT-S
- **Keypad channel is fixed to CAN3** (manual p.87, not configurable).
- **Vehicle speed** = Drive Tire Diameter × Drive Gear Ratio, set in AEMCal. Feeds the dash speedo **and** the shift gates `SpdLoThr` / `SpdZeroThr`. Wrong ratio = wrong speedo and silently wrong shift gates. Values **?**

## 3. Non-negotiable rules

1. **The shifter requests; the VCU decides.** Nothing the ESP32 does is authoritative. Every relay closure is a request the VCU may refuse.
2. **Never display a gear as solid unless the VCU confirmed it.** A lying gear indicator is worse than none.
3. **Stale truth = unknown, not last-known.** No `0x2F0A000` for 3 s → show unknown.
4. **Speed gates fail safe** — do nothing when speed is unknown.
5. **Test/sim fixtures never reach vehicle firmware.** Display-layer only, never broadcast, never on CAN, never persisted, visually distinct — and deleted (not disabled) before relays are wired. Build A's demo mode was one accidental tap from a real drive.
6. **Reverse is harder to request** than the other gears (hold-to-engage).
7. **Listen-only CAN during bring-up**; no active injection with the VCU present.
8. **Staged builds, one new unknown per stage.** Verify before claiming; confirm firmware by boot banner/serial, not filename.

---

## 4. Shifter — architecture

```
Buttons + LEDs (faceplate, 3.3 V) ── ESP32-S3 relay board ──relay contacts, +12 V──► VCU275 discrete gear inputs
                                            ▲                                                  │
                                            └───────────── CAN3 truth (0x2F0A000) ─────────────┤
                                                                                               └──► Pi dash (listen-only)
```

- **Request path:** button → ESP32 → relay → +12 V onto VCU `PrkSw` / `RevSw` / `NtrlSw` / `DrvSw`.
  - VCU gear inputs are **high-side** (12 V = on) and must be **held**, not pulsed — confirmed. Hence relays: momentary buttons can't hold, and a GPIO can't supply 12 V.
  - A relay contact is dry, so polarity is just a wiring choice (COM to +12 V).
- **Truth path:** VCU → CAN3 → ESP32 reads `Drive_Mode_State` + `Start_Safe` → lights LEDs.
- **Dash:** Pi reads CAN3 through its own HAT, independently.
- **No gateway / man-in-the-middle, no link between Pi and ESP32, no ESP-NOW on this car.** Both decode the same frame from the same manual table. Deliberate duplication: one crashing can't blank the other. Keeps two independent listeners on a single shared bus.
- **Division of labor:** faceplate LEDs say *what* gear; dash text says *why* a request didn't take; buzzer gives the eyes-forward cue.

### Decisions made and alternatives rejected

| Option | Verdict | Why |
|---|---|---|
| ESP-NOW wireless | Rejected | Truth still needs a CAN-connected node, so it adds a hop and a node; lossy 2.4 GHz in a metal car; silent failure |
| Gateway ESP32 between CAN3 and Pi | Rejected | Pi already has a working, debugged CAN HAT; BMS filtering is a kernel SocketCAN filter; gateway recreates Build A's `AemStatusMsg` struct-contract problem; collapses the two indicators into one failure chain |
| Buttons wired straight to VCU inputs, ESP32 tapping | Rejected | Inputs must be held; momentary buttons can't |
| Low-side GPIO / ULN2803 to VCU inputs | Rejected | Inputs are high-side (Build A found this; `aem_node` line 35). Page 65 mentions configurable logic polarity, but relays make it moot |
| **Relays on held discrete inputs** | **Chosen** | Dry contacts, polarity-agnostic, board has optos + safe boot state. **Gated on bench test 2** |
| Keypad emulation (Blink PKP-2400) | Fallback | Proven on Build A; VCU latches momentary presses, so a dead node likely leaves gear held. Use if test 2 fails |
| WS2812 LEDs | Rejected | Serial chain = one fault blanks all, no readback |
| ULN2803 + 12 V LEDs | Rejected | Unnecessary with one LED per window at 3.3 V |
| **Discrete 3 V red LEDs straight off GPIO** | **Chosen** | Independent failure, simplest wiring |
| Pi-side telltales (blinkers, lights) on the dash screen | Rejected | Fights the three-window look; handled as a separate lamp cluster wired to 12 V lamp lines (§11) |

---

## 5. Shifter — hardware

| Part | Status | Notes |
|---|---|---|
| Waveshare ESP32-S3-Relay-6CH | In hand | See board facts below |
| SN65HVD230 CAN transceiver | In hand | 3.3 V part. **Remove the 120 Ω termination** (usually R2/R3 or a solder jumper) |
| 4 × momentary SPST buttons | In hand | |
| Faceplate | In hand | Diffused plastic, one LED behind each window |
| Wire, fuses | In hand | 22 AWG is more than enough |
| Prewired 5 mm 3 V red LEDs + black clip holders | Ordering | Ltvystore 60-pc 6-color kit, $13.99. Use red (yellow OK). Leads ~20 cm |
| 150 Ω resistors × 5 | **?** | Only if measured LED current is too high (§10 test 5) |
| TVS diode on 12 V feed | **?** | Board buck max 36 V; load dump exceeds it |
| 12-way connector console ↔ board | **?** | Deutsch DT or Molex MX150; buy a proper crimp tool |

**Waveshare ESP32-S3-Relay-6CH facts** (pins verified against Build A's running `eas_controller_v4_5_ota.ino` lines 47–59, 712):

- Relays CH1–6 on GPIO 1, 2, 41, 42, 45, 46 — **active-HIGH** through PC817 optocouplers.
- **Safe boot:** GPIOs are high-impedance at reset, so no opto current flows and **every relay stays open during boot**.
- Each channel: COM + NO + NC screw terminals, 10 A @ 250 VAC / 10 A @ 30 VDC.
- Power: 7–36 VDC terminal (XL1509 buck) or 5 V USB-C. DIN-rail case ~145 × 90 × 30 mm.
- Onboard: WS2812B RGB on GPIO 38, buzzer on GPIO 21, BOOT button on GPIO 0, isolated RS485 on GPIO 17 (TX) / 18 (RX).
- Raspberry Pi Pico HAT-style 2×20 header exposes spare GPIO. A Pico CAN HAT would be MCP2515 over SPI (5 pins) — worse than TWAI + SN65HVD230 (2 pins).
- No PSRAM needed. GPIO 35–37 on the header implies non-octal-PSRAM module — read the can to confirm **?**
- Build: *ESP32S3 Dev Module*, **USB CDC On Boot: Enabled**, arduino-esp32 3.3.10.

---

## 6. Shifter — pin map and wiring

Three separate circuits. **Buttons and LEDs never exceed 3.3 V. Only relay contacts carry 12 V, with no electrical path back to the ESP32.** 12 V on a GPIO destroys it (abs max ~3.6 V).

### ESP32 pin allocation

| GPIO | Function | Notes |
|---|---|---|
| 4, 5, 6, 7 | Buttons P, R, N, D | `INPUT_PULLUP`, active-low; 4–6 proven on this board |
| 9, 10, 11, 12 | LEDs P, R, N, D | LEDC channels |
| 13 | Fault LED | LEDC channel |
| 15, 16 | CAN TX, RX | to SN65HVD230 D, R |
| 1, 2, 41, 42 | Relay CH1–4 (P, R, N, D) | board-fixed |
| 45 | Relay CH5 (park brake) | board-fixed; strapping pin, output only |
| 46 | Relay CH6 (spare) | board-fixed; strapping pin |
| 21 | Buzzer | board-fixed |
| 38 | Onboard RGB (node health) | board-fixed |

- **Do not use:** GPIO 0, 3, 45, 46 as inputs (strapping), 17/18 (RS485), 19/20 (USB), 26–32 (flash), 43/44 (UART0 log). 39/40 are JTAG but JTAG is already lost to 41/42.
- **Free spares:** 8, 14, 39, 40, 47, 48, and likely 35–37.

### Faceplate harness — 11 conductors

| Wire | Board end | Faceplate end |
|---|---|---|
| 1 | GPIO 4 | P button leg 1 |
| 2 | GPIO 5 | R button leg 1 |
| 3 | GPIO 6 | N button leg 1 |
| 4 | GPIO 7 | D button leg 1 |
| 5 | GND pin | all 4 button leg 2, commoned at faceplate |
| 6 | GPIO 9 | P LED anode |
| 7 | GPIO 10 | R LED anode |
| 8 | GPIO 11 | N LED anode |
| 9 | GPIO 12 | D LED anode |
| 10 | GPIO 13 | Fault LED anode |
| 11 | a different GND pin | all 5 LED cathodes, commoned at faceplate |

- **Two separate ground buses, joined only at the board.** Sharing a return lets LED PWM current bounce the button reference → phantom presses. The header has 8 GND pins.
- Series resistor (if needed) at the **board end**, not the faceplate.
- Small series resistor + clamp on the **button** lines at the board (inputs on a car harness).
- Total LED return current ~45 mA with all five lit.

### Relay screw terminals — 12 V side

| Channel | COM | Contact | Goes to |
|---|---|---|---|
| CH1 | switched +12 V | NO | VCU `PrkSw` |
| CH2 | switched +12 V | NO | VCU `RevSw` |
| CH3 | switched +12 V | NO | VCU `NtrlSw` |
| CH4 | switched +12 V | NO | VCU `DrvSw` |
| CH5 | park brake feed **?** | **NC** | park brake — de-energized = locked |
| CH6 | — | — | spare |

- Gear relays on **NO** → dead node asserts no gear. Park brake on **NC** → dead node leaves it locked.
- Relay commons from a **fused, ignition-switched** 12 V — never permanent battery.
- VCU pin assignments for `PrkSw`/`RevSw`/`NtrlSw`/`DrvSw` via `*_InputSelect` in AEMCal — **? (calibration lead)**. Default "Drive Switch" pin is B-19 (3.3k PD, 12 V = on).
- Hardware NC-contact interlock across the four gears: not recommended (series contacts add failure points); software exclusion + VCU arbitration is adequate.
- **Shared reset domain risk:** a node reset at speed drops Drive *and* engages the park brake. Does the park brake controller have its own speed interlock? **?** If not, move park brake to a separate node/supply.

---

## 7. CAN3 — what the shifter reads

**`0x2F0A000`** — 29-bit extended, big-endian. Bit mapping (confirmed by Build A's working `Start_Safe` read): within byte N, mask = `1 << (startbit − 8N)`.

| Field | Start bit, len | Decode | Values |
|---|---|---|---|
| `Run_Mode_State` | 8, 2 | `d[1] & 0x03` | 0 Standby, 1 Indirect Drive, 2 Direct Drive |
| `Drive_Mode_State` | 10, 4 | `(d[1] >> 2) & 0x0F` | 0 Park, 1 Reverse, 2 Neutral, 3 Drive |
| `Run_Time` | 14, 10 | — | |
| `Stop_Command_State` | 16, 1 | `d[2] & 1` | |
| `Start_Command_State` | 17, 1 | `(d[2] >> 1) & 1` | (indirect drive) |
| `OPState` | 18, 6 | `(d[2] >> 2) & 0x3F` | see below |
| `MC2DischargeCmd` / `MC1DischargeCmd` | 24 / 25 | | |
| `MCPower` | 26 | | |
| `MC4Enable` / `MC3Enable` / `MC2Enable` | 27 / 28 / 29 | | |
| `MC1Enable` | 30, 1 | `(d[3] >> 6) & 1` | inverter 1 PWM enable — **not a gear field** |
| `Start_Safe` | 31, 1 | `(d[3] >> 7) & 1` | 1 = transition to Drive/Reverse allowed ("shift ready") |

**`OPState`:** 0 VCU Off · 1 Waiting for Ign Sw · 2 Waiting for PreCharge · 3 PreCharge · 4 HV Increase Check · 5 Main Closed · 6 PreCharge Complete · 7 Discharge · 8 PreCharge Fault · 9 Contactors Open.

**Numbering trap.** VCU native is **0=P 1=R 2=N 3=D**. Build A's mesh used `driveState` 1=P 2=N 3=D 4=R (0=INIT; 5=FAULT is doc drift, not in code) and gear requests `[0xD3, gear]` P=1 R=4 N=2 D=3. No offset maps them. Read raw frames with Build A's numbers and Park reads as Reverse.

**Build A's gear decode is wrong for us.** `decodeGearFromM100()` gates on `d[3] & 0x40` (`MC1Enable`) then reads only `d[1] & 0x08` — set for Neutral *and* Drive, clear for Park *and* Reverse. That's why Build A concluded P and N are indistinguishable (line 1080 comment). Read the full 4-bit field. (Build A also derives gear from M108 `0x2F0A008` selector contacts; not applicable here.)

**Refusal reasons.** The VCU's PRND gates are `SpdLoThr` (max speed for N/D/R transitions) and `SpdZeroThr` (max speed to reach Park). With `Start_Safe`, these explain nearly every refusal. No explicit refusal-reason code is broadcast; fault bit-field messages exist in the transmit protocol if needed.

**Other CAN3 facts**

- VCU Data Transmit = 41 broadcast messages (`0x2F0A000`–`0x2F0A224`).
- **`0x2F0A048`** byte 0 = DG1–DG8 digital input states (DG1 bit 7 … DG8 bit 0).
- Keypad (fallback path): AEM PN 30-8400 = **Blink Marine PKP-2400** (CANopen; diagnostic channel `BlinkPKP2400MsgAge`). Keypad broadcast **`0x18EFFF21`** = "button pressed," **not** confirmed gear — never derive gear from it. LED/latch frame **`0x18EF2100`**, layout `04 1B 01 <key 1–8> <latch/color byte>`; Build A captures byte 4 for all 8 keys in `g_keyLatch[8]` (line 516/1508). Byte 4 meaning (color/brightness) **?** — bench diff with a real keypad. `0x18EF2100` is a contested ID (also annotated as inverter STATUS2) — confirm ownership on this bus **?**
- Keypad cadence **10 Hz is load-bearing** — Build A saw presses ignored when `handleClient()` stalls dropped it to 0.6 Hz. Build A emulator holds a key 200 ms.
- `IgnSwSource` selects discrete switch vs. keypad. If keypad, it owns the HV start path (yellow precharging / green closed / red failed). Set to discrete on this car **?**

---

## 8. Shifter — LED and buzzer behavior

Solid means confirmed and nothing else looks solid. Only three temporal states on the gear LEDs (peripheral vision reads motion, not rate).

| Indicator | Pattern | Meaning |
|---|---|---|
| P/R/N/D | Solid | VCU confirms this gear |
| P/R/N/D | Fast blink (150 ms), one LED | Requested, not yet confirmed (≤ 1.5 s grace) |
| P/R/N/D | All four pulsing (600 ms, dim) | Truth stale/unknown — no VCU frame for 3 s |
| All | Dark | Unpowered (never used as "unknown" — indistinguishable from a dead node) |
| Fault | Off | Normal |
| Fault | Slow blink | Not shift-ready (`Start_Safe` = 0) — pre-empts refusal before a press |
| Fault | Solid | Truth stale — no VCU |
| Fault | Fast blink | Last request refused or expired |
| Buzzer | 1 chirp | Request sent |
| Buzzer | 2 chirps | Refused / not ready |
| Onboard RGB | Green / red | Node health: truth fresh / stale |

- **Boot to unknown**: pulse until the VCU is heard. Never assume a gear. (Keypad-mode advice; with held relays, asserting Park at boot via `GEARSEL_BOOT GEAR_PARK` is correct since "nothing asserted" is itself a commanded state.)
- **Reverse requires a 600 ms hold** (`REVERSE_REQUIRES_HOLD`, `REVERSE_HOLD_MS`). Debounce 40 ms (≥ 30 ms). Simultaneous presses ignored.
- **Blink timing from a FreeRTOS task or hardware timer, never `loop()`** once WiFi/OTA exist — a frozen blink looks solid.
- LEDs stay on LEDC even though dimming isn't planned: prewired LEDs have sealed resistors, so PWM is the only brightness control if they glare at night.
- One LED per window is judged sufficient. If a window hotspots, use a wider-angle diffused LED with 8–10 mm air gap.

---

## 9. Shifter — firmware plan

| Stage | Adds | Relays | CAN | File |
|---|---|---|---|---|
| Sniffer | Bus census + `0x2F0A000` decode + DG states | Untouched | Listen-only | `blackmoon_sniffer_v0_1.ino` — exists |
| 1 | Buttons, LEDs, buzzer, simulated VCU | Untouched | None | `blackmoon_shifter_stage1_v0_1.ino` — exists |
| 2 | Real CAN truth replaces the sim VCU (sim deleted) | Untouched | Listen-only | to write |
| 3 | Relays drive VCU inputs; OTA added | CH1–5 live | Listen-only | to write — **gated on bench test 2** |

- **Both existing files are NOT compile-verified** (sandbox couldn't reach dl.espressif.com). Expect fixes on first build. Watch `ledcAttach(pin, freq, res)` (arduino-esp32 3.x API) and `rgbLedWrite`.
- **Sniffer:** serial-only (no WiFi/OTA — deliberate deviation so `handleClient()` stalls can't drop frames). Commands: `b` bus census, `g` gear census (P/N answer), `d` raw frame bit dump, `c` clear, `h` help. Load estimate uses flat 1.2× stuffing (over-estimate); < 30% comfortable, > 60% keypad latency at risk.
- **Stage 1:** sim VCU commands: `r` refuse next, `s` toggle Start_Safe, `t` toggle truth alive, `l` cycle latency 100/400/1200 ms, `b` buzzer, `?` state, `h` help. Grace 1500 ms, stale 3000 ms.
- **TWAI `LISTEN_ONLY` in every stage** — requests go out via relays, so the node never needs to transmit on CAN. Configure explicitly.
- **Reuse from `aem_node_v1_9_17.ino`:** TWAI init (`driver/twai.h`, `twai_driver_install`, `twai_receive`, ~lines 1527–1544); the compiled-out GPIO gear-select path (~line 1098–1215): `applyGearOutputs()` exactly-one-asserted, `GEARSEL_BBM_MS 25` break-before-make, `GEARSEL_BOOT GEAR_PARK`, `GEARSEL_MAX_DIRCHG_KPHX100 500` (5 km/h direction-flip interlock). Set **`GEAROUT_HAS_NEUTRAL 1`** and **`GEAROUT_ACTIVE_HIGH 1`** (this board is active-high; Build A's comment assumes active-low). Update pin numbers.
- **Build A patterns worth knowing:** grace 1500 ms, staleness 3000 ms, bounded resend 1 + 5 @ 120 ms, park-brake 3 km/h speed gate, park coupling order (into Park = gear then lock; out = unlock then gear).
- **Do not reuse:** `decodeGearFromM100()`, Build A gear numbering, `AemStatusMsg`, anything ESP-NOW.
- **House build rules:** arduino-esp32 3.3.10, TWAI v2-era API as in `aem_node`, ElegantOTA 3.1.7 at `/update` on vehicle nodes, ArduinoJson v7, complete files every version (no diffs), types/globals above the first function body, `SET_LOOP_TASK_STACK_SIZE()` not in the include block. NVS (`Preferences.h`) proven on this board if persistence is ever needed.

---

## 10. Bench tests (gate the build — in order)

1. **Park vs. Neutral** — sniffer, cycle P/R/N/D, press `g`. Both 0x0 and 0x2 seen → four real gears; drop Build A's P/N collapse and park-brake-decides-P-vs-N hack. Also confirms `Start_Safe` = `d[3] & 0x80`.
2. **Does the VCU hold gear when the node dies?** Wheels up / motor disconnected. Assert Drive via relay, confirm `Drive_Mode_State` = 3, cut board power. **If gear drops → relays out** (reset at speed = loss of propulsion); port Build A's keypad emulator and demote the relay board to park brake only. **Decides the architecture.** Result **?**
3. **Held vs. edge** — done: Drive input must be held.
4. **Bus load** — sniffer `b`. Result **?**
5. **LED current** — one prewired LED on 3.3 V, meter in series. < 15 mA wire direct; > 25 mA add series resistor. Result **?**

Tools on hand: PEAK CAN, CANdapter.

---

## 11. Traps

**Wiring**
- CAN termination: remove the SN65HVD230's 120 Ω; Pi HAT DIP OFF. Extra terminators → intermittent, temperature-dependent errors.
- Transceiver VCC = 3V3, not 5 V.
- No 12 V near a GPIO. Clamp the button lines.
- Fuse + TVS upstream of the board (36 V buck vs. load dump).
- LED color vs. 3.3 V: red/amber (~1.8–2.2 V Vf) fine; green/blue/white (3.0–3.4 V) dim and inconsistent.
- Prewired LED leads ~20 cm: plan a junction near the faceplate; thin tinned leads crimp poorly.
- Keep LED and button grounds separate to the board.

**Firmware**
- A gear display that lies is the canonical failure.
- Struct mismatch presents as correct logs + broken UI (Build A byte-84 collision) — relevant only if a shared struct is ever introduced (it shouldn't be).
- Arduino auto-prototype trap → `'SomeType' does not name a type` on an unrelated line.
- `handleClient()` stalls starve timing-critical work (Build A: 1.5 s per loop, keypad down to 0.6 Hz).
- Demo/sim modes must not be one tap from a live drive.

---

## 12. Instrument cluster (dash)

- **Hardware:** Wisecoco 7″ 280 × 1424 IPS bar display + HDMI driver board; Raspberry Pi Zero 2 W; Waveshare RS485/CAN HAT (MCP2515 + SIT65HVD230DR).
- **HAT gotchas:** ships with a **12 MHz crystal** despite 8 MHz docs → overlay `oscillator=12000000`. Termination DIP **OFF**.
- **UI (done):** full-screen HTML/JS at 1424 × 280 — three windows (speed, live bargraph with green/red center-zero power/regen, mode-cycled parameter), SVG seven-segment digits with ghost segments, dimming, fault overlay, WebSocket seam for live CAN. Centering bug fixed; visually confirmed. Red-on-black rendered in software — no red acrylic filter.
- **Pi setup:** read-only root filesystem (prevents SD corruption on power loss). Listen-only CAN. SocketCAN kernel filter to drop BMS traffic. Decode `0x2F0A000` independently (same table as §7) — e.g. `drive_mode = (d[1]>>2)&0x0F`, `start_safe = d[3]&0x80`, `op_state = (d[2]>>2)&0x3F`; `Vehicle_Speed` from `0x2F0A020`.
- **Dash's job for the shifter:** show refusal context as text ("NOT READY TO SHIFT", "BRAKE REQUIRED", "NO VCU") using `Start_Safe`, `OPState`, speed, and fault words. Dash may also show gear as a second opinion, never the only one (boot time + independent failure).
- **Documents produced:** customer proposal; boss-facing recommendation memo (AEM display adaptation vs. custom build).
- **Gates:** Phase 1 bus characterization before full build commitment; parallel run keeping the AEM display alongside the custom cluster for safety validation.
- **Telltales (blinkers, low/high beam, hazard): not on the screen.** Separate small lamp cluster wired to 12 V lamp lines. VCU DG1–DG8 (12 V-capable, per-input debounce `DGX_SW_HiTimeThresh`/`LoTimeThresh`, `DGX_SW_Polarity`) stay in reserve: PRND takes 4, ignition 1, brake switches 2 → 1 spare (3 if brake is sensed by pressure). Analog inputs AN1–18 must **never** see 12 V. Pi has no ADC and 3.3 V GPIO only.

**Pi sourcing** — Zero 2 W scalped at $150+. Options: Pi 4/5 from authorized resellers (PiShop, Adafruit, Chicago Electronic Distributors, The Pi Hut, CanaKit); watch rpilocator.com; alternatives Radxa Zero 2W/3W (same form factor, must redo the device-tree/crystal overlay), Orange Pi Zero 2W, Libre Le Potato. Recommendation: Pi 4 from an authorized reseller over re-learning device trees. Chosen **?**

---

## 13. BMS wiring

- Two AEM Mini BMS Masters (30-8407), parallel packs, 6 satellites each.
- Serial pins 10/11/12 are listed in the pinout but documented nowhere else → **left unconnected**. All VCU ↔ BMS communication is CAN.
- **Open:** does the VCU275 support dual Mini BMS Masters? Docs only name the VCU300. Escalate to AEM with a precise dual-master CAN addressing question **?**
- Empirically characterize the masters' CAN IDs with PEAK CAN / CANdapter, listen-only first.

---

## 14. Reference files

| File | Use |
|---|---|
| `aem_node_v1_9_17.ino` (Build A) | TWAI init, gear-select relay path, keypad emulator (fallback), `g_keyLatch` |
| `eas_controller_v4_5_ota.ino` (Build A) | Working code on the **same Waveshare board** — relay pins, buttons on 4/5/6, OTA, NVS |
| `knob_amoled_v4_0.ino` (Build A) | Truth reconcile, resend, park coupling, speed gate — logic only |
| `parkbrake_v2_2.ino` (Build A) | Park brake relay node |
| `engineering_handoff.md`, `project_instructions.md` | Struct contract, gear rules, house rules |
| `black_moon_answers.md` | Build A thread's answers to Black Moon questions |
| `waveshare_6ch_relay_reference.md` | Board reference |
| `blackmoon_sniffer_v0_1.ino`, `blackmoon_shifter_stage1_v0_1.ino` | Black Moon firmware so far |
| VCU275 manual, AEM Mini BMS Master install manual, ESP32-S3 datasheet/TRM, Waveshare HAT docs | Source documents (ESP32 datasheet/TRM are chip-level — no board pinout) |

---

## 15. Open questions

- [ ] VCU holds gear on node power loss? **?** (test 2 — decides relays vs. keypad)
- [ ] `Drive_Mode_State` distinguishes P and N? **?** (test 1)
- [ ] VCU pin assignments for `PrkSw`/`RevSw`/`NtrlSw`/`DrvSw` **?** (calibration lead)
- [ ] `IgnSwSource` = discrete? **?** (calibration lead)
- [ ] Brake sensed by pressure or switches? **?**
- [ ] Park brake controller speed interlock? CH5 COM feed? Stay on this board or own node? **?**
- [ ] Drive tire diameter and gear ratio values **?**
- [ ] Measured LED current; bus load **?**
- [ ] Blink rates and 600 ms reverse hold feel right on the real faceplate **?**
- [ ] ESP32 module PSRAM variant **?**
- [ ] Which Pi to buy **?**
- [ ] VCU275 dual Mini BMS Master support **?** (AEM)
- [ ] If keypad fallback: K1–K4 mapping, `0x18EF2100` byte-4 encoding and ID ownership **?**
