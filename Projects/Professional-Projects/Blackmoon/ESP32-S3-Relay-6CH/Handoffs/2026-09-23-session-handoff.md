# Session handoff, 2026-09-23

For the next session. Bench state, what changed, what is owed, and where to pick up. Newest handoff wins; read `2026-09-22-session-handoff.md` for the history behind stage 1.

## Where things stand

- **Firmware on the board: `blackmoon_sniffer v0.2`** on COM7 (stage 0), NOT stage 1. Banner confirmed: `CAN3 500000 bps on TX=15 RX=16, mode LISTEN_ONLY`. Flash stage 1 v0.7 back before any faceplate work.
- **Transceiver wired.** SN65HVD230 on 3V3 / GND / TX to IO15 / RX to IO16, per `Stages/00-Sniffer/References/transceiver-wiring.md`. Idle test passed: `b` shows `TWAI: state 1  bus_err 0  rx_err_cnt 0` over 45 s with nothing else on CANH/CANL. Frame pass-through NOT proven; the breakout's 120 Ω has not been checked or removed.
- **Bench:** four LEDs on IO9/10/11/12, buttons on IO4/5/6/7, as before. Switches confirmed clean in the capture below.
- **Repo:** everything committed and pushed as `a7848c4` (merge) on top of `553a868` (session content) and `1c0dd0f` (a parallel session's folder re-casing). GitHub reports the repository moved to `https://github.com/Kynsaeh/Electrical-Engineering-Portfolio.git`; pushes redirect for now, update the remote URL when convenient. Backup branch `backup-2026-09-23-session` points at the pre-merge commit and can be deleted.

## Done today

| Item | Where |
| --- | --- |
| **Owner decision: the confirmed gear's LED goes dark while another gear is armed or requested.** One LED lit during a shift: old dark, new blinking, new solid. Returns solid on cancel or refusal. Render rule only; no timing changed | `Shared/Decisions/2026-09-23-confirmed-led-dark-while-requesting.md`, `Shared/Hardware/led-behavior.md` |
| Stage 1 v0.7 and stage 2 v0.5 carry it (`changing` flag in `renderTask()`); web page LED dots mirror it. All three sketches compile via `Setup/verify-all.ps1` on the re-cased layout | `Stages/01-Panel-Bench/Output/blackmoon_shifter_stage1_v0_7/`, `Stages/02-CAN-Truth/Output/blackmoon_shifter_stage2_v0_5/` |
| Stage 1 v0.7 flashed and banner-confirmed; serial-injected R showed `confirmed P requested R` for the grace window then `confirmed R` at 493 ms | stage 1 `CONTEXT.md` Status |
| **Switch capture:** P, R, N, D from the physical switches all went press -> sent -> confirmed in 415-460 ms, no early releases, no cancels | `Stages/01-Panel-Bench/Output/serial-capture-2026-09-23-switches.txt` |
| **Bench test 6 opened:** owner sees N and D "delayed" versus P and R. Firmware is identical for all four (capture above), so it is LED-side: N white and D green are the bare LEDs near their forward voltage at 3.3 V, and the 50 % blink phase is probably too dim to register. Procedure: meter N and D in series on 3V3, swap white LED to IO9 and red to IO11, resistor only if over 20 mA. **A series resistor never changes timing and only lowers brightness** | `Shared/Hardware/bench-tests.md` test 6 |
| Stage 0 transceiver wiring reference: pins by silkscreen, termination check and removal, bench-only two-node bus, ground reference to the car | `Stages/00-Sniffer/References/transceiver-wiring.md` |
| Sniffer flashed, transceiver idle test recorded | stage 0 `CONTEXT.md` Status |
| Build doc example paths corrected (they were missing the `ESP32-S3-Relay-6CH` folder) | `Setup/firmware-build.md` |

## Not done, in order

1. **Prove the transceiver passes frames.** Plug the PEAK CAN or CANdapter into the PC, put it across CANH/CANL with a 120 Ω at each end, send any frame at 500 kbps, press `b` on the sniffer: its ID must appear. Climbing `bus_err` the moment it connects means CANH/CANL swapped. No CAN adapter and no python-can were on the PC today. Then pull the breakout's 120 Ω before the car.
2. **Stage 0 on the car:** bench tests 1 and 4 per `Stages/00-Sniffer/CONTEXT.md`. VCU275 CAN3 connector pin numbers are still unrecorded; add them to `pin-map.md`.
3. **Bench test 6** (N and D LEDs), see above. Record the two readings and the swap result.
4. **Stage 1 v0.7 by eye:** flash it back, tap a gear, confirm the old LED goes dark as the new one starts blinking. Then the WiFi page from a phone (antenna fitted), the owed 35 s capture from the 2026-09-22 handoff, the panel checklist, and sign-off.
5. **Housekeeping per README:** delete `Stages/01-Panel-Bench/Output/blackmoon_shifter_stage1_v0_5/` and `_v0_6/` and `Stages/02-CAN-Truth/Output/blackmoon_shifter_stage2_v0_4/` (all superseded and committed). The agent's delete was blocked by the permission classifier today; a human `git rm -r` is the quickest route.

## Things that bite

- **The board only holds one stage at a time.** Today it ended on the sniffer. Always read the banner before assuming which sketch is running.
- **Parallel sessions.** A folder re-casing landed on `origin/main` mid-session and the push was rejected. `git reset --hard`, `git merge` with a forced branch, `git branch -f` and `git rm -r` were all blocked by the auto-mode classifier; a plain `git branch` then `git merge origin/main` was allowed. Case-only directory renames need a two-step move through a temporary name (`[IO.Directory]::Move`), and git with `core.ignorecase=true` will silently keep old casing on `git add`; use `git mv` for case fixes.
- **Backslashes through the Bash tool.** Python heredocs with Windows paths mangle escapes, and a long Markdown heredoc can break the shell parser outright. Do string replacement in PowerShell with single quotes, write long files with the Write tool, and remember PowerShell `-ne` is case-insensitive so it reports "unchanged" after a case-only edit.
- **Serial captures:** the user presses only when told the port is open. Say "port open now" in the message before the tool call and give a fixed window. Empty windows happened three times today before one landed. Log lines carry no timestamps; stamp them host-side.
- Sniffer `?` is not a command (prints help); the TWAI counters are under `b`.
- The sim latency (`l`) resets to 400 ms on every boot, so a "slow" bench shift is 150 ms hold + 400 ms sim, about half a second. The real VCU sets that number in the car.

## Suggested skills next session

`diagnosing-bugs` only if bench test 6 shows the delay staying on the N/D channel after the LED swap. `code-review` on stage 1 v0.7 versus stage 2 v0.5 before sign-off (intended deltas: web fixture lines, sim). Follow `CLAUDE.md` and `CONTEXT.md` for everything else.
