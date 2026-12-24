# 06 — 2-in-1 DC-DC Converter & Onboard Charger

A single combined unit handling both directions of the vehicle's power conversion:
AC grid input down to the high-voltage (HV) pack (charging), and HV pack down to
12 V (accessory supply). One enclosure, one coolant path, one mounting location —
replacing what would otherwise be two separate boxes.

![Charger unit test-fitted in the front bay](Docs/Charger%20Test%20Fit%20-%20Front%20Bay.jpg)

**Status:** Scoping — vehicle-side measurements in progress. The harness in
[07](../07-Vehicle-Wiring-Harness/TC-Charger-CD-LWK02/notes.md) is drawn around a TC Charger
CD-LWK02 2-in-1 unit, and its enclosure top and bottom plates are modelled in `Mechanical/`
(with a hole-test version of the bottom plate). The
specification table and work stages below are not filled in yet.

---

## Overview

An EV conversion needs two conversions the donor car never had:

- **Onboard charger (OBC)** — rectifies and power-factor-corrects AC from the
  wall or an EVSE (electric vehicle supply equipment) up to the HV pack's charging
  voltage, under battery management system (BMS) supervision.
- **DC-DC converter** — steps the HV pack down to a regulated ~13.8 V to run the
  original 12 V vehicle electrical system and keep the low-voltage (LV) battery
  charged. In an EV this replaces the alternator entirely; without it the car dies
  as soon as the 12 V battery is flat, regardless of HV pack state of charge.

Combining them is standard original equipment manufacturer (OEM) practice (Tesla's
power conversion system, and most modern combined units) and is the approach taken
here. The two functions share a housing, a cooling interface, an HV connection, and
a controller area network (CAN) interface — so integrating one unit rather than two
removes a set of HV joints, a coolant branch, and a mount.

**Relationship to other subsystems:**

| Interface | Subsystem |
|-----------|-----------|
| HV input / charge output, contactor and fuse coordination | [01 — High-Voltage Battery Pack](../01-High-Voltage-Battery-Pack) |
| Coolant loop branch, flow and heat rejection budget | [02 — Thermal Management System](../02-Thermal-Management-System) |
| CAN control, enable/inhibit, charge session state, fault handling | [03 — VCU & Control Electronics](../03-VCU-and-Control-Electronics) |
| Physical mounting, load path into structure | [04 — Powertrain & Subframes](../04-Powertrain-and-Subframes) |

## Design questions to resolve

Recorded here so the reasoning is traceable, not just the outcome.

- **Location.** Front bay is the working assumption — the 997's front compartment
  is freed by the conversion and is close to both the charge port and the 12 V
  battery. Measurements in progress; see [`Docs/measurements.md`](Docs/measurements.md).
- **Cooling.** Liquid-cooled units tie into the [02](../02-Thermal-Management-System)
  loop and add heat load to an already-budgeted circuit. Air-cooled removes that
  coupling but constrains placement to somewhere with real airflow.
- **Charge rate vs. supply.** Available AC service sets the practical ceiling.
  Level 1 (120 V) vs. Level 2 (240 V) changes unit selection, cable gauge, and
  charge-port hardware.
- **DC-DC continuous rating.** Must cover the sustained 12 V load with the
  headroom the conversion adds — the electric water pump and both cooling fans
  from [02](../02-Thermal-Management-System) are new continuous 12 V loads the
  factory car did not have.
- **Isolation and interlock.** High-voltage interlock loop (HVIL) participation,
  isolation monitoring, and how the unit reports faults to the VCU.

## Safety design

*Expanded as the design firms up. Non-negotiables:*

- HV wiring fused and contactor-isolated at the pack; no HV present with the
  vehicle unpowered.
- HVIL loop through the unit's HV connectors.
- Charging inhibited unless the BMS asserts permission; no charge path that
  bypasses pack supervision.
- AC input protected and grounded per the supply it connects to.
- Nothing energized before a continuity and isolation check.

## Specification

*Filled in once a unit is selected — no numbers recorded here until measured or
sourced from a datasheet.*

| Parameter | Value | Source |
|-----------|-------|--------|
| AC input voltage / phase | TBD | — |
| Max charge power | TBD | — |
| HV output range | TBD | — |
| DC-DC output voltage | TBD | — |
| DC-DC continuous / peak current | TBD | — |
| Cooling method | TBD | — |
| Coolant flow requirement | TBD | — |
| Control interface | TBD | — |
| Mass | TBD | — |
| Envelope (L × W × H) | TBD | — |

## Work stages

### Stage 1 — Vehicle-side measurement
- [ ] Candidate mounting bay measured and photographed
- [ ] Clearances, existing structure, and obstructions recorded
- [ ] Charge port location and cable routing scoped
- [ ] Recorded in [`Docs/measurements.md`](Docs/measurements.md)

### Stage 2 — Load and thermal budget
- [ ] Sustained 12 V load tallied across the converted vehicle
- [ ] DC-DC rating selected with headroom
- [ ] Charge rate selected against available AC service
- [ ] Heat rejection added to the [02](../02-Thermal-Management-System) loop budget

### Stage 3 — Unit selection
- [ ] Candidates compared against envelope, rating, cooling, and control interface
- [ ] Unit selected; datasheet filed in `Docs/`
- [ ] Specification table above completed

### Stage 4 — Electrical design
- [ ] HV distribution, fusing, and contactor coordination drawn
- [ ] LV control, enable, and interlock wiring drawn
- [ ] AC input and charge-port wiring drawn
- [ ] Schematics in `Electrical/`

### Stage 5 — Mechanical integration
- [ ] Mounting bracket modelled against measured envelope
- [ ] Coolant routing resolved with [02](../02-Thermal-Management-System)
- [ ] CAD in `Mechanical/`

### Stage 6 — Commissioning
- [ ] Isolation and continuity verified before energizing
- [ ] DC-DC output verified under load
- [ ] Charge session verified end to end under BMS supervision
- [ ] Thermal behaviour measured at sustained load

## Directory layout

```
├── Docs/           # Field measurements, datasheets, photos, calculations
├── Electrical/     # HV, LV control, and AC input schematics
├── Mechanical/     # Charger enclosure and mounting brackets (SolidWorks)
├── Firmware/       # (empty)
├── Manufacturing/  # (empty)
└── Media/          # (empty)
```

## Build log

| Date | Stage | Notes |
|------|-------|-------|
| 2026-08-25 | 1 | Subsystem scoped. On-site at La Casa Hotelworks taking front-bay measurements |
| 2026-12-23 | 5 | STEP exports and the bottom plate's print slice removed (owner): SolidWorks files only |

## Lessons & revisions

*Recorded as the work happens.*
