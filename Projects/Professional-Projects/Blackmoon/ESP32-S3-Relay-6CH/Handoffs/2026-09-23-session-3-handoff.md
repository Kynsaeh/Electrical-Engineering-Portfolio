# Session handoff, 2026-09-23, third session

For the next session. This supersedes `2026-09-23-session-2-handoff.md` for repo state and for what is owed. The morning handoff (`2026-09-23-session-handoff.md`) remains the record of the transceiver and switch work. Read all three, newest wins.

## Continue here: the owner is mid-test on the relay exerciser

**Board (updated after the button run):** `blackmoon_relay_exerciser v0.6` on COM7, banner confirmed, status shows P = CH1+CH3, all relays open, zero changes since boot. v0.6 = v0.5 with the Park mask changed to **CH1 + CH3 (the Neutral relay)** at the owner's correction; v0.4 had CH1 + CH2. Nothing else changed. A 45 s button capture on v0.5 before the change showed every press settling in 40 ms with 0 bounces and every gear change through the 25 ms gap; that capture was discarded at the owner's request. Earlier text in this file that says CH1+CH2 describes v0.4 and v0.5. The owner asked for it flashed fresh so they can test the switches on the latest firmware; that is where the session ended. v0.5 = v0.4 plus a diagnostics-only fix (release chatter no longer corrupts the next settle-time log). v0.4 = v0.3 plus **Park closes CH1 and CH2 together** (owner request, bench demo only). In the car CH1 and CH2 are the VCU Park and Reverse inputs; this map must never reach stage 3. v0.3 = v0.2 plus switch diagnostics in the `[btn]` log. **Every relay screw terminal is empty and must stay empty while this sketch is on the board.** USB-C only.

**What the owner was doing:** pressing the four faceplate buttons and watching the relays click. Their concern all evening was that N and D, then R, seemed to lag. Their last instruction was "check for bugs in the program then handoff"; the review was done (below) and the board is fresh on v0.5 for switch testing.

**Bug review of v0.5 (end of session):** relay path, gear mask, break-before-make, release, cycle test, serial commands, LED render and boot order all read clean and match every capture from today. The one defect found was in the switch diagnostics (fixed in v0.5). Nothing outstanding in the code.

**What is established, in order:**

1. v0.1 carried the stage 1 arm-on-press model: the faceplate LED started blinking on the press edge but the relay waited for the 150 ms hold. The owner saw the LED lead the click. That was the "delay". Not wiring.
2. v0.2 removes the hold: the relay closes on the debounced press edge (40 ms debounce is the only thing between finger and coil). Arm state and blink gone. Two buttons down together still fire nothing. Debounce and the 25 ms break-before-make are unchanged. Tool only; the stage sketches keep the hold.
3. All four gears run one code path with one set of constants. Three serial-driven runs (two on v0.1, one on v0.2) and one button-driven run on v0.1 show N and D with the same 25 to 34 ms gap as P and R. Captures are in `Tools/Relay-Exerciser/Output/`.
4. The owner's presses on v0.2 registered: when the last serial run started, D was already closed and the change count was 11 from their button presses.
5. If N and D still look late by eye, it is the LEDs: white and green are the bare ones near their forward voltage on 3.3 V (bench test 6). The click is not late. Watch the onboard red relay LED for CH3/CH4, or do the bench test 6 swap (white LED to the P pin).
7. Owner asked for Park to close CH1 and CH2 together. v0.4 does that with a per-gear relay mask; break-before-make opens every closed relay first. Serial run P, R, P, N, release: both coils close in the same tick, both read back HIGH, no reset on USB. Capture `serial-capture-2026-09-23-relays-v0_4-park-demo.txt`. **Owner confirmed from the buttons: "P works."**
6. Owner then reported **R** lagging D and N (relay late, then LED late). v0.3 diagnostics, 23 presses: every gear settled in 40 ms with 0 bounces, relay pin HIGH in the same tick. R is identical to the others up to GPIO 2. Capture `serial-capture-2026-09-23-relays-v0_3-switch-diagnostics.txt`. What is left: the CH2 relay itself (compare its click against CH1 during the `c` cycle, which is machine-timed), or the yellow LED. Not the switch, not the firmware. A7 is closed as a side effect (90 to 115 ms taps closed their relay).

**Not yet recorded from the owner:** the by-eye answers for the v0.2 run. Ask these five, one message, no window: (a) did each click land with its onboard red LED, (b) did the faceplate LED come on with the click, (c) did white and green look dimmer or later than red and yellow, (d) did relay LEDs 5 and 6 stay dark, (e) was the RGB blue throughout. Put the answers in bench test 7.

**Next test steps, in order:**

1. Get the five answers above.
2. Meter check while a relay is closed (send `1`, then meter CH1 COM to NO near zero, COM to NC open, CH2 to CH4 open). Record in bench test 7.
3. If the owner wants the LED question settled: bench test 6 swap test, ten minutes. For the R question, run `c` and listen to whether the CH2 click lands one second after CH1 like the others; if it does, the R feel is the yellow LED or perception.
4. When bench work on the relays is finished for the day, flash a stage sketch back (`Stages/01-Panel-Bench/Output/blackmoon_shifter_stage1_v0_7`) and confirm by banner. Decision condition 4 is overruled, so this is a courtesy, not a rule; but nothing gets wired to a relay terminal until the banner shows a stage sketch.

## How to drive the board (what worked today)

- **Capture window:** say "port opens now" and the window length in the message text, tell the owner to count to three, then run the capture. Do not stack a question and a window in the same message. Three of five button windows came back empty when this was not done.
- **Serial session:** PowerShell `System.IO.Ports.SerialPort "COM7",115200`, `DtrEnable=$false`, `RtsEnable=$false`, then `Open()`. Read with `ReadExisting()` in a loop and stamp lines host-side; the firmware prints no timestamps.
- **Reset for the banner:** `RtsEnable=$true` for 150 ms then `$false` resets the S3 through USB-Serial/JTAG. Wait 5 s, the banner and help print, then send `s`.
- **Hands-free sequence** the owner likes to watch: `1` `2` `3` `4` at 2.5 s, `x`, `c` (6.5 s), `b`, `s`. Each `[relay]` line is one click; each `[bbm]` pair is the two-click gear change.
- **Release before flashing anything else:** send `x`. The sketch holds a relay closed on purpose (no timeout).
- Commands: `?` help, `s` status (written and read-back level per pin), `x` release, `1`-`4` close P R N D, `c` cycle, `b` chirp.

## Where the repo stands

- `main` pushed to `origin/main` through the v0.3 commit. Working tree clean at the end of the session.
- Commits today after the morning: `3c43be0` housekeeping, `0971de7` exerciser v0.1 + PRD + decision + bench test 7 + session 2 and 3 handoffs, `5fe4ea6` condition 4 overruled, `fd51d53` exerciser v0.2 (v0.1 folder deleted, in history), then this one (v0.2 capture, handoff rewrite).
- `Setup/verify-all.ps1` compiles four sketches (three stages plus `Tools\Relay-Exerciser\Output\blackmoon_relay_exerciser_v0_6`). All four pass.

## Done this session, in order

1. PRD open questions accepted at the defaults; recorded in `Tools/Relay-Exerciser/PRD.md` Status.
2. Exerciser v0.1 written to the PRD, compiled, flashed, run. Bench test 7 recorded as PASS on the serial evidence: A1-A6, A8-A11, A13. Pins and active-high polarity proven by pin read-back. Break-before-make 25 to 34 ms. 92 changes on USB, no reset. Owner heard the clicks. `Shared/Hardware/pin-map.md` relay rows marked verified.
3. Stage 1 v0.7 flashed back and banner-confirmed per decision condition 4. Owner then overruled condition 4 (recorded in `Shared/Decisions/2026-09-23-relay-exerciser-bench-only.md`) and the exerciser went back on.
4. Owner reported the LED leading the click. Diagnosed as the 150 ms hold. v0.2 written, compiled, flashed, banner-confirmed. PRD Status records that F8 is replaced for this tool.
5. v0.2 serial run watched by the owner; log identical to v0.1 runs. Capture saved.
6. v0.3 switch diagnostics written, flashed, 23-press capture: no switch or firmware lag on any gear. A7 closed.
7. v0.4 Park = CH1+CH2 written, flashed, demo run captured. Bench demo only. Owner confirmed from the button.
8. Bug review; v0.5 diagnostics fix written, flashed, banner confirmed. Board left on v0.5 for switch testing.

## Open items from bench test 7

- The meter check and the five by-eye answers above. A7 closed on v0.3.

## Everything else owed, unchanged from the morning handoff

Prove the transceiver passes frames with the PEAK CAN or CANdapter and pull the breakout's 120 Ω; stage 0 on the car (bench tests 1 and 4, CAN3 connector pin numbers into `pin-map.md`); bench test 6 readings and swap result; stage 1 v0.7 by eye (confirmed LED dark while another blinks), WiFi page from a phone with the antenna fitted, the owed 35 s capture, panel checklist, sign-off. Suggested: `code-review` on stage 1 v0.7 versus stage 2 v0.5 before sign-off.

## What this day proved for stage 3, and what it did not

Proved: CH1 to CH4 are GPIO 1, 2, 41, 42; HIGH closes the contact; boot leaves every relay open; a 25 ms all-open gap is audible as two clicks; the USB 5 V rail holds through well over a hundred coil changes; the switches and breadboard work.

Not proved, and not touched: bench test 2 (does the VCU hold gear when the node dies), the VCU input pin assignments, the park brake feed. **Stage 3 is still gated on bench test 2.** Root `CONTEXT.md` still says so. The exerciser's press-edge button model is not the stage model; stages keep the 150 ms arm-on-press hold from stage 1 v0.7 and rule 8.

## Things that bite

Everything in the two earlier handoffs still applies. Added today:

- **The Bash tool's heredoc breaks on an apostrophe inside the text** even with a quoted delimiter. It bit twice. Long files go through the Write tool. Short edits through PowerShell `ReadAllText` / `.Replace` / `WriteAllText` with a throw if the anchor is missing.
- **`Setup/firmware-build.md` has pre-existing double-encoded UTF-8 dashes** (`â€”`, `â€“`). Match on ASCII text when editing it and use plain hyphens in new text. Not fixed.
- **"Solid" on the exerciser faceplate means coil energized**, never VCU confirmed. Do not carry its render rule, its press-edge button model, or its **Park = two-relay map** (CH1+CH3 in v0.6, CH1+CH2 in v0.4 and v0.5) into a stage sketch. The last one would assert two VCU gear inputs at once.
- **One current sketch per tool**, as for stages: each superseded folder was `git rm`'d after its successor was committed.
- **COM7 "Access is denied" on upload** happened once tonight: another terminal had the port open. The owner closed it. Check for a stray serial monitor before assuming the board is gone.

## Files touched this session

- `Tools/Relay-Exerciser/Output/blackmoon_relay_exerciser_v0_5/blackmoon_relay_exerciser_v0_5.ino` (current; v0.1 to v0.4 in git history)
- `Tools/Relay-Exerciser/Output/serial-capture-2026-09-23-relays.txt` (v0.1, button-driven, A14)
- `Tools/Relay-Exerciser/Output/serial-capture-2026-09-23-relays-serial-driven.txt` (v0.1, serial-driven)
- `Tools/Relay-Exerciser/Output/serial-capture-2026-09-23-relays-v0_2-serial-driven.txt` (v0.2, serial-driven)
- `Tools/Relay-Exerciser/Output/serial-capture-2026-09-23-relays-v0_3-switch-diagnostics.txt` (v0.3, 23 button presses with settle and bounce numbers)
- `Tools/Relay-Exerciser/Output/serial-capture-2026-09-23-relays-v0_4-park-demo.txt` (v0.4, Park closes two relays)
- `Tools/Relay-Exerciser/PRD.md` (Status lines, checkboxes, F8 replaced for the tool)
- `Shared/Decisions/2026-09-23-relay-exerciser-bench-only.md` (Status, condition 4 overruled)
- `Shared/Hardware/bench-tests.md` (test 7), `Shared/Hardware/pin-map.md` (relay rows verified)
- `Setup/verify-all.ps1`, `Setup/firmware-build.md`, `README.md`, `CONTEXT.md` (pointers)
- `Handoffs/2026-09-23-session-3-handoff.md` (this file)
