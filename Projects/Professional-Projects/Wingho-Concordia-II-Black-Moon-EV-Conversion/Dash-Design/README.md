# Black Moon dash design

Concept design for the Black Moon's instrument cluster: the car's original 1986 panel
recreated on an **AEM CD-7 / CD-7L** (7-inch, 178 mm diagonal, 800 × 480) for the electric drivetrain. The
panel keeps its look (matte black face, yellow outlined windows, red-orange legends, amber
segment readouts) but every window now shows what an EV driver needs: speed and gear, power
and regen, state of charge (SOC), high-voltage (HV) ready, and range.

**Status:** concept, REV A, not for manufacture. CHECKED and APPROVED are blank on every
sheet. Nothing has been built in DashDesign yet. Front and back plate CAD, with test-print
slices, is in `Mechanical/`.

## Drawing AZR-BMOON-TS-001 (Aozora Technical Sketch, ISO A3, 3 sheets)

| Sheet | Title | Shows |
|---|---|---|
| 1 OF 3 | Dash · Main EV page | The whole 800 × 480 screen with the five-window strip lit, dimensioned in pixels, with a key to each window |
| 2 OF 3 | Dash · Windows & modes | Each window on its own with its pixel geometry, what it carries, then the MODE window in its five states (RANGE, PACK, CELL, MOTOR, 12V) |
| 3 OF 3 | Dash · States & alarm | Power bar drive / regen / power limit, charge normal / low / charging, HV READY off / on, and the alarm takeover page |

Each sheet is in [`Sketches/`](Sketches) as PDF (print), PNG (300 dpi) and SVG (master), named
`AZR-BMOON-TS-001-<sheet>_<title>_A3`. Numbering follows the Aozora Brand Kit, which keeps the
register of issued drawings.

## Folder

```
├── Sketches/               # the three A3 sheets as PDF, PNG and SVG
├── Design-System/          # the dash design itself
│   ├── README.md           # brand book: the five windows, principles, colour roles, geometry on the canvas, building it in DashDesign
│   ├── tokens.json         # colours, type, spacing, radii, glows, strokes and screen geometry
│   └── Components/         # one folder per window: README.md (rules) and preview.html (SVG rendering)
├── Mechanical/
│   ├── 01-DASH-FRONT-PLATE/      # front plate: SolidWorks part, STEP exports, print slices
│   ├── 02-DASH-BACK-PLATE/       # back plate: SolidWorks parts, STEP exports, print slices
│   ├── DASH-ASSEMBLY.SLDASM      # the two plates assembled
│   └── Assembly.3mf              # print slice of the assembly
└── Tools/
    ├── make_dash_sketches.py     # draws the three sheets on the Aozora Technical Sketch template
    └── black-moon-dash-art.html  # exporter: bakes every lettering and lit layer into PNGs at screen pixels for AEM DashDesign
```

## How the pieces fit

- **Design-System** is the source of truth for geometry and colour. Window outlines, legends,
  segment positions and the MODE-value anchor are pixel coordinates on the 800 × 480 canvas.
- **make_dash_sketches.py** redraws that geometry on the Aozora sheet. Its constants mirror
  `tokens.json` and the component notes; change the design there first, then the script.
- **black-moon-dash-art.html** is for building the real screen. AEM DashDesign cannot load
  custom fonts, so the exporter draws the background and every lit state (speed 0–199, power
  and regen segments, SOC, gear, READY, MODE pips and units) in the real fonts and exports PNG
  image sets at exact screen pixels. Open it in Edge or Chrome on a Windows PC; the earlier
  exported packs (`black-moon-dash-ev-art.zip`, `black-moon-dash-outlines-v2.zip`) are kept
  locally in Downloads, not in the repo, since the exporter regenerates them.

## Regenerating the sheets

```
python "Projects/Professional-Projects/Wingho-Concordia-II-Black-Moon-EV-Conversion/Dash-Design/Tools/make_dash_sketches.py"
```

Then print each HTML wrapper to PDF with headless Edge (Aozora Brand Kit, section 6) and delete
the wrappers. Needs Python with `resvg-py`, plus Bahnschrift and Consolas (both ship with
Windows) and the Aozora `osifont`.

## Origin

Designed in October 2026 as a design-system artifact, then moved into this repo on
2026-11-08 and drawn onto the Aozora sheets. The artifact was deleted afterwards; this folder
is the record.
