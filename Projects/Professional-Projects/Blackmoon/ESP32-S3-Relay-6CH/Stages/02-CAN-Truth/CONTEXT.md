# Stage 2 — Real CAN truth

**Purpose:** Replace the Stage 1 simulated VCU with the real `0x2F0A000` frame. The panel now shows what the VCU confirms. Relays are still untouched.

## Inputs
- `Stages/00-Sniffer/Output/`: proven TWAI receive and decode
- `Stages/01-Panel-Bench/Output/`: proven UI, timers, and tuned values
- `Shared/Hardware/can3-decode.md`
- Bench test 1 result: does the VCU report P and N distinctly?

## Process
1. Start from the Stage 1 sketch. **Delete** the simulated VCU and its serial commands. Bring in the sniffer's TWAI init and `0x2F0A000` decode.
2. Keep a serial status command (`?`) that prints the last decoded frame and truth age.
3. Bench with a laptop CAN adapter (PEAK CAN or CANdapter) sending hand-built `0x2F0A000` frames before going near the car. Walk every gear value, `Start_Safe` both ways, then stop transmitting to prove the 3 s stale path.
4. On the car: cycle the real selector, confirm the LEDs follow it and the RGB goes amber when `Start_Safe` drops. A button press in this stage is logged as a request and nothing else happens.
5. Record the wheels-up **bench test 2** here, using a relay driven by a bench jumper, not by firmware: assert Drive, confirm `Drive_Mode_State` = 3, cut board power, watch whether the VCU holds Drive. **This result decides whether Stage 3 exists as written.**

## Outputs
- `Output/blackmoon_shifter_stage2_v0_5/blackmoon_shifter_stage2_v0_5.ino` (exists)
- `Output/can-bench-log-<date>.txt`: adapter frames sent and panel response
- Bench test 2 recorded in `Shared/Hardware/bench-tests.md`

## Rules that bite here
- TWAI `LISTEN_ONLY`. Relay pins untouched by firmware.
- Stale is unknown. Boot is unknown. Never assume a gear.
- No sim, demo, or injection mode survives into this sketch.

## Gate to Stage 3
Bench test 2 answers "VCU holds gear". The calibration lead has assigned the VCU `PrkSw/RevSw/NtrlSw/DrvSw` pins. Human sign-off below.

## Status
- Sketch: `blackmoon_shifter_stage2_v0_5.ino` (four-LED hazard scheme, RGB order fix, arm-on-press buttons with 150 ms hold for every gear including R, confirmed LED dark while another gear is armed or requested per the 2026-09-23 decision; same panel code as stage 1 v0.7) compiles clean with arduino-cli (2026-09-22, `Setup/verify-all.ps1`). Written ahead of Stage 0 and 1 sign-off, so it must be re-checked against their results before use.
- Bench test 2: **?**
- Signed off by / date: —
