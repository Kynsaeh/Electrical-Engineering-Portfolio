# 01-Dash: Product Requirements (PRD)

| | |
|---|---|
| Status | **Draft v0.3** (2026-11-06), for review |
| Scope | Electronics and firmware behind the new instrument faceplate |
| Faceplate | [`../Mechanical/Faceplate/faceplate_v8.svg`](../Mechanical/Faceplate/faceplate_v8.svg), plate 250 × 137.5 mm |

**Decided** means agreed with the owner. **Proposed** means it's my default until someone reviews it. Open questions are numbered **OQ-n** and collected in section 9.

## 1. Summary

The 1937 Buick Special is being converted to electric drive, using a Tesla Model 3 motor. The original instrument cluster gets a new faceplate that looks factory 1937, with EV legends. Behind it, a custom board reads the EV system over CAN and drives the following:
- the needles, through gauge steppers;
- four backlit gear letters;
- the BRIGHT LIGHTS lamp;
- an electromechanical odometer.

From the driver's seat it should look and behave like an original dash.

## 2. Goals and non-goals

**Goals**
1. Every instrument on the faceplate shows live data from the EV system.
2. With the car off, the dash looks original. The needles rest and no modern parts are visible.
3. Needles move like mechanical gauges: smooth and damped, never jumpy.
4. Faults and stale data are visible to the driver and never shown as a valid reading.
5. Calibration (tyre size, ratio, scales) can change without new firmware.

**Non-goals**
- Reusing the original gauge movements, senders or speedometer cable. The originals are preserved, not used (decided).
- Screens, touch input or a range readout. Range was considered and not taken (decided).
- Choosing the EV system. The VCU is the Dynam Labs VCU+, running a Tesla Model 3 rear drive unit (decided by the owner, 2026-11-06). The BMS belongs to the battery work; the dash adapts to it. See OQ-1.
- A warning chime or buzzer. The original had none (decided, OQ-15).
- A message ring behind the SAFETY FIRST spot (removed by the owner, 2026-11-06). Faceplate drafts v3–v8 still cut its window. How warnings show without it is OQ-18.
- Faceplate artwork and printing, which are covered by the faceplate drafts.

## 3. System context

```
 EV system (Dynam Labs VCU+, Model 3 rear drive unit, BMS not yet chosen)
        │ CAN
        ▼
 ┌──────────────── dash board (behind faceplate) ────────────────┐
 │ ESP32 + CAN transceiver                                       │
 │  ├─ 5 gauge steppers: Speed, Charge, Motor °C,                │
 │  │                    Battery °C, Regen kW                    │
 │  ├─ 4 gear-letter LEDs (P R N D)                              │
 │  ├─ BRIGHT LIGHTS lamp LED                                    │
 │  └─ odometer drum counter(s)                                  │
 └───────────────────────────────────────────────────────────────┘
        ▲ one harness connector on the back of the board (NFR-5):
          CAN, 12 V permanent, ground, ignition/run, charge wake,
          high beam, panel lighting
```

- **Processor:** ESP32, with its built-in CAN controller and an external transceiver (proposed).
- **Gauge steppers:** X27.168-type steppers. They have an internal end stop for homing and fine steps (proposed; chosen over hobby servos).
- **Firmware:** PlatformIO (proposed; already set up on the development PC).

## 4. Instruments: functional requirements

### 4.1 Speedometer

| ID | Requirement |
|---|---|
| FR-1 | Shows road speed from 0 to 120 MPH over the faceplate's 180° sweep (1.5° per MPH). The faceplate legend is MPH (decided). |
| FR-2 | Speed is computed from the motor speed the inverter reports, divided by the drive unit's fixed reduction and multiplied by the tyre rolling circumference (decided, OQ-2). The reduction and circumference are calibration values. Wheelspin makes it read high and locked wheels briefly read low; no wheel-speed sensor is added. |
| FR-3 | Never reads below true speed. Target accuracy is 0 to +2 MPH from 0 to 120 MPH (proposed). |
| FR-4 | Above 120 MPH the needle holds at 120. It never wraps or hits the stop hard. |

### 4.2 Odometer and trip

| ID | Requirement |
|---|---|
| FR-5 | Total distance uses a 5-digit electromechanical drum counter, stepped by the ESP32 (decided). |
| FR-6 | The trip meter uses 4 digits, the last one tenths, as drawn on the faceplate. It resets with a period-style knob under the dash, linked to the counter's mechanical reset (decided, OQ-11). The trip counter must therefore have a mechanical reset that a linkage can reach through the cluster housing. Because the cluster must come out by undoing only its one connector (NFR-5), either the knob mounts on the cluster, or its linkage separates without tools. |
| FR-7 | Distance comes from the same source as speed (FR-2). Both counters show miles, to match the MPH dial (decided, OQ-10); internal units are metres. |
| FR-8 | The ESP32 also stores total distance in non-volatile memory, written in a wear-limited way, so a counter can be checked or replaced. |

### 4.3 Charge (was Gas)

| ID | Requirement |
|---|---|
| FR-9 | Shows battery state of charge on the E / ½ / F scale, using the BMS's usable SOC: E is 0 % usable and F is 100 % usable (decided, OQ-3). As with a fuel gauge, E means stop soon; the pack still holds its bottom buffer. |

### 4.4 Motor °C (was Water)

| ID | Requirement |
|---|---|
| FR-10 | Shows motor temperature on the 0 / 60 / 120 °C scale (decided). The 0–60 and 60–120 halves of the original dial are unequal in length, so each half is mapped on its own. |
| FR-11 | The source is the stator temperature the inverter reports (decided, OQ-4). Check the 120 °C top end against the controller's derate threshold once the controller is chosen. |

### 4.5 Battery °C (was Oil)

| ID | Requirement |
|---|---|
| FR-12 | Shows battery temperature on the −20 / 20 / 60 °C scale (decided). The car will be driven and parked outdoors in freezing weather, so the full cold range stays on the dial (OQ-5). Readings beyond the scale hold at the end of the scale. |
| FR-13 | The source is the hottest cell temperature from the BMS (decided, OQ-6). |

### 4.6 Regen kW (was Battery ammeter)

| ID | Requirement |
|---|---|
| FR-14 | Shows battery power: drive power above 0, up to 75 kW, and regen below 0, down to 75 kW (decided). The needle rests at 0, in the middle of the window. 75 kW is the 1937 engine's 100 hp. |
| FR-15 | Power = pack voltage × pack current, or a power signal if one is provided. Values beyond ±75 kW hold at the end of the scale. |
| FR-16 | While charging, the needle shows charge power on the regen side, as the original ammeter did while the generator charged (decided, OQ-7). DC fast charging above 75 kW holds at the end of the scale. |

### 4.7 Gear letters P R N D

| ID | Requirement |
|---|---|
| FR-23 | Lights only the gear the VCU confirms, one letter at a time, with an LED behind each letter (decided). Each letter is lit only by its own LED: no light bleeds into a neighbouring letter or around the plate (decided). How this is done is OQ-16. |
| FR-24 | When the gear is unknown or stale, no letter is lit. With the key off, no letter is lit (decided, OQ-9); this includes charging with the key off (proposed). The lit P in the v8 modes sheet's Off picture is a preview only. |

### 4.8 BRIGHT LIGHTS lamp

| ID | Requirement |
|---|---|
| FR-25 | Lights when high beam is on, from a hard-wired 12 V high-beam input, as on the original. |

### 4.9 Night lighting

| ID | Requirement |
|---|---|
| FR-32 | Panel lighting comes on with the parking/headlamp switch, as on the original (decided, OQ-14). It uses warm-white LEDs, chosen to look like incandescent bulbs (proposed). The panel LEDs run straight from the panel-lighting feed, not through the ESP32, so they light even while the board sleeps (proposed). While panel lighting is on, the board drops the gear letters to a matching night level. There is one night level and no dimmer knob (decided). |

## 5. Power, start-up and shut-down

| ID | Requirement |
|---|---|
| FR-26 | The board is fed from permanent 12 V. It wakes on ignition/run, or on a hard-wired charge signal from the VCU or charger, such as plug present (decided). When both are off, it parks every needle at rest, turns off every letter and light, and then sleeps. |
| FR-27 | At power-up it homes every stepper against its stop. There is no needle sweep (decided, OQ-12): after homing, the needles rise to their readings as on an original dash. Live readings show within 2 s of ignition on (proposed). |
| FR-28 | If a signal is stale for more than 500 ms (proposed), its needle eases back to rest. A needle never freezes on its last value. |
| FR-29 | Sleep current is low enough not to drain the 12 V battery over weeks parked. The target is ≤ 1 mA (proposed). |

## 6. Needle behaviour

| ID | Requirement |
|---|---|
| FR-30 | Each needle is updated at least 50 times a second, with damping set per gauge (proposed). Speed and Regen kW respond quickly; the temperature needles move slowly, like the originals. |
| FR-31 | No audible stepper noise or visible stepping at normal speeds (proposed: microstepping). |

## 7. Interfaces

### 7.1 CAN signals needed

The source is the Dynam Labs VCU+ (OQ-1); its manuals are in [`Vendor-Docs/`](Vendor-Docs/). The bit rate and IDs come from Dynam's DBC file. The VCU+ must provide these signals on CAN. For any signal its standard messages lack, a VCU+ plugin can send a custom CAN message on CAN2 or CAN3 (Plugin Reference Manual, `sendCAN`).

| Signal | Unit | Used by | Notes |
|---|---|---|---|
| Motor speed | rpm | Speed, odometer | ÷ fixed reduction × tyre circumference (FR-2) |
| State of charge, usable | % | Charge | FR-9 |
| Pack voltage, pack current (or pack power) | V, A (kW) | Regen kW | sign: + = discharge, − = regen or charging |
| Stator temperature | °C | Motor °C | FR-11 |
| Hottest cell temperature | °C | Battery °C | FR-13 |
| Confirmed gear | P/R/N/D | Gear letters | |
| Ready to drive | flag | None yet | Was the message ring; see OQ-18 |
| Charging active | flag | None yet | Was the message ring; see OQ-18 |
| Power limit active | flag | None yet | Was the message ring; see OQ-18 |
| Fault / service required | flag or code | None yet | Was the message ring; see OQ-18 |

### 7.2 Discrete I/O

Every input below, and CAN, comes in through the one harness connector (NFR-5). The outputs stay inside the cluster.

| Signal | Direction | Notes |
|---|---|---|
| 12 V permanent | in | Supply |
| Ground | in | Supply return |
| Ignition / run | in | Wake |
| Charge wake | in | Wake while charging, from the VCU or charger (FR-26) |
| High beam | in | BRIGHT LIGHTS |
| Panel lighting | in | From the parking/headlamp switch; sets the night level (FR-32) |
| 5 gauge steppers, 4 gear LEDs, lamp LED, drum counter coil(s) | out | Inside the cluster; not on the harness connector |

The trip reset is mechanical (FR-6) and has no electrical input.

**Note (2026-11-06):** the connector carries 8 wires. It could drop to 4 (CAN pair, 12 V, ground) with two changes:
- A CAN transceiver with wake-on-bus could replace the ignition and charge-wake wires. This only works if the chosen VCU (OQ-1) sends messages whenever the car is on and whenever it is charging.
- High beam and panel lighting could come over CAN, but only if another module reads the light switch and sends its state; nothing in the current plan does that.

Both stay hard-wired for now. Revisit the wake wires once the VCU is chosen.

## 8. Non-functional requirements

| ID | Requirement |
|---|---|
| NFR-1 | **Supply:** 12 V nominal, working from 9 to 16 V, with reverse-polarity protection and automotive transient protection (proposed). The 12 V comes from a DC-DC on the traction pack that charges a small 12 V battery (decided, OQ-13). The battery keeps the permanent feed alive while the pack contactors are open. |
| NFR-2 | **Temperature:** works in the cabin from −20 to +70 °C (proposed). |
| NFR-3 | **Look:** nothing modern is visible from the driver's seat. Everything sits behind the faceplate and inside the cluster housing. |
| NFR-4 | **Fit:** the board and mechanisms fit the cluster housing depth (to be measured). |
| NFR-5 | **Connector:** the cluster has exactly one cable to the car. Its single harness connector is mounted on the back of the PCB, so the cluster unplugs in one step (decided). CAN, power, ground and every discrete input in 7.2 go through it, and nothing else is wired between the cluster and the car. It is a sealed automotive connector (proposed). The harness is clamped to the car near the cluster, so the board doesn't carry the harness's weight (proposed). |
| NFR-6 | **Units:** SI inside firmware and documentation. Converted for display only where the faceplate legend requires it (MPH, miles). |
| NFR-7 | **Configuration:** calibration values (tyre circumference, ratio, gauge maps, CAN IDs and scaling) live in non-volatile memory and can be changed without reflashing (proposed), over the service link (OQ-17). |
| NFR-8 | **Diagnostics:** a log of received signals, states and faults over the service link (OQ-17) (proposed). |

## 9. Open questions

### 9.1 Open

| # | Question | Owner | Status |
|---|---|---|---|
| OQ-1 | Which VCU, inverter and BMS drive the Model 3 motor? This sets the CAN bus, bit rate and signals. | Owner | **VCU decided (2026-11-06):** Dynam Labs VCU+, the unit the firm used on the 997 EV. The VCU+ supports the Model 3 **rear** motor only, so the drive unit is a Model 3 rear (Quick Start Guide, "Drive Unit"). **BMS still open**, as part of the battery work; the VCU+ supports Orion, Fellten UBP, Vero or a custom plugin (Quick Start Guide, "Battery Management Systems"). Bench milestones M1–M4 use simulated CAN until the car's DBC and BMS are known. |
| OQ-16 | Gear letters: how is each of P R N D backlit so its light stays inside its own letter, with no bleed into the others (FR-23)? Options to evaluate: a separate light-tight chamber per letter, such as an opaque 3D-printed light box with divider walls, sealed to the back of the plate with a foam gasket; an opaque block-out ink layer printed behind the face everywhere except the letters; and a diffuser in each chamber so the letter lights evenly. | Owner | **Open.** Settle before the faceplate is ordered, because the print has to know how the letters are treated. |
| OQ-17 | Service link: with only one harness connector (NFR-5), how are configuration (NFR-7) and diagnostics (NFR-8) reached? Options: a USB port on the board, reachable only with the cluster out; the car's CAN bus, through the same connector; or the ESP32's built-in Bluetooth or Wi-Fi, with no cable at all. | Owner | **Open.** |
| OQ-18 | Warnings without the message ring: the ring was the only place READY, CHARGING, POWER LIMITED and SERVICE showed, including faults, stale data (FR-28) and cold-battery limits. Show them another way, or not at all? | Owner | **Open.** Opened when the ring was removed (v0.3). |

### 9.2 Answered in v0.2

| # | Question | Answer | Where |
|---|---|---|---|
| OQ-2 | Speed source | Motor rpm ÷ fixed reduction × tyre circumference | FR-2 |
| OQ-3 | Charge gauge E / F | BMS usable SOC: E = 0 %, F = 100 % usable | FR-9 |
| OQ-4 | Motor °C source | Stator | FR-11 |
| OQ-5 | Driven in freezing weather? | Yes; keep −20 / 20 / 60 °C | FR-12 |
| OQ-6 | Battery °C source | Hottest cell | FR-13 |
| OQ-7 | Regen kW while charging | Shows charge power on the regen side | FR-16 |
| OQ-8 | Message priority | SERVICE > CHARGING > POWER LIMITED > READY > SAFETY FIRST | FR-20 (removed in v0.3 with the ring) |
| OQ-9 | Gear letter with the car off | None lit | FR-24 |
| OQ-10 | Odometer unit | Miles | FR-7 |
| OQ-11 | Trip reset | Period-style knob under the dash, on the counter's mechanical reset | FR-6 |
| OQ-12 | Needle sweep at start-up | No | FR-27 |
| OQ-13 | 12 V source | DC-DC from the traction pack, charging a small 12 V battery | NFR-1 |
| OQ-14 | Night lighting | On with the parking/headlamp switch, one night level, no dimmer | FR-32 |
| OQ-15 | Warning chime | None | Section 2 |

## 10. Milestones (proposed)

| # | Milestone | Done when |
|---|---|---|
| M0 | PRD agreed | Open questions answered or deferred with an owner |
| M1 | Bench needle | ESP32 + CAN transceiver + one X27.168 follows a simulated CAN signal smoothly |
| M2 | Bench dash | All five needles, gear LEDs and lamp run from replayed CAN data |
| M3 | Odometer and power | Drum counters count correctly, and key-off parking works on hold-up power |
| M4 | PCB rev A | A board that fits the cluster housing passes the M2–M3 tests |
| M5 | In car | Works against the real VCU, with speed checked against GPS |

## Revision history

| Rev | Date | Change |
|---|---|---|
| 0.1 | 2026-10-29 | First draft from the faceplate decisions (drafts v1–v8) |
| 0.2 | 2026-10-29 | Review with the owner: OQ-2 to OQ-15 answered, OQ-1 deferred. Adds the charge wake (FR-26), night lighting (FR-32), gear-letter light isolation (FR-23), the single harness connector on the back of the board (NFR-5), OQ-16 and OQ-17. |
| 0.3 | 2026-11-06 | Message ring removed by the owner: FR-17 to FR-22 and the old M3 deleted, ring references taken out of FR-13, FR-26 to FR-28, FR-32, sections 3 and 7, and NFR-4. Adds OQ-18 (warnings without the ring) and the connector wire-count note in 7.2. Records the VCU in OQ-1 (Dynam Labs VCU+, Model 3 rear drive unit) and adds its manuals in `Docs/Vendor-Docs/`. |
