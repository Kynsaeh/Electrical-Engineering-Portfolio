# 01-Dash: Original 1937 gauges, characterization log

| | |
|---|---|
| Status | In progress, started 2026-11-05 |
| Purpose | Find out how each original instrument works, as input to the old-vs-new decision. The PRD ([`PRD.md`](PRD.md), v0.4) reuses the original speedometer head and gives the four small gauges new movements. |
| Cluster | Out of the car (2026-11-05) |
| Equipment | Multimeter; bench supply (lowest setting 1 V; has an adjustable current limit (owner, 2026-11-19); maximum current not yet known); DeWalt DCD793 20 V drill |

**Measured** means read on the bench. **Inferred** means worked out from measurements. Neither has been confirmed by a manual or a part number yet. Original dial legends are quoted as printed (°F, psi); all test values are SI.

## Status

| Instrument | Status |
|---|---|
| Gas | Unpowered checks done; powered tests next |
| Water | Not started |
| Oil | Not started |
| Battery (ammeter) | Not started |
| Speedometer / odometer | AC head; forward direction found; spun to 120 MPH (193 km/h) with a drill; odometer and trip meter repaired by the owner and working (2026-12-04); turns per mile and torque next |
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
- The bench supply's maximum current.

## Small-gauge needles (Gas, Water, Oil, Battery)

### Needles (measured in place, not pulled, 2026-11-06)

- Length: about 24 mm. **All four needles are the same length** (owner, 2026-11-06).
- Thickness: about 0.2 mm.
- Width at the hub: 0.5 mm.
- Not magnetic, so brass, nickel silver or aluminium; which one is not known.
- Tip: rounded with a small point, too small to measure with calipers.

## Speedometer / odometer

Current plan (owner, 2026-11-11, decided): keep the original head, turned through a new cable by a bought cable drive box (Dakota Digital ECD-200BT-1). See PRD v0.4, FR-1. The plan on 2026-11-06 was a motor behind the dash.

Odometer and trip meter: repaired by the owner, and both work as normal (2026-12-04). They were broken from 2026-11-06 until then (below). The same cable from the Dakota box turns the needle and both counters, so the counters follow whatever the box turns; the dash board has no part in them (owner, 2026-12-04).

Room behind the cluster in the car: plenty, no issues for a motor behind the head (owner, 2026-11-06; not measured).

### Identification and layout (measured, 2026-11-06)

- **Maker:** stamped "AC Spark Plug Co., Flint, Mich., Made in U.S.A." on the back of the can. A number stamped above "MADE IN U.S.A." is only partly legible; not recorded.
- **Odometer:** 71,313 miles (114,767 km), read after the drill test below. **Trip meter:** reset to 0 on 2026-11-06.
- **Odometer and trip meter: neither worked** (owner, found while experimenting with them, 2026-11-06; **repaired by the owner, both working, 2026-12-04**). The owner's test shows they were **already broken before the car came to the shop**, not damaged by the bench work. **The drums don't move at all** when the input turns (owner, 2026-11-06).
- **Inferred:** 71,313 is where the odometer stopped, so it is probably not the car's true mileage.
- **Inferred (before the repair):** the input still turned while the drums stayed still, so the drive between the input and the drums was broken or disengaged somewhere. With the counters repaired, the drums load the input again, so the torque test now measures the needle and both counters together. What the fault was isn't recorded.
- **Input:** a threaded boss pointing straight back from near the centre of the can, with a brass bushing at its tip. The original cable's nut screws onto the outside of this boss; the cable runs in a metal outer sleeve.
- **Trip reset:** knurled, spring-loaded knob on the back of the head, lower left seen from the back (lower right seen from the front). It sticks out **28.02 mm** rearward from the can's back face to the end of the knob (calipers, 2026-11-06). From the photos, the input boss sticks out about as far; boss length not measured.
- **Dial (read from the owner's photo, 2026-11-06):** the head has its own olive dial plate, separate from the glass, carrying the speed dots, BRIGHT LIGHTS and both odometer windows. Printed "MILES" at lower left and **1562867** at lower right.
- **Behind the dial (owner's photos with the dial off, 2026-11-06):** the bright-lights lamp tube at the top, the movement in the upper centre, and the total (5 drums) and trip (4 drums) counters below it with a steel bracket across between them. Drums are cream with black digits; the trip meter's tenths drum is dark with a light digit.

### Input rotation (measured, 2026-11-06)

- **Forward:** counterclockwise seen from the back (looking into the input), which is clockwise seen from the front. Confirmed: the needle lifted off 0 when the input was spun this way.
- Turn the input forward only. The odometer may have a one-way ratchet.
- With a drill in the input, forward is the drill's **reverse** setting (owner confirmed, 2026-11-06). Check the selector before every run.

### Drill spin test (measured, 2026-11-06)

- Drill: DeWalt **DCD793** Type 1, 20 V brushless, 4 Ah battery, speed 2 (high), clutch setting 15. Label rating: no-load 0–450 rpm (speed 1) and 0–1,650 rpm (speed 2) (read from the drill's label, owner photo, 2026-11-06).
- Bit: T25 Torx, jammed into the boss and only partway in; not a proper fit (owner, 2026-11-06). The owner measured the bit at 5 mm across.
- Result: the needle reached 120 MPH (193 km/h, full scale). The clutch did not slip. Trigger position not known.
- Odometer and trip readings before and after: not recorded.

### What the drill test shows (inferred)

- **Speed bound:** the drill's top speed in speed 2 is the most the input needed for 120 MPH (193 km/h); less trigger only means fewer rpm. This drill is rated 1,650 rpm no-load in speed 2. So 120 MPH needs at most about 1,650 rpm at the input, which means the needle is calibrated for at most about 825 turns per mile (60 × rpm ÷ MPH), about 513 turns per km. The trigger position wasn't known, so the real figures may be lower.
- This bounds the needle only. The odometer's own ratio still needs the turns-per-mile count.
- **No torque figure:** a drill clutch slips far above the input torque that matters here (tens of mNm).
- **How the bit engaged:** jammed into the boss (owner, see above). A T25 is about 4.4 mm across its points, too big to seat in the 2.65 mm square measured on the original cable (below), so it drove the input by wedging near the entrance (inferred).
- The odometer and trip meter gain about 2 miles (3.2 km) per minute at 120 MPH (193 km/h). Both have worked since the owner's repair (2026-12-04).

### Original cable tip (measured, 2026-11-06)

- Square tip of the original speedometer cable core: about 2.65 mm across the flats. Measured with gunk on it, so the clean size is 2.65 mm or slightly less.
- Measured at the head end, the end that goes into the speedometer (owner, 2026-11-06).
- **Inferred:** this matches the modern US standard square tip, 2.64 mm (Auto Meter cable spec), so a standard square should fit the head input. To be confirmed by a clean re-measure.

### Open items

- Turns per mile: count the input turns for one tenth on the trip meter, then multiply by 10. Do it at least twice. Unblocked: the trip meter has worked since 2026-12-04.
- Input torque: tape a ruler, balanced at its midpoint, to the T25 bit in the input; add coins 100 mm out until the input starts to turn forward. Grams at 100 mm ≈ mNm. Repeat once cold. The counters are repaired (2026-12-04), so the drums are part of the load; test with them engaged, as they run in the car.
- Head diameter and depth, for the fit in the cluster housing (PRD NFR-4). First asked for the message ring, which was removed on 2026-11-06.
- Square drive: clean the head end of the cable tip and re-measure across the flats, plus the length of the square part.
- Cable-nut thread: outside diameter and pitch of the thread on the input boss (calipers across 10 threads ÷ 10).
- Needle reading vs input rpm (drill test), after turns per mile is known.
