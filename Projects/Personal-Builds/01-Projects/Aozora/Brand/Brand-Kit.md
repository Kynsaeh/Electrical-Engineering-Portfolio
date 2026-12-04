# Aozora Brand Kit

The visual identity for Aozora, the electrical engineering firm. Every company document
(technical sketches, drawings, reports, boards) is built from this kit. Only the theme,
logo and colours were carried over from the aozora.ai website; everything else here is
specific to the engineering firm.

---

## 1. Name and descriptor

| | |
|---|---|
| **Name** | Aozora (青空, "blue sky") |
| **Descriptor** | ENGINEERING, set in small letterspaced capitals beside or under the wordmark |
| **Spelling** | Always `Aozora`. Never `aoZora`, and not `AOZORA` in running text |

---

## 2. Logo

The mark is the founder's "A": a serif glyph with no crossbar, apex up. The original
file is `Logo/Source/aozora-mark-source.png` (1024 px, white on navy, from the founder's
phone). The vector in the SVGs is the same glyph as the aozora.ai favicon, rotated 180
degrees, so it is exact rather than traced.

Files live in [`Logo/`](Logo). SVG is the master; `Logo/PNG/` holds 600 px and 2400 px
exports for Word, PowerPoint and email.

| File | Use |
|---|---|
| `aozora-lockup-*.svg` | **Primary.** Mark, wordmark, gold bar, ENGINEERING. Title blocks, letterhead, boards |
| `aozora-stacked-*.svg` | Square-ish spaces: covers, slides, social avatars. Mark over wordmark, carries 青空 |
| `aozora-wordmark-*.svg` | Wordmark alone, where the mark is already on the page |
| `aozora-mark-*.svg` | The mark alone. Favicons, stamps, corner marks, watermarks, app icons |
| `aozora-header-*.svg` | Mark and wordmark on one line, gold bar beneath, ENGINEERING beneath. Narrow headers |
| `aozora-header-text-*.svg` | Wordmark, gold bar, ENGINEERING, no mark. Title strips where the mark already sits elsewhere on the sheet |

Each comes in three colourways: `navy` (on white or light paper), `white` (on dark or on
photos), `white-on-navy` (self-contained tile).

**Rules**

- Clear space around the logo: the height of the "A" on all sides.
- Minimum width: lockup 36 mm in print, 180 px on screen. Mark 6 mm.
- Never recolour, stretch, outline, add a drop shadow, or set the wordmark in another font.
- The gold bar stays gold in every colourway.

---

## 3. Colour

Two palettes. **Print** is the default for anything on paper or in a PDF. **Screen** is
the dark theme carried over from the website, for slides, dashboards and the web.

### Print palette (white paper)

| Token | Hex | Role |
|---|---|---|
| `navy` | `#0a1628` | Ink. Text, logo, border lines, title-block rules |
| `ink-2` | `#5a6b84` | Secondary text, the notice and other sheet notes, fixed values such as NTS |
| `gold` | `#c4a882` | Accent rule under headings and along the top of the title block. Never small text |
| `gold-deep` | `#8c7150` | Field labels in title blocks (a gold that still passes 4.5:1 at small sizes) |
| `electric` | `#2d6fd6` | Callouts, dimension leaders, links, "selected" highlights |
| `grid` | `#b9c8dd` | Dot grids, ruled lines, hairline dividers |
| `paper` | `#ffffff` | Background |

### Screen palette (dark theme)

| Token | Hex | Role |
|---|---|---|
| `black` / `deep` / `navy` | `#000000` / `#050c1a` / `#0a1628` | Backgrounds: base, surface, hover |
| `white` | `#f0f6ff` | Primary text and logo |
| `electric` / `ice` / `chrome` / `glow` | `#2d6fd6` / `#6aaeee` / `#a8c8f0` / `#b8d8ff` | Blue accent ramp, deep to bright |
| `warm` (gold) | `#c4a882` | Emphasis, dividers, eyebrows |
| `muted` | `rgba(168,200,240,0.45)` | Secondary text |
| `success` / `error` | `#70e0a0` / `#f08080` | Status |

Contrast on white: `navy` 17.4:1, `ink-2` 5.6:1, `gold-deep` 4.9:1, `electric` 5.0:1.
`gold` on white is 2.1:1, so it is a rule colour only.

---

## 4. Type

| Role | Font | Why |
|---|---|---|
| Wordmark | **DM Serif Display** Regular | The brand face. Logo only, already converted to outlines in the SVGs |
| Title blocks, drawing lettering, headings and body in reports | **Bahnschrift** | Built into Windows 10/11, DIN-style, the same face as ENGINEERING in the logo. Light for labels, SemiBold for headings |
| Sheet notes: document band and notice | **osifont** (`Fonts/osifont.ttf`) | Free ISO 3098 drafting typeface. Marks text that belongs to the sheet rather than to the fields |
| Numbers, part numbers, code | **Consolas** | Fixed-width digits that line up in tables |
| Japanese | **Zen Kaku Gothic New** | For 青空 in the stacked lockup |

Title-block lettering uses two sizes, the two smallest ISO 3098 steps: labels in Bahnschrift at
1.8 mm cap height, UPPERCASE, `gold-deep`; values at 2.5 mm in tall cells and 1.8 mm in one-line rows, in `navy` (or `ink-2` for pre-filled
defaults such as NTS and mm), written by hand or typed. Tall cells (title, client, approvals) have the gold label at the top
left and the value centred under it, with room to write by hand; the short fixed-format fields (drawing
number, date and rev, size and scale, sheet and units) are one-line rows, label at the left and value at
the right, both at the label size; the paired rows and the approvals share one vertical split a little right
of centre. The block reads at arm's length. A filled value too long for its cell steps down
towards 1.8 mm rather than overrunning. Regular weight throughout, no bold: Bahnschrift's
weights are a variable-font axis the PNG renderer cannot select, so bold would differ between PDF and PNG.
The notice text is osifont at 1.8 mm on A1 and 1.6 mm on A3; the document band is 2.5 mm over 1.8 mm.

---

## 5. Document system

Aozora is metric. Sheets follow **ISO 5457**: **A3 (420 × 297 mm)** is the standard drawing
and sketch sheet, **A1 (841 × 594 mm)** is for full-vehicle layouts and big cars. Only those
two for now; **A2** and **A5** are candidates if a middle or pocket size proves useful. Borders: equal 7 mm margins all round so the border is centred on the sheet (ISO 5457's
20 mm filing margin is deliberately not used), centring marks on all four edges from the
paper edge to the border. Title blocks follow **ISO 7200** fields. Dimensions in millimetres, no unit
written on the numbers, third-angle projection unless the drawing says otherwise.

**Title strip.** Every sheet carries a full-height strip down the right-hand edge (50 mm on
A3, 60 mm on A1). Top: the wordmark, the gold bar, ENGINEERING, then the document type. Middle:
open. Bottom: the notice, then PROJECT / TITLE, CLIENT, DATE, DWG NO., REV and SIZE, SCALE and SHEET, UNITS,
then DRAWN, CHECKED and APPROVED with name and date, and the seal: the mark alone, centred, at full ink, closing the strip. Drawings will add material, finish,
tolerance and projection cells above the approvals. Nothing is printed under the border.

**Notices.** The title block opens with one of two notices, set as a gold heading over osifont
text. Confidential is the default and goes on every sketch and drawing. Open is for reference
sheets meant to be passed around (wire tables, colour codes, teaching sheets); it gives up what
the other reserves and adds the warranty disclaimer that strangers using the sheet need.

| Heading | Text | Use |
|---|---|---|
| CONFIDENTIAL | This document and the data disclosed herein or herewith are the property of Aozora and are confidential. They may not be copied, disclosed or used for manufacture, in whole or in part, without the written permission of Aozora. All rights reserved. | Every sketch and drawing (default) |
| NOTICE | This document and the data disclosed herein or herewith are the property of Aozora and may be freely distributed in whole. No rights are reserved and no warranty, express or implied, is given. | Reference sheets for distribution |

The Technical Sketch template ships in both versions, `_Confidential` and `_Open-Notice`, at both
sizes. Both texts live in `Tools/make_sketch_sheet.py` (`NOTICE_CONFIDENTIAL`, `NOTICE_OPEN`); a filled
sheet picks the open one with `sheet(..., notice=sk.NOTICE_OPEN)`.

Numbering:

```
AZR-<PROJECT>-<TYPE>-<NNN>   e.g. AZR-BMOON-TS-004   (Black Moon, Technical Sketch no. 4)
```

One number per concept or document. A concept that runs to several sheets keeps one number
and uses `SHEET n OF m`; the files carry the sheet after the number
(`AZR-BUICK-TS-001-2_Gear-Indicator-Options-Scope_A3.pdf`). The sheets live in the project,
beside their source files, with the script that draws them.

| Type code | Document | Template |
|---|---|---|
| `TS` | Technical Sketch (concept, not for manufacture) | [`../Templates/Technical-Sketch/`](../Templates/Technical-Sketch) |
| `OB` | Option Board and trade study | planned |
| `DW` | Engineering drawing (ISO 5457 sheet, ISO 7200 title block) | planned |
| `UI` | Screen / HMI specification | planned |
| `RP` | Report, memo, capability statement | planned |

Revisions: letters before release (A, B, C), numbers after release (1, 2, 3).

**Register of issued drawings.** Add a row when a number is issued; never reuse a number.
Project codes so far: `BMOON` (Wingho Concordia II "Black Moon"), `BUICK` (1937 Buick Special).

| Drawing | Sheets | Rev | Date | Title | Where (under `Projects/Professional-Projects/`) |
|---|---|---|---|---|---|
| `AZR-BMOON-TS-001` | 3 | A | 2026-11-08 | Dash: main EV page; windows and MODE selections; lit states and alarm page | `Wingho-Concordia-II-Black-Moon-EV-Conversion/Dash-Design/Sketches/` |
| `AZR-BUICK-TS-001` | 2 | A | 2026-11-08 | Gear indicator options: the five options; what each entails (first issued 2026-11-06 on a generic sheet) | `1937-Buick-Special-EV-Conversion/01-Dash/Docs/` |
| `AZR-BUICK-TS-002` | 2 | A | 2026-11-08 | Speedometer drive: stepper on the head; trade study, gate and parts. Superseded 2026-11-11 (a bought cable drive box turns the head instead). **Withdrawn 2026-12-03:** files deleted at the owner's request, in git history up to commit `5ba5a96`; the number is not reused | (deleted) |
| `AZR-BUICK-TS-003` | 1 | B | 2026-12-04 | Dash face as chosen: faceplate v10 at full size in an indicative cluster case, with the green turn arrows beside Charge and Battery °C; details of the four small gauges and a turn arrow. Rev A (2026-12-03) drew faceplate v9; rev B turns the gear scale over, P R N D from the top | `1937-Buick-Special-EV-Conversion/01-Dash/Mechanical/Faceplate/` |

---

## 6. Regenerating the files

The logos and sheets are generated, not hand-drawn, so a colour or wording change is one
edit and a rerun. Scripts in [`Tools/`](Tools) need Python with `fonttools` and
`resvg-py`. Run from the Aozora folder:

```
python Brand/Tools/make_logo.py Brand/Logo
python Brand/Tools/make_sketch_sheet.py .
```

PDFs are printed from the generated HTML wrappers with headless Edge:

```
msedge --headless=new --no-pdf-header-footer --print-to-pdf=<out.pdf> file:///<sheet.html>
```

Fonts needed on the PC: DM Serif Display and Zen Kaku Gothic New (user fonts),
Bahnschrift (ships with Windows).
