# Black Moon Shifter — Engineering Handoff

2026-09-22 · @Someone

## What we're building

A PRND gear selector for Black Moon: four momentary buttons, four red gear LEDs, and one fault LED on a console faceplate, driving the AEM VCU275's discrete gear inputs through a relay board. Black Moon is direct drive — no gearbox — so the VCU owns PRND entirely.

**The one rule: the shifter requests, the VCU decides.** The VCU275 owns gear, torque, and contactors. Every relay closure is a request the VCU may refuse. The LEDs show what the VCU *confirms* over CAN3, never what the node asked for. A gear light that lies is worse than none — it exists to catch the case where a request wasn't honored.

This is a port of the Build A shifter's lessons, not its code. Build A's `aem_node_v1_9_17.ino` is the reference, but Black Moon uses a different request path (relays, not ESP-NOW or keypad emulation).

## Architecture

Three independent paths, and they never talk to each other:

```mermaid
flowchart LR
  B[Buttons + LEDs<br/>faceplate, 3.3 V] --- E[ESP32-S3<br/>relay board]
  E -->|relay contacts, +12 V| V[AEM VCU275<br/>discrete gear inputs]
  V -->|CAN3 truth| E
  V -->|CAN3| P[Pi dash<br/>listen-only]
```

- **Request path:** button → ESP32 → relay → +12 V onto a VCU discrete input. The VCU's gear inputs are **high-side** (12 V = on) and must be **held**, not pulsed. That is why relays exist: momentary buttons can't hold, and a GPIO can't supply 12 V.
- **Truth path:** VCU → CAN3 → ESP32 reads `0x2F0A000` and lights the LED for the gear the VCU confirms.
- **Dash:** the Raspberry Pi reads CAN3 through its own Waveshare HAT, independently. **No gateway, no link between Pi and ESP32, no ESP-NOW anywhere on this car.** Both decode the same frame from the same manual table. That duplication is deliberate — a bug or crash in one can't blank the other.

The Pi needs a SocketCAN kernel filter to drop BMS chatter; it does not need an ESP32 in front of it. Refusal *reasons* (brake, speed, not ready) belong on the dash as text; the faceplate only says *what*.

## Hardware

| Part | Status | Notes |
| --- | --- | --- |
| Waveshare ESP32-S3-Relay-6CH | In hand | Relays via PC817 optos, active-high. 7–36 V input, native USB only |
| SN65HVD230 CAN transceiver | In hand | 3.3 V part. **Remove the 120 Ω termination on the breakout** |
| 4 × momentary buttons | In hand | SPST, one leg to GPIO, one to ground |
| Faceplate | In hand | Diffused plastic, one LED per window |
| Wire, fuses | In hand | 22 AWG is plenty |
| 5 × 5 mm prewired 3 V red LEDs + clip holders | Ordering | Measure current on 3.3 V before wiring — see Traps |
| 5 × 150 Ω resistors | ? | At the board end. Only needed if measured LED current is too high |
| TVS diode on 12 V feed | ? | Board buck is 36 V max; load dump exceeds that |
| 12-way connector, console ↔ board | ? | Deutsch DT or Molex MX150 suggested |
| Raspberry Pi for dash | Waiting on stock | Pi 4 from an authorized reseller is fine if Zero 2 W stays scalped |

**Board facts worth knowing.** The relays are driven through optocouplers, so a GPIO has to actively source current to close one. At reset every GPIO is high-impedance, so **every relay stays open during boot** — no spurious gear assertion. Each channel exposes COM, NO, and NC on screw terminals, rated 10 A at 30 VDC. Build as *ESP32S3 Dev Module*, **USB CDC On Boot: Enabled**.

## Pin map and wiring

Three separate circuits. **Buttons and LEDs never exceed 3.3 V. Only the relay contacts carry 12 V, and a relay contact has no electrical path back to the ESP32.** 12 V on any GPIO destroys it (absolute max about 3.6 V).

**ESP32 pin allocation**

| GPIO | Function | Notes |
| --- | --- | --- |
| 4, 5, 6, 7 | Buttons P, R, N, D | `INPUT_PULLUP`, active-low. 4–6 proven on this board by Build A's EAS node |
| 9, 10, 11, 12 | LEDs P, R, N, D | LEDC channels |
| 13 | Fault LED | LEDC channel |
| 15, 16 | CAN TX, RX | to SN65HVD230 D and R pins |
| 1, 2, 41, 42 | Relay CH1–4 | board-fixed |
| 45 | Relay CH5 | board-fixed, strapping pin — output only |
| 46 | Relay CH6 | board-fixed, spare |
| 21 | Buzzer | board-fixed |
| 38 | Onboard RGB | board-fixed, node health |

Do not use GPIO 0 or 3 (strapping), 17/18 (RS485 transceiver), 19/20 (USB), 26–32 (flash), 43/44 (serial log). Spare if needed: 8, 14, 39, 40, 47, 48, and probably 35–37.

**Faceplate harness — 11 conductors**

| Wire | Board end | Faceplate end |
| --- | --- | --- |
| 1 | GPIO 4 | P button, leg 1 |
| 2 | GPIO 5 | R button, leg 1 |
| 3 | GPIO 6 | N button, leg 1 |
| 4 | GPIO 7 | D button, leg 1 |
| 5 | GND pin | all four button leg 2, commoned at faceplate |
| 6 | GPIO 9 | P LED anode |
| 7 | GPIO 10 | R LED anode |
| 8 | GPIO 11 | N LED anode |
| 9 | GPIO 12 | D LED anode |
| 10 | GPIO 13 | Fault LED anode |
| 11 | a different GND pin | all five LED cathodes, commoned at faceplate |

**Keep the two grounds separate all the way back.** Button commons on one wire, LED cathodes on another, joined only at the board. Sharing a return lets LED PWM current bounce the button reference — the kind of thing that produces one phantom press an hour.

**Relay screw terminals — 12 V side**

| Channel | COM | Contact used | Goes to |
| --- | --- | --- | --- |
| CH1 | switched +12 V | NO | VCU `PrkSw` input |
| CH2 | switched +12 V | NO | VCU `RevSw` input |
| CH3 | switched +12 V | NO | VCU `NtrlSw` input |
| CH4 | switched +12 V | NO | VCU `DrvSw` input |
| CH5 | park brake feed ? | **NC** | park brake — de-energized = locked |
| CH6 | — | — | spare |

Gear relays use **NO** so a dead node asserts no gear. The park brake uses **NC** so a dead node leaves it locked. Relay commons come off a **fused, ignition-switched** 12 V — never permanent battery, or a stuck relay holds a gear input live with the car off. Which VCU pins `PrkSw`/`RevSw`/`NtrlSw`/`DrvSw` land on is set by the calibration lead in AEMCal via `*_InputSelect` — **?**

## CAN3 — what the node reads

CAN3 runs at **500 kbps**, internally terminated at the VCU. Per the VCU275 manual it carries the keypad, BMS, OBC/DCDC, VCU data transmit, CD Dash Port 2, and IVT-S. The shifter node only needs one frame.

**`0x2F0A000`** — 29-bit extended ID, big-endian. Bit mapping, confirmed on-vehicle by Build A's working `Start_Safe` read: within byte N, mask = `1 << (startbit − 8N)`.

| Field | Start bit, length | Decode | Values |
| --- | --- | --- | --- |
| `Run_Mode_State` | 8, 2 | `d[1] & 0x03` | 0 Standby, 1 Indirect, 2 Direct |
| `Drive_Mode_State` | 10, 4 | `(d[1] >> 2) & 0x0F` | 0 Park, 1 Reverse, 2 Neutral, 3 Drive |
| `OPState` | 18, 6 | `(d[2] >> 2) & 0x3F` | 0 VCU Off … 5 Main Closed … 8 PreCharge Fault, 9 Contactors Open |
| `MC1Enable` | 30, 1 | `(d[3] >> 6) & 1` | inverter PWM enable — **not a gear field** |
| `Start_Safe` | 31, 1 | `(d[3] >> 7) & 1` | 1 = transition to Drive/Reverse allowed |

**The numbering trap.** VCU native is **0=P 1=R 2=N 3=D**. Build A's mesh used its own codes (`driveState` 1=P 2=N 3=D 4=R). They don't map by offset. Read raw frames with Build A's numbering in your head and Park reads as Reverse. Use the table above; the VCU manual is the authority.

**Build A's gear decode is not correct for us.** `decodeGearFromM100()` reads one bit (`d[1] & 0x08`) behind an `MC1Enable` gate. That bit is set for Neutral *and* Drive, clear for Park *and* Reverse — it only works because the gate filters P and N first. That's why Build A concluded the VCU can't tell Park from Neutral. Read the full 4-bit field instead.

The VCU's own PRND gates are `SpdLoThr` (max speed for N/D/R transitions) and `SpdZeroThr` (max speed to enter Park). Those, plus `Start_Safe`, explain nearly every refusal.

## LED and buzzer behavior

Solid means confirmed, and nothing else ever looks solid. Three temporal states on the gear LEDs, on purpose: a driver glancing sideways can tell blinking from solid but can't reliably tell 2 Hz from 4 Hz.

| Indicator | Pattern | Meaning |
| --- | --- | --- |
| P / R / N / D | Solid | VCU confirms this gear |
| P / R / N / D | Fast blink, one LED | Requested, not yet confirmed (up to 1.5 s grace) |
| P / R / N / D | All four pulsing together | Truth stale or unknown — no VCU frame for 3 s |
| All | Dark | Unpowered |
| Fault | Off | Normal |
| Fault | Slow blink | Not shift-ready (`Start_Safe` = 0) |
| Fault | Solid | Truth stale — no VCU |
| Fault | Fast blink | Last request refused or expired |
| Buzzer | One chirp | Request sent |
| Buzzer | Two chirps | Request refused |
| Onboard RGB | Green / red | Node health: truth fresh / stale |

**Boot to unknown.** The panel pulses at power-on until the VCU is heard from. It never assumes a gear.

**Reverse requires a 600 ms hold** (`REVERSE_REQUIRES_HOLD`, `REVERSE_HOLD_MS`). Tune by feel on the faceplate.

**Generate blink timing off a task or timer, never `loop()`.** A frozen blink looks solid, and solid means confirmed. Build A hit this: its web server stalled `loop()` 1.5 s per pass. Stage 1 renders from `loop()` because it has no WiFi — revisit when OTA is added.

LEDs stay on LEDC channels even though dimming isn't planned. With prewired LEDs the resistor is sealed inside, so PWM is the only brightness adjustment if they're too bright at night.

## Firmware plan

Build in stages, one new unknown per stage. Don't combine them.

| Stage | Adds | Relays | CAN | File |
| --- | --- | --- | --- | --- |
| Sniffer | Listen-only bus census + `0x2F0A000` decode | Never touched | Listen-only | `blackmoon_sniffer_v0_1.ino` — exists |
| 1 | Buttons, LEDs, buzzer, simulated VCU | Never touched | None | `blackmoon_shifter_stage1_v0_1.ino` — exists |
| 2 | Real CAN truth replaces the simulated VCU | Never touched | Listen-only | to write |
| 3 | Relays drive the VCU gear inputs; OTA added | CH1–5 live | Listen-only | to write, **gated on bench test 2** |

**Both existing files are NOT compile-verified.** They were written where the ESP32 core couldn't be installed. Expect to fix something on first build. Watch `ledcAttach(pin, freq, res)` — that's the arduino-esp32 3.x signature.

**The Stage 1 simulated VCU gets deleted in Stage 2, not disabled.** Build A's demo mode was one accidental tap from riding into a real drive. The fix is not shipping the fixture.

**TWAI stays `LISTEN_ONLY` in every stage.** The node never needs to transmit on CAN — requests go out through relays. Configure it explicitly so the node is electrically incapable of sending a frame.

**From Build A `aem_node_v1_9_17.ino`, reuse:** the TWAI init (lines \~1527–1544), and the compiled-out GPIO gear-select path around line 1098. That path already has `applyGearOutputs()` enforcing exactly-one-asserted, `GEARSEL_BBM_MS 25` break-before-make, a boot gear, and a 5 km/h direction-flip interlock. Set `GEAROUT_HAS_NEUTRAL 1` (Black Moon may have real Neutral; Build A didn't). The board's relays are active-**high**, so check `GEAROUT_ACTIVE_HIGH` and set it to 1 — Build A's comment assumes an active-low board.

**Do not reuse:** `decodeGearFromM100()`, Build A's gear numbering, `AemStatusMsg`, or anything ESP-NOW.

**Build rules.** arduino-esp32 3.3.10, board *ESP32S3 Dev Module*, USB CDC On Boot enabled. Types and globals above the first function body (Arduino auto-prototype trap). Complete files every version, not diffs.

## Bench tests that gate the build

Do these in order. Test 2 decides the architecture — nothing past Stage 2 should be built until it's answered.

1. **Park vs. Neutral.** Flash the sniffer, cycle the selector through P, R, N, D, press `g`. If `Drive_Mode_State` shows both 0x0 and 0x2, the VCU reports four distinct gears and Build A's P/N collapse doesn't apply. Press `d` to see the raw bits. Also confirms `Start_Safe` behaves as `d[3] & 0x80` on this car.
2. **Does the VCU hold gear when the node dies?** Wheels up or motor disconnected. Assert Drive through a relay, confirm `Drive_Mode_State` = 3, then cut power to the relay board. Watch whether the VCU stays in Drive. **If gear drops, relays are out** — a node reset at speed would lose propulsion. The fallback is porting Build A's Blink PKP-2400 keypad emulator (keypad on CAN3, `0x18EFFF21` at 10 Hz), and the relay board becomes park-brake only.
3. **Held vs. edge.** Confirmed already: the Drive input must be held. No need to re-test unless something looks off.
4. **Bus load.** Press `b` on the sniffer for a per-ID census and an estimated load. Under 30% is comfortable; over 60% puts keypad latency at risk if test 2 forces the fallback.
5. **LED current.** Put one prewired LED on 3.3 V with a meter in series. Under 15 mA → wire direct. Over 25 mA → add a series resistor.

CAN analysis tools on hand: PEAK CAN and CANdapter, if you'd rather sniff from a laptop.

## Traps and safety rules

**Wiring**

- **Termination.** CAN3 is already terminated. Remove the 120 Ω from the SN65HVD230 breakout; the Pi HAT's DIP stays OFF. Extra terminators cause intermittent, temperature-dependent errors that look like firmware bugs.
- **Transceiver VCC is 3V3, not 5 V.**
- **No 12 V near a GPIO.** Buttons and LEDs are 3.3 V circuits only. Add a small series resistor and clamp on the button lines at the board — they're inputs on a harness running through the car.
- **Power protection.** Fuse plus TVS upstream of the board. The onboard buck is rated 36 V max; automotive load dump goes past that.
- **LED colors.** Red and amber only at 3.3 V. Green, blue, and white need 3.0–3.4 V forward and will be dim and inconsistent.
- **Prewired LED leads are short** (usually about 20 cm). Plan a junction near the faceplate rather than crimping thin tinned leads.

**Firmware**

- **The node never has authority.** Every output is a request. Never light a gear solid unless the VCU confirmed it.
- **Stale truth is unknown, not last-known.** No `0x2F0A000` for 3 s → all four pulse. Never hold the last gear on a dead bus.
- **Test fixtures never reach the vehicle build.** No simulation, demo, or injection mode in any firmware that drives relays.
- **Reverse is harder to request** than the others. Keep the hold.
- **Speed gates fail safe.** Any park-brake action gated on speed must do nothing when speed is unknown.
- **Arduino auto-prototype trap.** A function body above your type declarations produces `'SomeType' does not name a type` on an unrelated line. Types and globals first.

## Open questions

- [ ] Does the VCU hold gear when the relay board loses power? **?** — bench test 2, decides relays vs. keypad emulation
- [ ] Does `Drive_Mode_State` report Park and Neutral distinctly? **?** — bench test 1
- [ ] Which VCU pins are assigned to `PrkSw` / `RevSw` / `NtrlSw` / `DrvSw`? **?** — calibration lead, AEMCal
- [ ] Does the park brake controller have its own speed interlock? **?** — if not, consider keeping it off the gear relays' reset domain
- [ ] Park brake relay wiring: what does CH5's COM feed, exactly? **?**
- [ ] Is brake sensed by pressure (analog) or switches (digital) on this car? **?** — affects how many VCU digital inputs stay free
- [ ] Is the ESP32 module octal-PSRAM (N8R8 etc.)? **?** — only matters if GPIO 35–37 are ever needed; read the can
- [ ] Actual prewired LED current on 3.3 V **?** — bench test 5
- [ ] Blink rates and reverse hold time feel right behind the real faceplate? **?** — tune on the bench
- [ ] If test 2 forces keypad emulation: keypad K1–K4 function mapping in the VCU config **?** — calibration lead
