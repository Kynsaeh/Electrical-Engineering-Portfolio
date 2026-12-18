# Session handoff, 2026-12-17: 1966 C10, power mirror integration

For the next session on the C10 power mirrors. This is the first note on the mirrors; it frames the problem from the Tesla CAN definitions in the repo. The lighting work runs as its own thread in [`../Lighting/`](../Lighting/), and the two are likely to share hardware (section 3, conclusion 4). Newest file in this folder wins.

## 1. Current state

**Repo.** Branch `claude/confident-franklin-bwh899`, two commits ahead of `main` (`bb910b8`), not merged; see the lighting handoff for what each commit holds. The branch is pushed from more than one machine: run `git fetch` and `git status` first. Nothing mirror-specific is in the project folders yet.

**Vehicle.** Donor is a 2023 model year Tesla Model Y (Fremont), cut in half with every electronic module kept, under a 1966 C10 body. Low-voltage bus near 16 V (inferred from model year, not measured). See the [project README](../../../README.md), "Donor vehicle".

**Hardware.** None touched for the mirrors. Not recorded yet: which mirrors the C10 body has (driver side only, or both, and how they mount), where the Tesla mirror assemblies are now, and whether the Tesla touchscreen and steering wheel go into the C10 cab.

**Gate.** Scoping, blocked on question M and the three facts in section 2.

## 2. Continue here: question M

**First, three facts from the owner,** because each one changes the options:

1. Which mirrors the C10 body has now, and how they mount to the door.
2. Whether the Tesla touchscreen and steering wheel stay in the C10 cab. On the Tesla the mirrors are adjusted with the steering-wheel scroll wheel after selecting a mirror on the screen (section 3); without both there is no stock way to command them.
3. Whether the two Tesla mirror assemblies are still on the cut doors, off the car, or wired in somewhere.

**Then question M: what does "power mirrors on the C10" mean?**

| Option | What it means | Trade |
|--------|---------------|-------|
| M1. Tesla mirrors on the C10 doors | Model Y mirror assemblies on adapter plates, plugged into their stock connectors through an extension harness | Every stock function with no new electronics: adjust, fold, heat, memory recall, dip on reverse. Modern mirrors on a 1966 door; adapter plates, door-skin work and a harness through the hinge pillar |
| M2. Period mirrors that follow hidden Tesla mirrors (recommended to evaluate first) | Tesla mirrors stay connected and hidden; C10-style mirror heads with power glass actuators; a C10 module reads each Tesla mirror's position on CAN and drives the C10 glass to match | Period look; memory recall and dip on reverse come along for free; no Tesla faults. Needs actuators with position feedback, room for two hidden Tesla mirrors, and a motor driver in the C10 module |
| M3. Period mirrors on the Tesla outputs | C10-style power actuators wired straight to the Tesla controllers in place of the Tesla mirrors | Least hardware, but the controllers expect position sensors, a fold motor and a heater; missing parts are expected to fault and recall to fail; actuators are usually 12 V motors on a 16 V bus |
| M4. Manual C10 mirrors | Keep the original manual mirrors | No electronics. No power adjustment. The Tesla mirrors still have to stay connected or pass the unplug test (next step 2) |

M2 is recommended for evaluation because it matches the lighting architecture: the Tesla parts stay connected exactly as stock and hidden, and the C10 parts are driven by one module that reads Tesla CAN. M1 is the fallback if the hidden mirrors will not fit or no period actuator with position feedback can be found. The unplug test (next step 2) can move this: if the Tesla controllers tolerate a missing mirror, M2 no longer needs hidden mirrors and becomes "a C10 module reads the driver's mirror commands on CAN".

## 3. This session: findings from the DBC library

All of this comes from the Model 3 DBC files in [`Library/CAN-Messages/Tesla/`](../../../../../../Library/CAN-Messages/Tesla/) (`Body-Controllers/tesla_model_3_body_controllers_model3dbc.dbc` and `Autopilot-and-Screen/tesla_model_3_autopilot_screen_model3dbc.dbc`). The Model Y uses the same body-controller family, but **none of it is confirmed on this car's bus**.

### Mirror messages on Vehicle CAN

| ID | Message | Mirror signals |
|----|---------|----------------|
| `0x102` | `VCLEFT_doorStatus` | `mirrorTiltXPosition`, `mirrorTiltYPosition` (8 bit, 0.02 V per bit, 0 to 5 V); `mirrorState` (idle, tilt X, tilt Y, fold or unfold, recall); `mirrorFoldState` (unknown, folded, unfolded, folding, unfolding); `mirrorRecallState`; `mirrorHeatState` (not available, on, off, off and unavailable, fault); `mirrorDipped` |
| `0x103` | `VCRIGHT_doorStatus` | The same for the right mirror, without heat state. The opendbc file puts `VCRIGHT_mirrorHeatState` in `0x343 VCRIGHT_status` |
| `0x122` | `VCLEFT_doorStatus2` | `mirrorFoldMaxCurrent`, signed, 0.046 A per bit, range about ±2.9 A |
| `0x3C2` | `VCLEFT_switchStatus` (multiplexed, 50 ms) | Index 0: `VCLEFT_rightMirrorTilt` (stop, up, down, right, left). Index 1: steering-wheel scroll ticks and tilts (`swcLeftScrollTicks`, `swcRightScrollTicks`) |
| `0x273` | `UI_vehicleControl` | `UI_steeringButtonMode` (off, steering column adjust, mirror left, mirror right, headlight left, headlight right); `UI_mirrorFoldRequest` (idle, retract, present); `UI_mirrorHeatRequest`; `UI_autoFoldMirrorsOn`; `UI_mirrorDipOnReverse` |
| `0x3E9` | `DAS_bodyControls` | `DAS_mirrorFoldRequest` (none, fold, unfold): the driver-assistance computer can also request a fold |
| `0x7FF` | `carConfig` (index 2) | `GTW_memoryMirrors` (not installed, or `SMR`) |

### How the Tesla mirrors are commanded, inferred from the signal names

The touchscreen sets `UI_steeringButtonMode` to mirror left or mirror right. The steering-wheel scroll ticks reach VCLEFT (`0x3C2`, index 1). VCLEFT moves the left mirror itself and passes right-mirror commands to VCRIGHT as `VCLEFT_rightMirrorTilt`. Each controller reports what its mirror is doing (`mirrorState`) and where it is (`mirrorTiltX/YPosition`). Fold comes from the screen, the auto-fold setting or DAS; heat from the screen; the dip when reversing from a screen setting. This chain has not been observed on the car.

### Conclusions so far

1. **Each Tesla mirror has position feedback.** A tilt position reported as 0 to 5 V is a potentiometer wiper voltage read by the controller; that is what makes memory recall and dip on reverse work. A replacement mirror without sensors will at least break recall, and may fault (M3's main risk).
2. **The motors are driven by the body controllers, not over CAN.** The bus carries the driver's request and the mirror's state and position, which is enough for a C10 module to follow or reproduce the mirror movement (M2), but there is no CAN command a C10 actuator could simply obey.
3. **Fold motor current is reported** to about ±2.9 A, more than one output of a small driver; heaters need their own high-side switch. What this car's mirror assemblies actually contain (heater, fold motor, any auto-dimming glass or lamp) is not known: the DBC shows heat and fold only. Check the connector pin count and the Model Y electrical reference.
4. **The lighting module can drive mirrors too.** The [DRV89xx-Q1 datasheet](../../../../../../Library/Parts/DRV8908_TI-Half-Bridge-Motor-Driver/drv8904-q1.pdf) already in `Library/Parts/` lists side mirror adjustment and mirror fold as target applications: 4.5 to 32 V supply (fine on 16 V), 1 A RMS per half-bridge, up to 6 A with outputs paralleled, SPI with open-load diagnostics, eight PWM generators, 1.5 µA sleep. One DRV8908-Q1 (eight half-bridges) covers X and Y on both mirrors with a shared common per mirror (three half-bridges each), and its PWM can run 12 V actuators at about 75 % duty on the 16 V bus. The same ESP32-S3 and CAN transceiver planned for the lighting module could read the mirror messages; whether lamps and mirrors share one board is a decision for both threads.
5. Where VCLEFT and VCRIGHT sit in the Model Y, and whether the mirror wires run straight to them, is not confirmed. Source is Tesla's Model Y SOP3 (2021 to 2024) electrical reference, which these sessions could not reach.

## 4. Next steps, in order

1. Owner gives the three facts and answers question M (section 2). Record M as a decision in the project README or a `Docs/` note.
2. Unplug test, car awake: disconnect one Tesla mirror at its connector. Record the screen alert, `mirrorState` and `mirrorHeatState` on `0x102` or `0x103`, whether anything else on that controller stops working, and the recovery when it is reconnected. This decides whether the Tesla mirrors must stay connected.
3. CAN capture of `0x102`, `0x103`, `0x122`, `0x3C2`, `0x273` and `0x343` while adjusting each mirror from the scroll wheel, folding and unfolding from the screen, switching heat on, selecting reverse with dip enabled, and recalling a driver profile. Confirm the inferred chain and the position range on this car. Share the logger session with the lighting thread's capture (its next step 3).
4. Bench one Tesla mirror if one is off the car: connector pin count, X and Y motor resistance, position sensor track resistance, heater resistance, fold motor stall current.
5. Measure a C10 door: mirror mounting points, room for a power actuator, harness path through the hinge pillar.
6. For M2 or M3: find a two-axis glass actuator that fits the C10 mirror head, ideally with position sensors.
7. Breadboard: ESP32-S3 devkit, CAN transceiver breakout, DRV8908-Q1 evaluation board and one actuator; drive the actuator to follow a Tesla mirror's position from live CAN.
8. Settle with the lighting thread whether lamps and mirrors share one C10 body module.

## 5. Suggested skills

- `/portfolio-crucible` on the chosen option M before any parts are bought.
- `/portfolio-risk-audit` before the next push.
- `/portfolio-audit` before merging the branch.
