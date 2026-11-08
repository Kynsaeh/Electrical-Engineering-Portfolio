# Technical Sketch Template

The branded sheet for concept work: the stage where ideas are drawn loosely and shown to
engineering before anything is dimensioned. Every new concept starts on one of these.

## Files

| File | Use |
|---|---|
| `*_A3-420x297.pdf` | Print on A3. The everyday sketch sheet |
| `*_A1-841x594.pdf` | A1 for full-vehicle layouts: whole-car harness routing, HV and LV runs, big cars |
| `*.png` | Import as a page template in Concepts, Procreate, OneNote or GoodNotes (A3 at 300 dpi, A1 at 150 dpi) |
| `*.svg` | Master. Open in Illustrator, Inkscape or Figma to sketch digitally or to edit the sheet |

## Layout

- **Sketch field** on the left, plain white. Border with equal 7 mm margins all round, so the
  drawing area is centred on the sheet, with centring marks on all four edges running from the paper edge to
  the border. (A 5 mm dot
  grid is one switch away in the generator if it is ever wanted.)
- **Title strip** down the right-hand edge (50 mm on A3, 60 mm on A1):
  - Top: the Aozora wordmark, the gold bar, then ENGINEERING (no mark); below it the
    document type, TECHNICAL SKETCH · NOT FOR MANUFACTURE.
  - Middle: open. Use it for notes, callouts or a key, or leave it empty.
  - Bottom, the title-block fields, sized by how much they hold: PROJECT / TITLE (largest),
    CLIENT, DWG NO. (pre-filled `AZR-`), then slim paired rows for DATE and REV (A), SIZE
    (A3 or A1) and SCALE (NTS), SHEET (1 OF 1) and UNITS (mm), then DRAWN, CHECKED and
    APPROVED, each with NAME and DATE, and finally the seal: the Aozora mark alone, centred, at
    full ink.
- Under the border at the right: "Property of Aozora. Concept sketch for internal review."
  Nothing in the bottom-left margin.
- **Lettering** is Bahnschrift, the same DIN-style face as ENGINEERING in the logo, so the
  whole strip reads as one voice. It ships with Windows 10 and 11, so the SVG masters open with
  the right font on any Windows PC. The document band (TECHNICAL SKETCH · NOT FOR MANUFACTURE) and the
  small property line under the border are set in osifont, the ISO 3098 drafting face
  (`Brand/fonts/osifont.ttf`), so the sheet's own notes read differently from the fields.

## Filling it in

| Field | Write |
|---|---|
| DWG NO. | `AZR-<PROJECT>-TS-<NNN>`, e.g. `AZR-BMOON-TS-004` |
| REV | A for the first issue; bump the letter when you redraw the same idea |
| CLIENT | The shop or owner. Your own cars: `Aozora` |
| SCALE | Leave NTS (not to scale). Sketches are never scaled |
| UNITS | Pre-filled `mm`. Any size you jot on the sketch is in millimetres |
| SHEET | Change `1 OF 1` when a concept runs to several sheets |

## Sheet sizes

A3 and A1 only for now. A2 (594 × 420 mm) and A5 (210 × 148 mm) are candidates: A2 if A1
turns out too big for most cars, A5 for pocket-notebook sketches. The generator already knows
their strip widths, so adding one is a single line in the size list.

When a concept is ticked **Selected**, it moves to an engineering drawing (`DW`) with a
real title block and dimensions. The sketch stays in the project folder as the record of
where the idea came from.

## Filled sheets from code

A concept that already exists as geometry (a screen layout, a mechanism, a trade table) can be
drawn straight onto the sheet instead of by hand. Import `Brand/tools/make_sketch_sheet.py`,
draw the content in sheet millimetres (the A3 sketch field is x 7–363, y 7–290) and call
`sheet(420, 297, False, "A3", body, fields)` with the title-block values (project, title,
client, drawing number, date, rev, sheet, drawn), then `render()` for the SVG, PNG and print
wrapper. The module carries the drafting toolkit for the field: `note`, `notes`, `balloon`,
`leader`, `dim_h`, `dim_v`, `heading` and `table`, all in osifont so the notes read as drafting
lettering next to the Bahnschrift fields.

One drawing number per concept; a concept that runs to several sheets uses `SHEET n OF m`,
and the file names carry the sheet after the number (`AZR-BUICK-TS-001-2_...`). The sheets
and their script live beside the source files in the project, and the Brand Kit's register
lists every issued number.

Worked examples, all in `Projects/Professional-Projects/`:

| Drawing | Script | What it does |
|---|---|---|
| `AZR-BMOON-TS-001` (3 sheets) | `Wingho-Concordia-II-Black-Moon-EV-Conversion/Dash-Design/tools/make_dash_sketches.py` | Draws the AEM CD-7 dash design from its pixel geometry |
| `AZR-BUICK-TS-001` (2 sheets) | `1937-Buick-Special-EV-Conversion/01-Dash/Docs/make_gear_indicator_sheets.py` | Lifts an existing drawing (`gear-indicator-options.svg`) onto the sheet and sets its scope text as sheet 2 |
| `AZR-BUICK-TS-002` (2 sheets) | `1937-Buick-Special-EV-Conversion/01-Dash/Electrical/make_speedometer_drive_sheets.py` | Draws a mechanism side view, a block diagram and trade-study tables |

Regenerate the blank templates with `python Brand/tools/make_sketch_sheet.py .` from the
Aozora folder, then print the HTML wrappers to PDF (see the Brand Kit, section 6) and delete
the wrappers.
