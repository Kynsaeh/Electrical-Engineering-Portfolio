# Session handoff, 2026-09-22 (end of day)

For the next session. Bench state, what is done, what is not, and exactly where to pick up. The earlier same-day handoffs lived in the Windows Temp folder and are superseded by this file; from now on session handoffs live here in `Handoffs/`.

## Where things stand

- **Firmware on the board:** `blackmoon_shifter_stage1 v0.5` on COM7, confirmed by the help line `Buttons: hold any gear 150 ms alone to send (R the same, by decision)`. Sim latency 400 ms, last known sim gear D.
- **Bench:** four LEDs direct on IO9/10/11/12 (P red, R yellow, N white, D green), return on header 18. Four momentary buttons on a breadboard, IO4/5/6/7, common on header 28. Connections were loose at the end of the button tests and were being reseated. The LED batch turned out to be **mixed**: some LEDs have a sealed inline resistor, some do not, so the single 12.75 mA bench test 5 reading covers only the LED that was measured.
- **Everything is committed** as of this handoff (see the commit that carries this file). The two superseded sketch folders `stage1_v0_3` and `stage2_v0_3` were deleted in the commit after it, per the README convention.

## Done today (all verified on hardware unless stated)

| Item | Where |
| --- | --- |
| Four-LED faceplate, no fault LED; fault = all four flash 2 s | `Shared/Hardware/led-behavior.md`, stage 1 v0.2+ |
| RGB R/G swap (`rgbWrite`), magenta / amber / red verified | stage 1 v0.3+, sniffer v0.2 |
| Every LED, RGB and buzzer row of `led-behavior.md` seen by eye | stage 1 `CONTEXT.md` Status |
| Buttons wired and confirmed momentary; N, D, R taps, short taps, already-confirmed press, refused request all verified | stage 1 Status |
| Simultaneous-press rejection failed on v0.3; **arm-on-press model** in v0.4/v0.5 (blink on press, send after 150 ms held alone, second button cancels, early release sends nothing) | stage 1 v0.5, stage 2 v0.4 (mirror, compiles, not run) |
| **Owner decision: reverse hold removed**, R uses the same 150 ms hold | `Shared/Decisions/2026-09-22-reverse-hold-same-as-other-gears.md`, rule 8 in `CLAUDE.md` |
| Board images, header pinout decode, wiring guide | `Shared/Hardware/`, `Stages/01-Panel-Bench/References/` |
| `Setup/verify-all.ps1` compiles sniffer v0.2, stage1 v0.5, stage2 v0.4 clean | `Setup/` |
| Bench v2 breadboard layout: resistor position in every LED channel, per-LED test 5, screw terminals for the stranded LED leads, 1 kΩ on the buttons, two ground rails | `Stages/01-Panel-Bench/References/bench-breadboard-v2.md` (design only, not built) |

## Not done, in order

1. **Three button rows still owed on the final build** (all three were seen on v0.4 at 80 ms except the 150 ms two-button pair): allowed gear (N) while Start_Safe = 0, normal R tap at 150 ms, N+D together giving `press cancelled`. Ask the user for the eye-and-ear report of the not-ready and stale run on v0.5, then run the 35 s capture below when they say go.
2. **Brightness question:** do white and green look dim next to red and yellow? Record in stage 1 Status and, if it matters, `pin-map.md`. The bench v2 file proposes per-gear duty constants in firmware rather than resistor changes.
3. **Panel checklist** `Stages/01-Panel-Bench/Output/panel-checklist-2026-09-22.md`: every row of `led-behavior.md` and every button row of `bench-wiring-guide.md` section 5, ticked with date and firmware version (v0.3 for LED rows, v0.4/v0.5 for buttons). Tuned values: fast blink 150 ms, pulse 600 ms, press hold 150 ms all gears.
4. **Stage 1 v0.6: WiFi gear selector page.** Built and compiling at `Stages/01-Panel-Bench/Output/blackmoon_shifter_stage1_v0_6/` (`.ino` + `web_page.h`). **Not flashed:** the board was off USB when the upload was attempted (no COM port, no Espressif device). Flash it, confirm the banner says v0.6 and the `[boot]` line says `AP "BlackMoon-Shifter" up ip 192.168.4.1`, then test from a phone per `bench-wiring-guide.md` section 6. Also new: the Blackmoon tree was moved into `Blackmoon/ESP32-S3-Relay-6CH/` at 15:44 on 2026-09-22 by the user or a parallel session; git sees the old paths as deleted and the new folder as untracked, and that move is not committed. Original purpose and design: anyone joins the board's own access point from a phone, opens a page laid out like the faceplate (P alone on the left, R/N/D stacked), presses gears without the physical switches, and watches the live state, so a bad breadboard connection can be told from bad firmware. Design agreed in the session:
   - SoftAP on the board (module is WROOM-1U: **the external antenna must be fitted** on the IPEX/SMA connector or range is centimetres). Page at `http://192.168.4.1`, served from PROGMEM in a `web_page.h` beside the `.ino`. Core `WebServer` and `WiFi` libraries, `handleClient()` in `loop()`; rendering already runs in its own task so blink timing is unaffected.
   - Page presses go through the **same** debounce / hold / cancel path as a physical button: a virtual press holds the input low for 300 ms (a "short tap" option holds 80 ms and should send nothing). Log source string says `web button` so the serial log tells them apart. Two-gear press (N+D) available for the cancel test.
   - Live readout every 250 ms: the raw state of each physical input (a stuck or open switch shows here), confirmed / requested / armed gear, stale, hazard, not-ready, sim state, and the last serial log lines (mirror `Serial.printf` into a small ring buffer).
   - Sim commands (`r s t l P R N D b ?`) exposed as page buttons so the whole walk-through can be run without a serial monitor.
   - Delta to stage 2 is deliberately **not mirrored**: the web fixture is a stage 1 bench fixture like the sim (rule 5). Two lines in `pollButtons()` / `handleButtons()` differ and must be listed in stage 1 Status. Whether a read-only state page should carry into stage 2/3 goes in `Setup/questionnaire.md`.
   - Optional in the same build: per-gear `LED_DUTY[4]` for brightness balance.
   - Update `verify-all.ps1`, `firmware-build.md`, stage 1 `CONTEXT.md` (current folder v0_6), README tree, and delete the v0_5 folder only after v0.6 is committed.
5. Fill stage 1 Status, leave "Signed off by / date" for the human.
6. Next stages per `CONTEXT.md`: stage 0 sniffer needs the board and a CAN transceiver on the car's CAN3. Stage 2 needs 0 and 1 signed off. Stage 3 stays blocked on bench test 2.

## The owed capture (item 1)

Board in D. Sequence: `s` at 0 s (Start_Safe off, RGB amber). 4 s: tap **N** (allowed while not ready: chirp, white blinks, white solid). `s` at 8 s. 12 s: tap **R** (chirp, yellow blinks, yellow solid). 20 s and 28 s: **N and D together** (nothing, `press cancelled` in the log). `?` at 35 s.

```powershell
$p=New-Object System.IO.Ports.SerialPort "COM7",115200; $p.DtrEnable=$true; $p.Open(); Start-Sleep -Milliseconds 300; $null=$p.ReadExisting(); $p.Write("s"); Start-Sleep -Seconds 8; $p.Write("s"); Start-Sleep -Seconds 27; $p.Write("?"); Start-Sleep -Milliseconds 600; $o=$p.ReadExisting(); $p.Close(); $o
```

If the taps land outside the window, re-run rather than argue.

## Things that bite

- The user is on the clock at the bench: one serial capture per turn, one line saying what the command does, log verbatim in a code block.
- The first tap of every capture has landed before the port opened. Tell the user to start counting when they see the command running.
- Read `?` before a refused-request test and pick a gear the board is not in; unplanned taps have put the board in the gear about to be tested.
- COM7 disappears for 2 to 3 s after any reset or replug. COM3 to COM6 are Bluetooth.
- Python heredocs with `\n` inside C printf strings fail through the Bash tool. Write the script to a file and run it with `C:\Users\jbrad\AppData\Local\Programs\Python\Python312\python.exe`.
- Helper functions sit below all structs (Arduino auto-prototype trap).

## Suggested skills next session

`code-review` on stage 1 v0.6 against stage 2 v0.4 before sign-off (the only intended delta is the web fixture). `diagnosing-bugs` only if the capture shows a button row misbehaving. Follow `CLAUDE.md` and `CONTEXT.md` for everything else.

## Later the same day: folder names aligned with the portfolio repo

The whole tree was renamed to the portfolio's folder convention (hyphenated, each word capitalised, acronyms kept). Old name on the left, new on the right:

| Was | Now |
| --- | --- |
| `ESP32-S3-RELAY-6CH/` | `ESP32-S3-Relay-6CH/` |
| `stages/00-sniffer`, `01-panel-bench`, `02-can-truth`, `03-relays-live` | `Stages/00-Sniffer`, `01-Panel-Bench`, `02-CAN-Truth`, `03-Relays-Live` |
| `<stage>/output/`, `<stage>/references/` | `<stage>/Output/`, `<stage>/References/` |
| `shared/handoff`, `decisions`, `hardware`, `ski-reference` | `Shared/Handoff`, `Decisions`, `Hardware`, `SKI-Reference` |
| `handoffs/`, `setup/`, `_config/` | `Handoffs/`, `Setup/`, `Config/` |

Arduino sketch folders keep their lowercase names because they must match the `.ino` file. Every path in the docs, sketch comments and `Setup/verify-all.ps1` was updated in the same pass, including the paths in the older handoff text above. A `README.md` was added at `Blackmoon/` and the repository root README now lists Blackmoon.
