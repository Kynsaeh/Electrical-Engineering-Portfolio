# Stage 1 — Faceplate on the bench (buttons, LEDs, buzzer, simulated VCU)

**Purpose:** Prove the human interface without a car. Debounce, reverse hold, every LED and buzzer pattern, grace and stale timers. A simulated VCU driven from the serial monitor stands in for CAN.

**This sketch is a bench fixture. It never goes in the vehicle.**

## Inputs
- `shared/hardware/pin-map.md`: buttons 4/5/6/7, LEDs 9/10/11/12, fault 13, buzzer 21, RGB 38
- `shared/hardware/board-header-pinout.md`: which socket position each GPIO is on
- `references/bench-wiring-guide.md`: step-by-step bench build and the sim walk-through
- `shared/hardware/led-behavior.md`: the pattern table this stage must reproduce exactly
- Faceplate harness, 11 conductors, two separate grounds

## Process
1. Build `output/blackmoon_shifter_stage1_v0_1/` per `_config/build.md`. Written without a compiler; expect fixes.
2. Wire the faceplate. Measure LED current first (**bench test 5**): under 15 mA wire direct, over 25 mA add a 150 Ω resistor at the board end.
3. Confirm the boot banner. The panel must pulse "unknown" at power-on until the sim VCU is told to answer.
4. Walk the sim commands: `r` refuse next, `s` toggle Start_Safe, `t` toggle truth alive, `l` cycle latency 100/400/1200 ms, `P R N D` force sim gear, `1 2 3 4` inject a request, `b` buzzer, `?` state, `h` help.
5. Verify by eye every row of `led-behavior.md`. Verify reverse needs a 600 ms hold and simultaneous presses are ignored.
6. Tune blink rates and hold time by feel on the real faceplate and record the chosen values.

## Outputs
- `output/blackmoon_shifter_stage1_v0_1/blackmoon_shifter_stage1_v0_1.ino` (exists)
- `output/panel-checklist-<date>.md`: every pattern row ticked, tuned timing values
- Bench test 5 recorded in `shared/hardware/bench-tests.md`

## Rules that bite here
- Relay pins untouched. No CAN at all in this stage.
- The simulated VCU is a bench fixture. It is **deleted** in Stage 2, not disabled, and never gets a build flag.
- LEDs render from a FreeRTOS task, not `loop()`, so a stalled loop cannot freeze a blink into a fake "confirmed".

## Gate to Stage 2
Every pattern verified. Bench test 5 recorded. Human sign-off below.

## Status
- Sketch: `blackmoon_shifter_stage1_v0_1.ino` compiles clean with arduino-cli (2026-09-22, `setup/verify-all.ps1`). Not yet run on hardware.
- Bench test 5: **?**
- Tuned values (fast blink, slow pulse, reverse hold): **?**
- Signed off by / date: —
