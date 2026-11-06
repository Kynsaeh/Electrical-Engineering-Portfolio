# 01-Dash: Original 1937 Gauges, Characterisation Log

| | |
|---|---|
| Status | In progress, started 2026-11-05 |
| Purpose | Find out how each original instrument works, as input to the old-vs-new decision. The PRD ([`PRD.md`](PRD.md), v0.3) still assumes all-new movements. |
| Cluster | Out of the car (2026-11-05) |
| Equipment | Multimeter; bench supply (lowest setting 1 V; maximum current and current limit not yet known); DeWalt 20 V drill |

**Measured** means read on the bench. **Inferred** means worked out from measurements. Neither has been confirmed by a manual or a part number yet. Original dial legends are quoted as printed (°F, psi); all test values are SI.

## Status

| Instrument | Status |
|---|---|
| Gas | Unpowered checks done; powered tests next |
| Water | Not started |
| Oil | Not started |
| Battery (ammeter) | Not started |
| Speedometer / odometer | AC head; forward direction found; spun to 120 MPH with a drill; turns per mile next |
| Lamps | Not started |

## Gas

### Identification (measured)

- Two studs on the back. No tube fitting, so the gauge is electric.
- Markings: not yet recorded.
- Unpowered needle rest position: not yet recorded.
- Tilt test (does the needle swing freely with power off?): not yet done.

### Resistance triangle (measured, 2026-11-05)

The studs are labelled A and B here. Lead resistance was not recorded.

| Pair | Resistance |
|---|---|
| A–B | 32 Ω |
| A–case | 32 Ω |
| B–case | 64 Ω |

### Internal network (inferred)

B–case = A–B + A–case (64 = 32 + 32). Only one network fits these numbers: two 32 Ω windings in series, with stud A at the joint.

```
 B ──[ coil 1, 32 Ω ]── A ──[ coil 2, 32 Ω ]── case
```

So this is a **two-coil magnetic ("balancing coil") gauge**, not a thermal one. A thermal heater would float between the studs and read open (OL) to the case.

Likely wiring in the car, to be confirmed on the bench:
- **B:** feed, from the ignition
- **A:** sender wire, to the tank unit
- **case:** ground

```
 B (feed)              A (sender stud)
   │                   │
   └──[ coil 1, 32 Ω ]─┤
                       ├──[ coil 2, 32 Ω ]──┐
                       │                    │
                       └──[ sender, Rs ]────┤
                                            │
                                     case / ground
```

### How it works (inferred)

- The two coils sit at an angle to each other. A soft-iron piece on the needle shaft lines up with their combined field, the vector sum of the two.
- Coil 1 is in series and carries all the current. At stud A, the current splits between coil 2 and the tank sender, which are in parallel.
- Total resistance from B to ground: R = 32 Ω + (32 Ω ∥ Rs).
- **Lower sender resistance:** coil 2 gets less current. The total resistance also drops, so coil 1 gets *more*. Both changes swing the needle toward coil 1.
- **Sender open:** both coils carry the same current, so their fields are equal. This is one end of the needle's travel, not half a tank. (It assumes the two coils have the same number of turns. Their equal resistance suggests that but doesn't prove it.)
- The needle follows the ratio of the two coil currents, not the total, so it should barely move with supply voltage. To be tested at 6.3 V and 7.2 V.
- With the power off there's no field, so the needle sits wherever its spring, counterweight or friction leaves it, whatever the fuel level.
- This is the same principle as a modern air-core gauge. The coils could be driven directly from two PWM channels if the original gauge is ever reused.

### Expected current (calculated)

| Sender | Total R | Coil 1 at 6 V | Coil 2 at 6 V |
|---|---|---|---|
| Open (A unconnected) | 64 Ω | 94 mA | 94 mA |
| 32 Ω | 48 Ω | 125 mA | 63 mA |
| 0 Ω (A shorted to case) | 32 Ω | 188 mA | 0 mA |

The maximum draw is about 0.2 A (0.20 A at 6.3 V). A 0.3 A supply current limit covers it.

### Open items

- Which end does a low sender resistance give, E or F? First powered test: 6.3 V from B to case, with A unconnected and then with A shorted to case.
- The sender resistance at E, ½ and F. The tank unit is still in the car.
- Markings, unpowered rest position, tilt test.
- Polarity sensitivity: reverse the feed once at low current to check for a permanent magnet.
- The bench supply's maximum current and current-limit option.

## Speedometer / odometer

Current plan (owner, 2026-11-06, not final): keep the original head, spun by a motor behind the dash.

### Identification and layout (measured, 2026-11-06)

- **Maker:** stamped "AC Spark Plug Co., Flint, Mich., Made in U.S.A." on the back of the can. A number stamped above "MADE IN U.S.A." is only partly legible; not yet recorded.
- **Odometer:** 71,313 miles, read after the drill test below. **Trip meter:** reset to 0 on 2026-11-06.
- **Input:** a threaded boss pointing straight back from near the centre of the can, with a brass bushing at its tip. The original cable's nut screws onto the outside of this boss; the cable runs in a metal outer sleeve.
- **Trip reset:** knurled, spring-loaded knob on the back of the head, lower left seen from the back (lower right seen from the front). From the photos, it sticks out rearward about as far as the input boss.
- **Space:** about 28 mm (owner). What it was measured between is not confirmed.

### Input rotation (measured, 2026-11-06)

- **Forward:** counterclockwise seen from the back (looking into the input), which is clockwise seen from the front. Confirmed: the needle lifted off 0 when the input was spun this way.
- Turn the input forward only. The odometer may have a one-way ratchet.
- With a drill in the input, forward is the drill's **reverse** setting (owner confirmed, 2026-11-06). Check the selector before every run.

### Drill spin test (measured, 2026-11-06)

- Drill: DeWalt 20 V brushless, 4 Ah battery, speed 2 (high), clutch setting 15. Model number not recorded.
- Bit: T25 Torx in the input socket. The owner measured the bit at 5 mm across.
- Result: the needle reached 120 MPH (full scale). The clutch did not slip. Trigger position not known.
- Odometer and trip readings before and after: not recorded.

### What the drill test shows (inferred)

- **Speed bound:** the drill's top speed in speed 2 is the most the input needed for 120 MPH; less trigger only means fewer rpm. DeWalt 20 V two-speed drills are rated roughly 1,650–2,000 rpm in speed 2 (not yet checked against this drill's model). So 120 MPH needs at most about 2,000 rpm at the input, which means the needle is calibrated for at most about 1,000 turns per mile (60 × rpm ÷ MPH).
- This bounds the needle only. The odometer's own ratio still needs the turns-per-mile count.
- **No torque figure:** a drill clutch slips far above the input torque that matters here (tens of mNm).
- **How the bit engaged:** not known. A T25 is about 4.4 mm across its points, too big for the 2.65 mm square measured on the original cable (below).
- Every run adds distance to the original odometer and trip meter: about 2 miles per minute at 120 MPH.

### Original cable tip (measured, 2026-11-06)

- Square tip of the original speedometer cable core: about 2.65 mm across the flats. Measured with gunk on it, so the clean size is 2.65 mm or slightly less.
- Which end was measured (head end or gearbox end): not confirmed.
- **Inferred:** this matches the modern US standard square tip, 2.64 mm (Auto Meter cable spec). If the head end is the same size, a standard square fits the head input.

### Open items

- Turns per mile: count the input turns for one tenth on the trip meter, then multiply by 10. Do it at least twice.
- Drill model number, to pin down the rpm bound above.
- Input torque: tape a ruler, balanced at its midpoint, to the T25 bit in the input; add coins 100 mm out until the input starts to turn forward. Grams at 100 mm ≈ mNm. Repeat during an odometer drum rollover and once cold.
- Head diameter and depth, for fitting it inside the message ring.
- Square drive: clean the cable tip and re-measure across the flats at both ends, plus the length of the square part. Confirm which end goes in the head, and how the T25 bit engaged the input.
- Cable-nut thread: outside diameter and pitch of the thread on the input boss (calipers across 10 threads ÷ 10).
- What the 28 mm space was measured between.
- The stamped number above "MADE IN U.S.A.", and any small numbers printed on the dial face (part or calibration number).
- Needle reading vs input rpm (drill test), after turns per mile is known.
