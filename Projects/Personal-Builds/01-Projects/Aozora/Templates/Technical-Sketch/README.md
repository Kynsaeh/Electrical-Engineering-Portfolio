# Technical Sketch Template

The branded sheet for concept work: the stage where ideas are drawn loosely and shown to
engineering before anything is dimensioned. Every new concept starts on one of these.

## Files

Four sheets: two sizes, each with both title-block notices, as PDF, PNG and SVG.

| File | Use |
|---|---|
| `*_A3-420x297_*.pdf` | Print on A3. The everyday sketch sheet |
| `*_A1-841x594_*.pdf` | A1 for full-vehicle layouts: whole-car harness routing, HV and LV runs, big cars |
| `*_Confidential.*` | The confidential notice. Client work and anything that goes to a shop or supplier |
| `*_Open-Notice.*` | The open notice: free to distribute in whole, no rights reserved, no warranty. Reference and teaching sheets |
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
  - Bottom, the title block. It opens with the notice: CONFIDENTIAL as a gold heading, then the
    statement in osifont wrapped to the strip (see Notice below). Under it the fields. PROJECT /
    TITLE, CLIENT and the DRAWN, CHECKED and APPROVED rows (each with a DATE cell beside it) are
    tall cells with the gold label at the top left, the value centred under it and room to write by
    hand. DWG NO. (pre-filled `AZR-`, the rest written after it), DATE and REV (A), SIZE (A3 or A1)
    and SCALE (NTS), SHEET (1 OF 1) and UNITS (mm) are one-line rows, label at the left and value
    at the right, both at the label size. The paired rows and the approvals share one vertical
    split, a little right of centre so a date fits beside its label. Then the seal: the Aozora
    mark alone, centred, at full ink.
- Nothing under the border. The margins carry only the centring marks.
- **Lettering** is Bahnschrift, the same DIN-style face as ENGINEERING in the logo, so the
  whole strip reads as one voice. Two sizes only in the title block, the two smallest ISO 3098
  steps: 1.8 mm for labels and for the values in the one-line rows, 2.5 mm for the values in the
  tall cells, all regular weight, so nothing needs squinting at. A filled value too long for its
  cell steps down towards 1.8 mm instead of running over the rule. It ships with Windows 10 and 11, so the SVG masters open with
  the right font on any Windows PC. The document band (TECHNICAL SKETCH · NOT FOR MANUFACTURE) and the
  notice are set in osifont, the ISO 3098 drafting face (`Brand/Fonts/osifont.ttf`), so the
  sheet's own notes read differently from the fields.

## Notice

Every sketch carries the confidential notice at the head of the title block:

> **CONFIDENTIAL.** This document and the data disclosed herein or herewith are the property of
> Aozora and are confidential. They may not be copied, disclosed or used for manufacture, in
> whole or in part, without the written permission of Aozora. All rights reserved.

A second, open notice exists for reference sheets that are meant to be passed around (wire
tables, colour codes, teaching sheets). It gives up what the other reserves:

> **NOTICE.** This document and the data disclosed herein or herewith are the property of
> Aozora and may be freely distributed in whole. No rights are reserved and no warranty,
> express or implied, is given.

The blank templates come in both versions, named `_Confidential` and `_Open-Notice`. A filled
sheet from code gets the confidential notice unless it passes `notice=sk.NOTICE_OPEN`. Both texts
live in `Brand/Tools/make_sketch_sheet.py` and in the Brand Kit, section 5.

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
drawn straight onto the sheet instead of by hand. Import `Brand/Tools/make_sketch_sheet.py`,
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
| `AZR-BMOON-TS-001` (3 sheets) | `Wingho-Concordia-II-Black-Moon-EV-Conversion/Dash-Design/Tools/make_dash_sketches.py` | Draws the AEM CD-7 dash design from its pixel geometry |
| `AZR-BUICK-TS-001` (2 sheets) | `1937-Buick-Special-EV-Conversion/01-Dash/Docs/make_gear_indicator_sheets.py` | Lifts an existing drawing (`gear-indicator-options.svg`) onto the sheet and sets its scope text as sheet 2 |
| `AZR-BUICK-TS-003` (1 sheet) | `1937-Buick-Special-EV-Conversion/01-Dash/Mechanical/Faceplate/make_faceplate_sheet.py` | Draws a generator's layers (`gen_faceplate.py`) at 1:1 with clipped, enlarged details boxed and lettered on the main view |

Regenerate the blank templates with `python Brand/Tools/make_sketch_sheet.py .` from the
Aozora folder, then print the HTML wrappers to PDF (see the Brand Kit, section 6) and delete
the wrappers.
