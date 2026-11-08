# Stage 3 — Relays drive the VCU, OTA added

**Purpose:** The node now requests gears for real. CH1–4 hold +12 V onto the VCU gear inputs, CH5 controls the park brake on its NC contact. OTA is added because the node is about to be buried in the console.

**Do not write this stage until the root `CONTEXT.md` says bench test 2 passed.**

## Inputs
- `Stages/02-CAN-Truth/Output/`: proven truth path and UI
- `Shared/SKI-Reference/`: `aem_node` GPIO gear-select path. `applyGearOutputs()` exactly-one-asserted, `GEARSEL_BBM_MS 25` break-before-make, `GEARSEL_BOOT`, 5 km/h direction-flip interlock
- `Shared/Hardware/pin-map.md`: relay screw-terminal table
- VCU input pin assignments from Tony (`Setup/questionnaire.md`)

## Process
1. Port the SKI gear-select path with `GEAROUT_ACTIVE_HIGH 1` (this board is active-high; SKI's comment assumes active-low) and `GEAROUT_HAS_NEUTRAL 1`. Update pin numbers to 1/2/41/42/45.
2. Request flow: button press, one chirp, close that relay and open the others (break-before-make), fast-blink the requested LED, solid when `Drive_Mode_State` confirms. After the 1.5 s grace with no confirmation: fault fast-blink and two chirps.
3. Park brake on CH5 NC: gated on speed, and does nothing when speed is unknown.
4. Blink timing is already on a FreeRTOS task. Add ElegantOTA at `/update` per house rules and confirm the render task is unaffected by `handleClient()` stalls.
5. Wheels-up: request every gear, confirm the VCU follows, confirm refusals show correctly, pull the node's power mid-Drive and confirm behavior matches bench test 2.

## Outputs
- `Output/blackmoon_shifter_stage3_v0_1/blackmoon_shifter_stage3_v0_1.ino` (not yet written: blocked on bench test 2)
- `Output/drive-test-<date>.md`: wheels-up results
- Any change to relay wiring recorded back into `Shared/Hardware/pin-map.md`

## Rules that bite here
- Gear relays on **NO** so a dead node asserts no gear. Park brake on **NC** so a dead node leaves it locked.
- Relay commons come from **fused, ignition-switched** 12 V, never permanent battery.
- TWAI still `LISTEN_ONLY`.
- No test fixture of any kind in this sketch.

## Gate to vehicle install
Wheels-up drive test signed off. Fault paths tried on purpose. Human sign-off below.

## Status
- Sketch: **blocked on bench test 2**
- Signed off by / date: —
