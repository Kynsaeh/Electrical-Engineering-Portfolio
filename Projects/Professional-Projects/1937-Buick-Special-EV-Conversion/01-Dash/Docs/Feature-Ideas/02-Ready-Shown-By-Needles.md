# Idea 2: Ready to drive, shown by the needles

| | |
|---|---|
| Status | Proposed 2026-12-04, for the owner. Not in the PRD |
| Touches | PRD FR-27, FR-24, FR-34 (READY not shown) |
| Hardware | None. Firmware only |

## The idea

At key-on the board homes the small-gauge needles (FR-27) and holds them at rest. They rise
to their readings only once the VCU+ reports the car live. An original dash comes alive at
key-on; this one comes alive when the car can actually drive. Nothing new appears on the face.

## Why

An EV makes no sound with the key on. The owner dropped a READY light (FR-34, 2026-11-17),
so today the driver has no sign that the car is live. Modern EVs all show one. The needles
rising is that sign, in the original's own language.

## How it would work

- **Signal:** Dynam message 102 `VCU_state`, signal `VCU_vehicleState`: 0 unknown, 1 off,
  2 running, 3 driving, 4 charging (DBC). The dash already reads message 102 for the gear.
  "Live" would be running or driving. A fallback is message 300 `BMS_precharge` = 2 (done).
- **Which needles:** Charge, Motor °C and Battery °C wait. The gear needle already shows P
  and follows the gear as now (FR-23, FR-24).
- **Rise:** at each gauge's own damping (FR-30), so they come up together like an original
  dash at key-on.
- **Speed:** the speedometer follows its own rules (FR-36) and isn't held.
- **Never live:** if the car isn't live within a set time after key-on, the needles stay at rest
  and the lamp flashes (FR-35), so a car that won't start isn't mistaken for one waiting.

## Conflicts with a decision

FR-27: "Live readings show within 2 s of ignition on." With this idea they show once the car
is live, which may take longer: pre-charge time on the VCU+ isn't documented. No other
decision is affected; there is still no needle sweep (FR-27).

## Open

- Which `VCU_vehicleState` values count as live, checked on a real VCU+.
- How long the VCU+ takes from key-on to running, measured at M5.
- The time after which "never live" flashes the lamp.
