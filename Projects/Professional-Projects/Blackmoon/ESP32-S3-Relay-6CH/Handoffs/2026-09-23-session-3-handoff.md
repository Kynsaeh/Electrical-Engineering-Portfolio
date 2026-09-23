# Session handoff, 2026-09-23, third session

For the next session. This supersedes `2026-09-23-session-2-handoff.md` for repo state and for what is owed. The morning handoff (`2026-09-23-session-handoff.md`) remains the record of the transceiver and switch work. Read all three, newest wins.

## Where things stand

- **Firmware on the board: `blackmoon_relay_exerciser v0.2`** on COM7 (v0.2 = relay closes on the press edge, no 150 ms hold, owner request; v0.1 folder deleted, in git history). Stage 1 v0.7 was flashed back and banner-confirmed after the tests (decision condition 4), then the **owner asked for the exerciser back on the board** and it was re-flashed, banner confirmed, all relays open. **Every relay screw terminal must stay empty while it is there.** Decision condition 4 is overruled by the owner (recorded in the decision file). Flash a stage sketch back before any stage work.
- **Bench:** unchanged. Four LEDs on IO9/10/11/12, buttons on IO4/5/6/7, SN65HVD230 on IO15/IO16 with its 120 Ω still fitted. Relay screw terminals were empty throughout and still are.
- **Repo:** sessions 2 and 3 committed as `0971de7` and pushed to `origin/main` on 2026-09-23. The condition 4 override and this wording went in a follow-up commit. Working tree clean at the end of the session.

## Done this session, in order

1. **PRD defaults accepted** by the owner (solid while held, serial `1` to `4` kept, no CH5 test). Checkboxes ticked and a dated Status line added in `Tools/Relay-Exerciser/PRD.md`.
2. **Sketch written:** `Tools/Relay-Exerciser/Output/blackmoon_relay_exerciser_v0_1/blackmoon_relay_exerciser_v0_1.ino`, to the PRD. Stage 1 v0.7 button, LEDC, render-task and serial scaffolding; sim, state machine, WiFi and `web_page.h` deleted; relay map, non-blocking break-before-make, cycle test and serial commands added. `s` prints both the written level and a `digitalRead` read-back of each relay pin. Compiles clean with `--warnings more`, 322 kB flash, 22 kB RAM.
3. **`Setup/verify-all.ps1`** now roots at the project folder and compiles four sketches (three stages plus the tool). All four pass. **`Setup/firmware-build.md`** gained a "Bench tools (not stages)" table and a serial command line for the tool.
4. **Flashed and run.** Banner confirmed (A1). Boot state all LOW with zero changes (A2, serial side). Serial-driven run: `1`, `2`, `3`, `4`, `x`, `c` all behave; read-back matches written on every channel, so **active-high is proven** (A9, A10, A11). Button-driven run: P, R, N, D from the switches, two-button cancel, same-gear no-op (A3, A4, A5, A6, A8). **Every gear change logged open, 25 to 34 ms all open, close; never two closed.** 92 level changes on USB power, uptime climbing, no banner reprint (A13). Owner heard the clicks.
5. **Captures saved** in `Tools/Relay-Exerciser/Output/`: `serial-capture-2026-09-23-relays.txt` (button-driven, A14) and `serial-capture-2026-09-23-relays-serial-driven.txt`. Each has a header saying what it covers and a reading.
6. **Records updated:** bench test 7 in `Shared/Hardware/bench-tests.md` (PASS on the serial evidence, open items listed), `Shared/Hardware/pin-map.md` relay rows marked verified on bench 2026-09-23 and the boot-open fact marked seen, status lines in the PRD, the decision file, `README.md`, root `CONTEXT.md` and `firmware-build.md`.
7. **Relays released, stage 1 v0.7 flashed back**, banner confirmed. Then the owner overruled decision condition 4 and the exerciser was flashed back on; the decision file records the override.

## Open items from bench test 7

These do not block anything; they are the parts of A1 to A14 that need the owner's meter or eyes and were not reported:

- **A7** early release: every tap in the capture was held past 150 ms, so the "released before the hold" line never appeared. Same button code passed this on stage 1 v0.7 on 2026-09-22.
- **A3 and A11 meter check:** COM to NO near zero with the relay closed, COM to NC open. The owner was told how; no reading was reported.
- **A2, A5, A12 by eye:** six relay LEDs and four faceplate LEDs dark at boot with RGB blue and no click; whether white and green looked "delayed" (bench test 6 evidence); CH5 and CH6 LEDs never lit. Owner reported only "1 worked just fine" to the clicks question.

If the owner wants these closed, flash the exerciser again (terminals empty), run one 20 s window for two fast R taps and ask the three eye questions, then flash stage 1 v0.7 back. Ten minutes.

## Not done, in order

1. **Everything owed from the morning handoff, unchanged:** prove the transceiver passes frames with the PEAK CAN or CANdapter and pull the breakout's 120 Ω; stage 0 on the car (bench tests 1 and 4, CAN3 connector pin numbers into `pin-map.md`); bench test 6 readings and swap result; stage 1 v0.7 by eye (confirmed LED dark while another blinks), WiFi page from a phone with the antenna fitted, the owed 35 s capture, panel checklist, sign-off.
2. Suggested: `code-review` on stage 1 v0.7 versus stage 2 v0.5 before sign-off.

## What this session proved for stage 3, and what it did not

Proved: CH1 to CH4 are GPIO 1, 2, 41, 42; HIGH closes the contact; boot leaves every relay open; a 25 ms all-open gap is audible as two clicks; the USB 5 V rail holds through 92 coil changes; the arm-on-press button model feels right against a real click. Stage 3 takes these as facts from `pin-map.md` and bench test 7.

Not proved, and not touched: bench test 2 (does the VCU hold gear when the node dies), the VCU input pin assignments, the park brake feed. **Stage 3 is still gated on bench test 2.** Root `CONTEXT.md` still says so.

## Things that bite

Everything in the two earlier handoffs still applies. Added today:

- **Empty capture windows again.** Three of five button windows came back empty. What finally worked: say "port opens now" and the window length in the message text, tell the owner to count to three, then run the capture. Do not stack a question and a window in the same message.
- **The Bash tool's heredoc broke on the sketch** (an apostrophe inside a `//` comment tripped the shell layer even with a quoted delimiter). Long files go through the Write tool. Short edits through PowerShell `ReadAllText` / `.Replace` / `WriteAllText` with a throw if the anchor is missing, which caught one bad anchor today before it wrote anything.
- **`Setup/firmware-build.md` has pre-existing double-encoded UTF-8 dashes** (they show as `â€”` and `â€“`). Match on ASCII text when editing that file and use plain hyphens in new text. Not fixed.
- **Serial reset over the port:** `RtsEnable = $true` for 150 ms then `$false` on the `SerialPort` object resets the S3 through USB-Serial/JTAG and gets the banner without replugging.
- **The exerciser leaves a relay closed on purpose** (no timeout). Send `x` before flashing anything else. Flashing resets the chip and opens it anyway, but say so in the log.

## Files touched this session

Committed in `0971de7` plus the follow-up:

- `Tools/Relay-Exerciser/Output/blackmoon_relay_exerciser_v0_2/blackmoon_relay_exerciser_v0_2.ino` (v0.1 committed in `0971de7`, then replaced by v0.2 in the follow-up)
- `Tools/Relay-Exerciser/Output/serial-capture-2026-09-23-relays.txt` (new)
- `Tools/Relay-Exerciser/Output/serial-capture-2026-09-23-relays-serial-driven.txt` (new)
- `Handoffs/2026-09-23-session-3-handoff.md` (this file, new)
- `Tools/Relay-Exerciser/PRD.md` (Status lines, checkboxes)
- `Setup/verify-all.ps1` (rooted at project folder, fourth sketch)
- `Setup/firmware-build.md` (bench tools table, serial line, "as of" line)
- `Shared/Hardware/bench-tests.md` (test 7 result)
- `Shared/Hardware/pin-map.md` (relay rows verified, boot-open fact)
- `Shared/Decisions/2026-09-23-relay-exerciser-bench-only.md` (Status)
- `README.md`, `CONTEXT.md` (pointer wording)

Plus the session 2 files still uncommitted: `Handoffs/2026-09-23-session-2-handoff.md`, the decision file, `CLAUDE.md` rule 6 sentence.
