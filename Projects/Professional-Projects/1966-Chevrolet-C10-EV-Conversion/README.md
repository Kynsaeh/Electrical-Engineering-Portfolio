# 1966 Chevrolet C10 Pickup — EV Conversion

Electric conversion of a 1966 Chevrolet C10 pickup truck.

**Status:** Scoping the electrical integration with the Tesla donor: LED lighting and power mirrors, each with its own handoff in [`Docs/Handoffs/`](Docs/Handoffs/). The bed mounting bracket and cowl vent CAD files are in `Mechanical/`.

---

## Donor vehicle

A Tesla Model Y, model year 2023, built at Fremont in late 2022. The Tesla was cut in
half and every electronic module kept, including its body controllers and the headlamp
ECUs; the C10 body goes over it.

| VIN position | Code | Meaning |
|--------------|------|---------|
| 1–3 | 7SA | Tesla, Inc. |
| 4 | Y | Model Y |
| 7 | E | Electric |
| 9 | 2 | Check digit (verified) |
| 10 | P | Model year 2023 |
| 11 | F | Fremont plant |

What that fixes for the electrical work:

- **Low-voltage system:** lithium low-voltage battery, so the bus sits near 16 V rather than 12 V (about 15.5 V resting, about 16 V awake; measure before sizing anything). Any lamp or module carried over from the C10 has to live with that.
- **Headlamp control:** each Tesla headlamp carries its own ECU, Tesla part `P1532925-09-E` ("ASY, GLOBAL HEADLAMP ECU"), on a LIN line from the front body controller (VCFRONT).
- **Wiring reference:** Tesla's Model Y SOP3 (2021–2024) electrical reference covers this car.
- **Lighting state on CAN:** VCFRONT, VCLEFT and VCRIGHT broadcast lamp status on the Vehicle CAN bus as IDs `0x3F5`, `0x3E2` and `0x3E3`, decoded in [`Library/CAN-Messages/Tesla/Body-Controllers/`](../../../Library/CAN-Messages/Tesla/Body-Controllers/).

---

## Directory layout

```
├── Docs/
│   └── Handoffs/
│       ├── Lighting/
│       └── Power-Mirrors/
├── Electrical/
├── Firmware/
├── Manufacturing/
├── Mechanical/
│   ├── Bed-Mounting-Brackets/
│   │   └── Complication-Bracket-Dimensions/
│   └── Cowel-Vents/
│       ├── Cowel-Front-3D-Scans/
│       ├── Cowel-Front-Solidwork-Files/
│       ├── Cowel-Top-3D-Scans/
│       └── Cowel-Top-Solidwork-Files/
└── Media/
```

The project uses the repository's standard folders. `Mechanical/` holds the bed mounting bracket and cowl vent CAD, with the original file names kept. `Docs/Handoffs/` holds session notes, one folder per workstream; the newest file in each folder is current.

## Build log

| Date | Notes |
|------|-------|
| 2026-11-26 | Project folder set up, bed mounting bracket and cowl vent files added |
| 2026-11-26 | Refreshed: cowl top vent model added (`Cowel-Top-Vents.SLDPRT`, STEP export and print slice of the mid section) |
| 2026-12-16 | Donor vehicle recorded: 2023 Model Y (Fremont), VIN decoded, 16 V low-voltage system, headlamp ECU part number |
| 2026-12-17 | Handoffs added for LED lighting integration and power mirror integration |
