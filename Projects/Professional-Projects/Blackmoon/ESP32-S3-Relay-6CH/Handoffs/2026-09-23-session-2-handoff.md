# Session handoff, 2026-09-23, second session

For the next session. This supersedes `2026-09-23-session-handoff.md` for repo state and for what is owed; that file remains the record of the morning's bench work (transceiver idle test, switch capture, bench test 6, sniffer flash) and is not repeated here. Read both. Newest wins.

## Where things stand

- **Firmware on the board: still `blackmoon_sniffer v0.2`** on COM7. The board was not touched this session. No flashing, no serial. Read the banner before assuming anything.
- **Bench:** unchanged from the morning. Four LEDs on IO9/10/11/12, buttons on IO4/5/6/7, SN65HVD230 on IO15/IO16 with its 120 Ω still fitted. Relay screw terminals empty.
- **Repo:** housekeeping committed as `3c43be0` on `main` (details below), **not pushed**. Everything written after that commit (PRD, decision, handoff, four pointer edits) is **uncommitted** at the time of writing. `git status` will list it. Push and commit are the owner's call:

```
git add -A
git commit -m "Black Moon: relay exerciser PRD and decision, session 2 handoff"
git push origin main
```

- **Remote:** `origin` now points at `https://github.com/Kynsaeh/Electrical-Engineering-Portfolio.git`. The redirect note in the morning handoff is resolved.
- **Branches:** `backup-2026-09-23-session` deleted (it was fully merged into `main` at `553a868`). Only `main` remains.

## Done this session, in order

### 1. Housekeeping from the morning handoff, item 5

Committed as `3c43be0` "Black Moon: delete superseded stage 1 v0.5/v0.6 and stage 2 v0.4 sketch folders".

| Removed | Files |
| --- | --- |
| `Stages/01-Panel-Bench/Output/blackmoon_shifter_stage1_v0_5/` | `blackmoon_shifter_stage1_v0_5.ino` |
| `Stages/01-Panel-Bench/Output/blackmoon_shifter_stage1_v0_6/` | `blackmoon_shifter_stage1_v0_6.ino`, `web_page.h` |
| `Stages/02-CAN-Truth/Output/blackmoon_shifter_stage2_v0_4/` | `blackmoon_shifter_stage2_v0_4.ino` |

Before deleting, checked that both stage `CONTEXT.md` files, `README.md` and `Setup/verify-all.ps1` reference only `stage1_v0_7` and `stage2_v0_5`. They do. `git rm -r` was allowed by the classifier this time (it was blocked in the morning). Git history keeps the old folders per the README rule "one current sketch per stage".

Also in that step: `git remote set-url origin` to the Kynsaeh address, and `git branch -d backup-2026-09-23-session`. The working tree was clean and level with `origin/main` before any of this.

### 2. Relay discussion and the decision

The owner reported being told they may program the relays and asked whether that is wise. The agent's assessment, in short:

- Against writing stage 3 now: bench test 2 (does the VCU hold gear when the node dies) decides whether relays drive gears at all or the board becomes park-brake only with keypad emulation on CAN. Nothing upstream is signed off (stage 0 has never seen a frame, transceiver pass-through unproven, stage 1 v0.7 LED rule unchecked by eye). Relays put 12 V on VCU inputs, so the rule exists for a physical reason. Rule 6 in `CLAUDE.md` is explicit.
- For it: the relay code itself is small, the bench is blocked on hardware the owner does not have (CAN adapter, car), and the pin/polarity/supply questions can be answered without the VCU.
- The owner clarified the intent: **bench only, nothing on the relay terminals, press a gear switch, hear the click, see the relay's onboard red LED and the faceplate LED come on.** That is a relay exerciser, not stage 3, and the agent judged it sensible with guardrails.

Recorded as `Shared/Decisions/2026-09-23-relay-exerciser-bench-only.md`: a narrowing of rule 6 for one sketch under `Tools/Relay-Exerciser/`, with four conditions (terminals empty, CH5/CH6 never configured, never listed as current firmware in a stage, stage 1 v0.7 flashed back afterwards). It says in plain words that it does not lift the bench test 2 gate and is not a stage 3 draft.

### 3. PRD written: `Tools/Relay-Exerciser/PRD.md`

The spec for the exerciser. Owner asked for it, and asked that nothing be missed. Its contents, so the next session does not need to re-derive them:

- **Problem:** four unknowns stage 3 would otherwise meet on the car: relay GPIOs and active-high polarity (CH1–4 = GPIO 1/2/41/42 through 4.7 kΩ into PC817 optos per the schematic; Build A code assumes low-side), button model feel against a real click, break-before-make audibility, USB 5 V supply holding up through the isolated B0505S coil converter.
- **Goals G1–G5** and **non-goals NG1–NG6**: no CAN (TWAI not initialised), no VCU real or simulated, no grace/confirm/stale/refusal logic, no WiFi/OTA, CH5 and CH6 never driven or configured (strapping pins; CH5 is the park brake NC in the car), not a stage, not a stage 3 starting point.
- **Hardware preconditions H1–H5:** all 18 relay terminals empty; USB-C only; stage 1 faceplate breadboard unchanged; antenna not needed; read the banner first.
- **Functional requirements F1–F21.** Identity: `FW_NAME blackmoon_relay_exerciser`, `FW_VERSION 0.1`, `FW_STAGE "BENCH TOOL, NOT A STAGE. RELAY TERMINALS MUST BE EMPTY. NO CAN, NO VCU, NO WIFI"`, banner prints the pin table and "HIGH = closed". Folder `Tools/Relay-Exerciser/Output/blackmoon_relay_exerciser_v0_1/`, added to `verify-all.ps1` and the `firmware-build.md` table. Boot: relay pins driven LOW before `pinMode`, no gear asserted at boot (differs from Build A `GEARSEL_BOOT = PARK` on purpose), all LEDs dark, RGB steady **blue** (no stage uses blue). Buttons: stage 1 v0.7 constants and arm-on-press model unchanged (40 ms debounce, 5 ms tick, 150 ms held alone, second button cancels, early release nothing, R same as others). Relays: P/R/N/D = CH1–4 = GPIO 1/2/41/42, `GEAROUT_ACTIVE_HIGH 1`, `GEAROUT_HAS_NEUTRAL 1`, at most one closed, non-blocking break-before-make with `BBM_MS 25` (Build A value), no timeout (held until another gear or serial `x`), one 60 ms chirp on close. Faceplate LED solid while and only while that gear's relay pin is HIGH, fast-blink while armed, dark otherwise; PRD F16 states this "solid = coil energized" meaning is tool-only and not the rule 2 meaning. LEDs via LEDC 2 kHz 8 bit using the stage 1 `LED_ON_DUTY[4]` table, render on the FreeRTOS task. Serial at 115200: `?` help, `s` status, `x` release all, `1`–`4` close CH1–4 through BBM, `c` cycle test P R N D release at one second each, `b` chirp; stage 1 log prefixes plus `[relay]` and `[bbm]`; every relay level change logged as `[relay] P CH1 GPIO1 HIGH (closed)`.
- **Non-functional N1–N4:** compiles with `--warnings more` on arduino-esp32 3.3.10, FQBN `esp32:esp32:esp32s3:CDCOnBoot=cdc`; house code rules (types and globals first, helpers below structs, `ledcAttachChannel`, `rgbLedWrite` with the RGB-order swap); no `delay()` in the logic path; small partition footprint.
- **Acceptance tests A1–A14:** banner; boot state with meter COM/NO open; press-hold P gives blink, click at ~150 ms, CH1 LED, faceplate solid, chirp, log line, meter closed on NO and open on NC; R after P gives two clicks with a gap and never two closed; N and D same, with the bench test 6 dim-LED observation noted; two-button cancel; early release; same gear no-op; serial `x`; serial `1`–`4` and `c`; polarity proof by meter or `s`; CH5/6 never move; no reset across twenty changes on USB; capture saved to `Tools/Relay-Exerciser/Output/serial-capture-<date>-relays.txt` and referenced from bench test 7.
- **Feeds stage 3:** measured pin map, polarity, BBM sound and timing, supply behaviour, button feel. Goes into `pin-map.md` relay rows marked "verified on bench <date>" and bench test 7. **Does not feed** bench test 2, the calibration lead's pin assignments, park brake feed, or any sign-off.
- **Risks and mitigations** table, **three open questions for the owner** (solid vs slow-blink for "relay held", keep serial hold commands or not, CH5 later or not; defaults: solid, keep, no), and a **definition of done** that ends with stage 1 v0.7 flashed back.

### 4. Pointers added so the next reader finds it

| File | Change |
| --- | --- |
| `CLAUDE.md` | Rule 6 gained one sentence naming the exception and the decision file, and saying it does not lift the gate. |
| `README.md` | New "find what you need" row for the exerciser; `Tools/` added to the folder tree. |
| `CONTEXT.md` (root) | New line under "Blocked stage": bench tool, not a stage, PRD written, sketch not written, does not lift the gate. |
| `Shared/Hardware/bench-tests.md` | New row **test 7**, relay exerciser, result **?**, pointing at PRD A1–A14 and the capture location. |

### 5. Memory note

The agent's project memory (outside the repo) was appended with the housekeeping outcome and the list of owed bench items. Nothing else in memory changed.

## Not done, in order

1. **Owner reviews the PRD.** Answer the three open questions in section 11 or accept the defaults. Any change to the PRD is a new dated line in its Status field.
2. **Write the exerciser sketch** to the PRD: `Tools/Relay-Exerciser/Output/blackmoon_relay_exerciser_v0_1/blackmoon_relay_exerciser_v0_1.ino`. Start from stage 1 v0.7's button, LEDC, render-task and serial scaffolding; delete the sim, the state machine, WiFi and `web_page.h`; add the relay map, BBM and the serial commands. Add it to `Setup/verify-all.ps1` and the `Setup/firmware-build.md` table (flagged bench tool). Compile with `verify-all.ps1`.
3. **Flash and run A1–A14** with the terminals empty. Owner presses only when told the port is open, one capture per turn, fixed window. Record in bench test 7, save the capture, mark the pin map relay rows verified, then **flash stage 1 v0.7 back**.
4. **Everything owed from the morning handoff, unchanged:** prove the transceiver passes frames with the PEAK CAN or CANdapter and pull the breakout's 120 Ω; stage 0 on the car (bench tests 1 and 4, CAN3 connector pin numbers into `pin-map.md`); bench test 6 readings and swap result; stage 1 v0.7 by eye (confirmed LED dark while another blinks), WiFi page from a phone with the antenna fitted, the owed 35 s capture, panel checklist, sign-off.
5. **Commit and push** the uncommitted files listed at the top, when the owner is happy with the PRD.
6. Suggested: `code-review` on stage 1 v0.7 versus stage 2 v0.5 before sign-off (intended deltas: web fixture lines, sim), as the morning handoff said.

## Things that bite

Everything in the morning handoff's list still applies (one sketch on the board at a time; parallel sessions and case-only renames; backslashes through the Bash tool; serial capture timing; sniffer `?` versus `b`; sim latency resets to 400 ms). Added today:

- **`git rm -r` was allowed this session** where it was blocked in the morning. The classifier is not consistent; if a delete is blocked, the human `git rm -r` route still works.
- **The exerciser will look like stage 3 to a hurried reader.** It is under `Tools/`, its banner says BENCH TOOL, and the decision file spells out the difference. Do not move it into `Stages/03-Relays-Live/`.
- **"Solid" in the exerciser means coil energized, not VCU confirmed.** Never copy its render rule into stage 2 or 3.
- Long Markdown still goes through the Write tool. Short single-line edits go through PowerShell `[IO.File]::ReadAllText` / `.Replace` / `WriteAllText` with single-quoted strings, which handled every pointer edit today without escaping trouble.

## Files touched this session

Committed (`3c43be0`): the three deleted sketch folders above.

Uncommitted:

- `Tools/Relay-Exerciser/PRD.md` (new)
- `Shared/Decisions/2026-09-23-relay-exerciser-bench-only.md` (new)
- `Handoffs/2026-09-23-session-2-handoff.md` (this file, new)
- `CLAUDE.md`, `README.md`, `CONTEXT.md`, `Shared/Hardware/bench-tests.md` (one pointer each)
