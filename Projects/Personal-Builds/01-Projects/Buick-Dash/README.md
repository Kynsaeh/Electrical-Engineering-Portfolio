# Buick Dash

A custom dash board (ESP32 reading road speed from CAN) that drives the Buick's original AC
instruments. The first subsystem on paper is the **speedometer drive**: a small stepper motor
mounted on the original speedometer head's input boss, in place of the cable.

**Status:** concept, REV A. Nothing ordered. The gate before ordering is the coin torque test
on the head (about 20 g or less at 100 mm).

## Documents

| Document | Covers |
|---|---|
| [Speedometer Drive Recommendation](Docs/Speedometer-Drive-Recommendation.md) | Draft of 6 Nov 2026: Nanotec SC2818M1504-A NEMA 11 stepper driven by a TMC2209 on the dash board; parts and prices, torque and speed check, calibration, control, mounting and coupling, alternatives, open items, sources |

## Sketch set (Aozora Technical Sketch, ISO A3)

| Drawing | Title | Shows |
|---|---|---|
| `AZR-BUICK-TS-001` | Speedo drive · Concept | Side view of the drive train (motor, shaft adapter, core stub, square tip, bracket, input boss, trip-knob clearance) with the known dimensions, the control block diagram, firmware behaviour, calibration, TMC2209 support parts, driver settings, bench setup and the ordering gate |
| `AZR-BUICK-TS-002` | Speedo drive · Options | Options A–D trade table, torque and speed check, coin-test gate, parts list with prices and price status, open items before ordering |

Each sheet is in [`Sketches/`](Sketches) as PDF (print), PNG (300 dpi) and SVG (master).
CLIENT is written as `Aozora` (own car); change it in `tools/make_speedo_sketches.py` if
this is for someone else.

## Folder

```
├── Docs/       # the recommendation
├── Sketches/   # the two A3 sheets as PDF, PNG and SVG
└── tools/
    └── make_speedo_sketches.py   # draws the sheets on the Aozora Technical Sketch template
```

## Regenerating the sheets

```
python "Projects/Personal-Builds/01-Projects/Buick-Dash/tools/make_speedo_sketches.py"
```

Then print each HTML wrapper to PDF with headless Edge (Aozora Brand Kit, section 6) and delete
the wrappers. Needs Python with `resvg-py`, Bahnschrift (ships with Windows) and the Aozora
`osifont`.

## Not here yet

The recommendation refers to the dash board's PRD (requirement NFR-5, one plug) and to a bench
log, `01-Dash/Docs/Original-Gauges.md`, with the head's measured figures (1,650 rpm for
120 MPH, 28.02 mm knob). Neither is in this repository.
