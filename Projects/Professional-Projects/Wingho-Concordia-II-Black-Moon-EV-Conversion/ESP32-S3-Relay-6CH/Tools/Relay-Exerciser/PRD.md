# PRD: Relay exerciser, bench only

**Date:** 2026-09-23
**Requested by:** project owner, at the bench, after being told the relays may be programmed
**Author:** firmware agent, from the owner's description
**Status:** accepted and built. Current sketch v0.7 (`Output/blackmoon_relay_exerciser_v0_7/`); dated history below.
2026-09-23: owner accepted the three open questions at their defaults (solid while held, serial `1` to `4` kept, no CH5 test). Sketch `Output/blackmoon_relay_exerciser_v0_1/` written to this PRD and compiles clean with `--warnings more` (322 kB flash, 22 kB RAM). Not yet flashed; A1 to A14 not yet run.
2026-09-23, later: flashed to COM7, banner confirmed. A1-A6, A8-A11, A13 pass on the serial evidence (bench test 7, captures in `Output/`). A7 not exercised, meter checks and the by-eye LED items not reported. Relays released (92 level changes, no reset), **stage 1 v0.7 flashed back and banner confirmed** the same day. Definition of done met except A7 and the meter and by-eye items, which stay open in bench test 7.
2026-09-23, later still: owner overruled decision condition 4 (exerciser stays on the board, terminals empty). Owner then asked for the relay to close on the press itself: **F8 is replaced for this tool.** v0.2 fires on the debounced press edge with no 150 ms hold and no arming blink; two buttons down together still fire nothing. Debounce (F7) and break-before-make (F11) unchanged. The stage sketches keep the arm-on-press hold; this change is tool-only. v0.2 compiled, flashed, banner confirmed. v0.1 folder removed per the one-current-sketch rule; it is in git history.
2026-09-23, evening: owner reported R lagging D and N. v0.3 adds per-press settle time and bounce count to the `[btn]` log, no behaviour change. 23 presses captured: every gear, every press, 40 ms settle, 0 bounces, relay HIGH in the same tick plus 25 ms BBM. R is identical to the others in the input and drive paths. A7 closed (taps of 90 to 115 ms closed their relay). v0.2 folder removed; in git history. Capture `Output/serial-capture-2026-09-23-relays-v0_3-switch-diagnostics.txt`.
2026-09-23, night: owner asked that **Park close CH1 and CH2 together**. v0.4 makes the gear map a mask per gear (P = CH1+CH2, R = CH2, N = CH3, D = CH4); break-before-make now opens every closed relay before closing the new set. **F10 and F11 are replaced for this tool: at most one GEAR is closed, not one relay.** This is a bench demo. In the car CH1 and CH2 are the VCU Park and Reverse inputs and must never be asserted together; stage 3 does not take this map. v0.4 compiled, flashed, banner confirmed; serial run P, R, P, N, release: both coils close in the same tick, both read back HIGH, 12 changes, no reset. v0.3 folder removed; in git history. Capture `Output/serial-capture-2026-09-23-relays-v0_4-park-demo.txt`. Owner confirmed Park from the button.
2026-09-23, last: owner asked for a bug review. Behaviour path (press edge, gear mask, break-before-make, release, cycle, serial, LED render, boot) found clean and consistent with every capture. One diagnostics-only bug: chatter after a clean release left the first-contact stamp set, so the next press could log a huge settle time. Fixed in v0.5 (a low edge after 40 ms or more of high starts a fresh measurement). Compiled, flashed, banner confirmed. v0.4 folder removed; in git history.
2026-09-23, after the v0.5 button run: owner corrected the Park map: **Park closes CH1 and CH3 (the Neutral relay) together**, not CH1 and CH2. v0.6 changes the P mask to CH1+CH3 and nothing else (R = CH2, N = CH3, D = CH4 unchanged). Still a bench demo; in the car CH1 and CH3 are the VCU Park and Neutral inputs, and whether they may be asserted together is a stage 3 question. Compiled (322,799 bytes), flashed, banner confirmed, status shows P CH1+CH3 with all relays open. v0.5 folder removed; in git history.
2026-09-25: owner asked for **no sound cue**. v0.7 removes the chirp on relay close (F13) and the serial `b` test command, and holds GPIO 21 LOW from boot, the level v0.6 idled at. Nothing else changed. Compiled with `--warnings more` (322,667 bytes), flashed, banner `blackmoon_relay_exerciser v0.7` confirmed; serial R then D showed the 25 ms break-before-make (gap 26 ms) and `x` released, all four read back LOW. v0.7 committed and the v0_6 folder removed per the one-current-sketch rule; it is in git history.
**Governing decision:** `Shared/Decisions/2026-09-23-relay-exerciser-bench-only.md` (the one-time exception to rule 6, relays untouched until stage 3)

## 1. Problem

Stage 3 (relays drive the VCU) is blocked on bench test 2 and on the calibration lead's VCU input pin assignments. Until those land, nothing in this project has ever energized a relay on this board. That leaves four unknowns that stage 3 would otherwise meet all at once, on a car:

1. Whether the relay control GPIOs (CH1 to CH4 = GPIO 1, 2, 41, 42) are right, and whether the drive really is active-high on this board. The Build A reference code assumes a low-side driver; the Waveshare schematic shows GPIO into a 4.7 kΩ and a PC817 opto, so HIGH should close the relay. That has not been heard or measured.
2. Whether the arm-on-press button model from stage 1 (debounce, 150 ms held alone, second button cancels, early release sends nothing) feels right when the result is a physical click rather than a serial log line.
3. Whether break-before-make works and is audible: two clicks with a gap, never two relays closed at once.
4. Whether the USB-C 5 V supply through the isolated relay-coil converter holds up when a relay closes, or whether the board browns out and reboots.

The owner's stated intent: **press a gear switch on the bench, hear the relay click, see that relay's onboard red indicator light, and see the faceplate LED for that gear come on. Nothing wired to the relay terminals.**

## 2. Goals

- G1. Prove the relay control pins and active-high polarity for CH1 to CH4 by ear, by the onboard relay LED, and by meter across COM/NO.
- G2. Prove the button-to-relay path on real hardware using the stage 1 button model unchanged.
- G3. Prove break-before-make with a 25 ms all-open gap (the Build A value, `GEARSEL_BBM_MS`).
- G4. Give the owner a bench-feel demo: switch in, click, faceplate LED on.
- G5. Do all of this without touching the architecture question. Nothing here lifts the bench test 2 gate.

## 3. Non-goals

- NG1. No CAN. TWAI is not initialised. The transceiver may stay wired; the sketch never talks to it.
- NG2. No VCU, real or simulated. There is no request/grace/confirm state machine, no stale handling, no refusal, no hazard flash. Rule 5 (fixtures never reach relay-driving firmware) is satisfied by having no fixture at all.
- NG3. No WiFi, no web page, no OTA.
- NG4. CH5 (park brake, GPIO 45) and CH6 (spare, GPIO 46) are never driven. Their pins are not configured as outputs. Both are strapping pins and CH5 is the park brake's NC contact in the car.
- NG5. Not a stage. It has no `CONTEXT.md`, no sign-off, and is never referenced from a stage's Status block as proof of anything except the four unknowns in section 1.
- NG6. Not a starting point for stage 3. Stage 3 is written fresh from its own `CONTEXT.md` when its gate opens. This sketch may be read for the measured pin and polarity facts, nothing else.

## 4. Users and context

One user: the owner at the bench, board on USB-C on COM7, serial monitor at 115200, faceplate breadboard connected (buttons IO4 to IO7, LEDs IO9 to IO12), **all 18 relay screw terminals empty**.

## 5. Hardware preconditions

| # | Precondition | Why |
| --- | --- | --- |
| H1 | Nothing connected to any relay screw terminal (COM, NO, NC, all six channels) | The whole safety case. A closed contact with nothing on it does nothing. |
| H2 | Board powered from USB-C only, no 7 to 36 V on the DC terminal | Keeps the bench to one supply. The isolated B0505S module feeds the coils from the 5 V rail; the exerciser closes at most one gear relay at a time, which is inside that module's budget. |
| H3 | Faceplate breadboard as for stage 1: buttons IO4/5/6/7 to GND, LEDs IO9/10/11/12 anodes with cathodes to GND | Same harness, no rewiring between stage 1 and this tool. |
| H4 | The stage 1 web page is not needed; the WROOM-1U antenna may stay off | No WiFi in this sketch. |
| H5 | Read the boot banner before pressing anything | The board holds one sketch at a time. It currently runs the sniffer. |

## 6. Functional requirements

### 6.1 Identity

- F1. `FW_NAME` is `blackmoon_relay_exerciser`, `FW_VERSION` starts at `0.1`, and `FW_STAGE` reads `BENCH TOOL, NOT A STAGE. RELAY TERMINALS MUST BE EMPTY. NO CAN, NO VCU, NO WIFI`. The banner prints all three at boot, then the relay pin table and the polarity in words (`HIGH = closed`).
- F2. The sketch folder is `Tools/Relay-Exerciser/Output/blackmoon_relay_exerciser_v<major>_<minor>/` (v0_1 at first, v0_7 now) with the `.ino` named to match. It is added to `Setup/verify-all.ps1` so it compiles with the stage sketches, and it appears in the `Setup/firmware-build.md` table flagged as a bench tool.
- F3. The file header repeats preconditions H1 and H2 in plain words, and names this PRD and the governing decision.

### 6.2 Boot

- F4. All four gear relay pins are driven LOW before `pinMode(OUTPUT)`, so the transition from high-impedance to output never produces a pulse. Boot asserts no gear. This differs on purpose from Build A's `GEARSEL_BOOT = PARK`; there is no VCU here to want Park.
- F5. The six onboard relay indicator LEDs are dark after boot. The four faceplate LEDs are dark after boot.
- F6. RGB on GPIO 38 shows a steady colour no stage sketch uses: **blue**. (Stage 1 is magenta, Start_Safe 0 is amber, fault is red.) Uses the board's RGB-order fix from stage 1 (`rgbWrite` swaps R and G).

### 6.3 Buttons

- F7. Buttons P/R/N/D on GPIO 4/5/6/7, `INPUT_PULLUP`, active-low, 40 ms debounce, 5 ms logic tick. Same constants as stage 1 v0.7.
- F8. Arm-on-press model, copied from stage 1 v0.7 without change: the pressed gear arms at once; its faceplate LED fast-blinks (150 ms on, 150 ms off); after 150 ms held alone the request fires; a second button down during the hold cancels and nothing fires; release before 150 ms cancels and nothing fires. R is the same as the others (2026-09-22 decision).
- F9. Pressing the gear whose relay is already closed does nothing except a log line.

### 6.4 Relays

- F10. Gear to relay map: P = CH1 = GPIO 1, R = CH2 = GPIO 2, N = CH3 = GPIO 41, D = CH4 = GPIO 42. `GEAROUT_ACTIVE_HIGH 1`. `GEAROUT_HAS_NEUTRAL 1`.
- F11. Exactly one gear relay closed at most. A request for a different gear releases the closed relay, waits `BBM_MS = 25`, then closes the new one. The wait is non-blocking (timestamp compare in the logic tick, as in Build A `aem_node` v1.9.9), so the render task and serial are never stalled.
- F12. A closed relay stays closed until another gear is requested or serial `x` releases all. There is no timeout. This matches the car, where the gear input is held.
- F13. ~~One buzzer chirp (60 ms) when a relay is commanded closed. No chirp on release.~~ **Removed in v0.7** (owner, 2026-09-25): the tool is silent, GPIO 21 held LOW.
- F14. CH5 and CH6 are excluded at compile time: no pin defines, no `pinMode`, no map entry. A code comment says why.

### 6.5 Faceplate LEDs

- F15. The faceplate LED for a gear is **solid while and only while that gear's relay control pin is HIGH**. It fast-blinks while the gear is armed (F8). All other faceplate LEDs are dark. During the 25 ms break, no faceplate LED is solid.
- F16. In this tool "solid" means "this relay coil is energized", which the sketch can know for certain from its own pin. It does **not** mean "VCU confirmed", because there is no VCU. The banner and file header say this so nobody carries the rendering into a stage sketch, where rule 2 (solid only on VCU confirmation) applies.
- F17. LEDs are driven through LEDC at 2 kHz, 8 bit, full duty (255) for solid, using the stage 1 v0.7 `LED_ON_DUTY[4]` table and channel layout, so brightness on the bench is the same as stage 1. Bench test 6 (N white and D green looking "delayed") will show up here too if it is an LED issue; that is expected and is the point of G4.
- F18. Blink timing runs on the FreeRTOS render task from stage 1 v0.7 (10 ms tick, core 1), not in `loop()`, so a serial stall cannot freeze a blink into a false solid.

### 6.6 Serial

- F19. 115200 baud, USB CDC. Commands, single characters, echoed to the log:
  - `?` help
  - `s` status: each gear relay's pin number and current level, which gear is closed, BBM state, faceplate LED states, uptime
  - `x` release all gear relays now (through the same path; logs it)
  - `1` `2` `3` `4` close CH1 to CH4 respectively through the same break-before-make path as a button, for metering contacts without holding a switch. Logged with source `serial`.
  - `c` cycle test: P, R, N, D, release, one second each, through the BBM path, then stop. For listening to the click sequence hands-free.
  - ~~`b` buzzer test chirp~~ removed in v0.7
- F20. Log format matches stage 1 (`[btn]`, `[req]`, `[relay]`, `[bbm]`, `[boot]`, `[serial]` prefixes) so the owner reads it the same way. No timestamps in the lines; stamp them host-side as before.
- F21. Every relay level change is logged with the gear, channel, GPIO number and new level, so a capture proves polarity: `[relay] P CH1 GPIO1 HIGH (closed)`.

## 7. Non-functional requirements

- N1. Compiles clean with `--warnings more` on arduino-esp32 3.3.10, FQBN `esp32:esp32:esp32s3:CDCOnBoot=cdc`, alongside the three stage sketches in `Setup/verify-all.ps1`.
- N2. Follows the house code rules: types and globals above the first function body; helper functions below all structs (auto-prototype trap); `ledcAttachChannel` and `rgbLedWrite` APIs as in stage 1 v0.7; version in filename and banner together; complete file, never a diff.
- N3. No `delay()` in the logic path. The 25 ms BBM gap and the 150 ms hold are timestamp compares.
- N4. Fits in the default partition with room to spare (no WiFi, so far smaller than stage 1).

## 8. Acceptance tests

Record results in `Shared/Hardware/bench-tests.md` under test 7, and the raw serial capture in `Tools/Relay-Exerciser/Output/` as `serial-capture-<date>-relays.txt`.

| # | Test | Pass |
| --- | --- | --- |
| A1 | Flash, open serial, read banner | Banner shows `blackmoon_relay_exerciser v0.1` and the BENCH TOOL line. Pin table printed. |
| A2 | Boot state | All six onboard relay LEDs dark, all four faceplate LEDs dark, RGB blue, no click at boot. Meter COM to NO on CH1 to CH4: open. |
| A3 | Press and hold P | P faceplate LED fast-blinks at once; at about 150 ms one click, CH1 red LED lights, P faceplate LED solid, one chirp, log shows `[relay] P CH1 GPIO1 HIGH (closed)`. Meter CH1 COM to NO: closed. CH1 COM to NC: open. |
| A4 | Press R while P closed | Two clicks with a short gap (release then close). CH1 LED off, CH2 LED on, P faceplate dark, R faceplate solid. Log shows the release, a `[bbm]` line, then the close. At no point are two gear relays closed (`s` during the sequence, or scope on two pins if available). |
| A5 | N then D | Same as A4 for CH3 and CH4. Note by eye whether the white and green faceplate LEDs look "delayed" relative to red and yellow; that is bench test 6 evidence, not a relay finding. |
| A6 | Two-button press | Press P and R together within 150 ms: no click, no relay change, log shows the cancel. |
| A7 | Early release | Tap a gear for under 150 ms: no click, no change, log shows the early release. |
| A8 | Same gear again | Press the gear already closed: nothing changes, one log line. |
| A9 | Serial `x` | Closed relay releases, its LEDs go dark, log shows it. |
| A10 | Serial `1` to `4` and `c` | Each closes its channel through BBM; `c` runs the full click sequence hands-free. |
| A11 | Polarity proof | With `1` sent, meter GPIO 1 at the header or read `s`: HIGH and relay closed. Confirms active-high. |
| A12 | CH5 and CH6 never move | Through all of the above, relay LEDs 5 and 6 stay dark and their contacts stay in their rest state. |
| A13 | Supply | No banner re-print (no reset) across twenty gear changes on USB power alone. |
| A14 | Capture | A serial capture of A3, A4, A5 saved to `Output/` and referenced from bench test 7. |

## 9. What this feeds, and what it does not

- Feeds stage 3: the measured pin map, the polarity, the BBM sound and timing, the USB supply behaviour, and the button feel. Those go into `Shared/Hardware/pin-map.md` (relay section, mark "verified on bench <date>") and bench test 7.
- Does not feed: the bench test 2 answer (VCU holds gear or not), the VCU input pin assignments, the park brake feed, or any sign-off. Root `CONTEXT.md` still says stage 3 is blocked on bench test 2 after this tool passes.

## 10. Risks and mitigations

| Risk | Mitigation |
| --- | --- |
| Someone later wires 12 V to the terminals and flashes this tool | H1 in the banner and file header; the decision file; the tool folder name; never listed in a stage `CONTEXT.md` as current firmware. |
| The tool grows a sim, a CAN path, or a grace window and becomes an unreviewed stage 3 | NG2, NG3, NG6. Any such change is a new PRD and a new decision. |
| Rule 2 confusion: solid LED without a VCU | F16 spells it out in the banner. The render code is not to be copied into stage 2 or 3. |
| Strapping pins 45/46 disturbed | F14, never configured. |
| GPIO 1/2 glitch at boot closes a relay | F4 drive LOW before `pinMode`. A2 checks it. |
| USB brown-out on coil closure | A13 checks it; if it fails, switch to the 7 to 36 V terminal with a bench supply and note it. |

## 11. Open questions for the owner

- [x] Keep the faceplate LED solid while the relay is held (F15), or blink slowly to keep "solid" reserved for stage firmware meaning? Default in this PRD: solid, because the owner asked for "click on".
- [x] Should the serial `1` to `4` hold commands exist at all, or is button-only enough? Default: keep them, for metering.
- [x] Any interest in a CH5 test later? Default: no, CH5 stays untouched until stage 3 and the park brake questions in `Setup/questionnaire.md` are answered.

All three accepted at the default, 2026-09-23.

## 12. Definition of done

Sketch written to this PRD, compiles in `verify-all.ps1`, flashed and banner-confirmed on COM7, A1 to A14 recorded in bench test 7 with a capture in `Output/`, pin map relay rows marked verified, and stage 1 v0.7 flashed back afterwards so the board does not stay on a relay-driving tool.
