"""1937 Buick Special, 01-Dash: the gear indicator options on the Aozora Technical Sketch sheet (ISO A3).

Drawing AZR-BUICK-TS-001, two sheets:
  sheet 1  The five option panels, their details and the notes, lifted as drawn from
           gear-indicator-options.svg (first issue for customer review, 2026-11-06) and placed on the
           Aozora sheet. The old generic frame, revisions table and title block are dropped; the
           Aozora strip carries the title. The content is scaled to fit the sketch field, so the
           scale captions are reworded and the sheet is NTS.
  sheet 2  What each option is and what it entails, set from gear-indicator-options.docx.

The sheet, strip and fonts come from the Aozora brand kit, which lives in the company's
private Aozora-EE/Aozora-Internal repo, checked out inside this portfolio at
Projects/Personal-Builds/01-Projects/Aozora and git-ignored there; this script imports
Brand/Tools/make_sketch_sheet.py from that folder (override with the AOZORA_DIR environment
variable). Outputs land beside this script.

Run from anywhere:
  python "Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash/Docs/make_gear_indicator_sheets.py"
Then print the HTML wrappers to PDF with headless Edge (see the Aozora Brand Kit, section 6).
"""
import os, re, importlib.util

HERE = os.path.dirname(os.path.abspath(__file__))
PORTFOLIO = os.path.abspath(os.path.join(HERE, "..", "..", "..", "..", ".."))
AOZORA = os.environ.get("AOZORA_DIR", os.path.join(PORTFOLIO, "Projects", "Personal-Builds", "01-Projects", "Aozora"))   # the private brand-kit repo, checked out in the tree and git-ignored
SRC = os.path.join(HERE, "gear-indicator-options.svg")

spec = importlib.util.spec_from_file_location("sketch", os.path.join(AOZORA, "Brand", "Tools", "make_sketch_sheet.py"))
sk = importlib.util.module_from_spec(spec); spec.loader.exec_module(sk)
NAVY, INK2, GOLD_DEEP, LIGHT = sk.NAVY, sk.INK2, sk.GOLD_DEEP, sk.LIGHT
note, notes, heading, wrap = sk.note, sk.notes, sk.heading, sk.wrap

def fields(sheet_no):
    # One drawing number for the proposal; sheet 1 is the drawing, sheet 2 the scope of each option.
    return dict(project="1937 BUICK SPECIAL EV", subproject="01 DASH · INSTRUMENT CLUSTER", title="GEAR INDICATOR OPTIONS",
                dwg="BUICK-TS-001", date="2026-11-08", rev="A", scale="NTS", sheet=f"{sheet_no} OF 2", units="mm",
                drawn="Bradley Lim", drawn_date="2026-11-06")

# ---- sheet 1: the original panels on the Aozora sheet --------------------------------------
def extract_group(svg, gid):
    """The whole <g id="gid"> ... </g> element, nesting respected."""
    start = svg.index(f'<g id="{gid}"'); depth = 0
    for m in re.finditer(r"<g\b|</g>", svg[start:]):
        depth += -1 if m.group(0) == "</g>" else 1
        if depth == 0:
            return svg[start:start + m.end()]
    raise ValueError(gid)

def sheet_1():
    svg = open(SRC, encoding="utf-8").read()
    defs = re.search(r"<defs>.*?</defs>", svg, re.S).group(0)          # the detail clip paths
    body = "".join(extract_group(svg, f"Panel_{i}") for i in range(1, 6)) + extract_group(svg, "Notes")
    body = body.replace("xlink:href", "href")                            # the Aozora sheet declares no xlink namespace
    # The sheet is NTS: reword the scale captions and the print note, point note 8 at sheet 2.
    body = re.sub(r">SCALE 1:2\s+\(RECOMMENDED OPTION\)<", ">RECOMMENDED OPTION<", body)
    body = body.replace(">SCALE 1:2<", ">NOT TO SCALE<").replace(">SCALE 1:1<", ">ENLARGED DETAIL<")
    body = re.sub(r"PRINT ON A3 AT 100\s*%\. DETAILS A, B, C AND E ARE THEN FULL SIZE\.",
                  "NOT TO SCALE. VIEWS ARE ABOUT 0.45 OF FULL SIZE, DETAILS ABOUT 0.9.", body)
    body = body.replace("SCOPE OF EACH OPTION: SEE gear-indicator-options.docx.",
                        "SCOPE OF EACH OPTION: SHEET 2, AND gear-indicator-options.docx.")
    # The 2026-11-06 sheet's content sits at about x 26-404, y 30-281 mm. Fit it to the sketch field.
    s = 0.91; tx = 13 - 26 * s; ty = 30 - 30 * s
    o = [heading("1937 BUICK SPECIAL · GEAR INDICATOR OPTIONS · DESIGN PROPOSAL",
                 "FIVE WAYS TO SHOW P R N D ON THE ORIGINAL DASH · FIRST ISSUED FOR CUSTOMER REVIEW 2026-11-06 · REDRAWN ON THE AOZORA SHEET 2026-11-08"),
         defs, f'<g transform="translate({tx:.3f} {ty:.3f}) scale({s})">{body}</g>',
         note(14, 285.5, "Source: gear-indicator-options.svg (REV A, first issue for customer review, 2026-11-06, drawn Bradley Lim). Sheet 2 sets out what each option entails.", 1.4, INK2)]
    return sk.sheet(420, 297, False, "A3", "".join(o), fields(1), notice=sk.NOTICE_PORTFOLIO), "AZR-BUICK-TS-001-1_Gear-Indicator-Options_A3"

# ---- sheet 2: what each option is and entails (gear-indicator-options.docx) -----------------
OPTIONS = [
    ("1  A SMALL GAUGE AS THE GEAR INDICATOR", "OUR RECOMMENDATION",
     "One of the four small gauges is given over to the gear. Its scale reads \"Gear\" with P R N D on four of its marks, and its needle points at the selected gear. The sheet shows it in place of Regen kW as an example.",
     ["Giving up one readout. Which gauge gives way is still to be chosen.",
      "A new printed scale for that gauge.",
      "The needle is driven like the other new small gauges, so no extra lights or light box are needed.",
      "A rest position off the letters for key-off or an unknown gear, so the needle never points at a gear the car is not in.",
      "Nothing changes behind the speedometer, so it works whether or not the original speedometer head is kept."]),
    ("2  NEW PRINTED PLATE BEHIND THE GLASS", "",
     "A new printed face sits behind the glass with P R N D between BRIGHT LIGHTS and the odometer. Each letter has its own LED, and the selected one lights.",
     ["A new printed plate (the faceplate drafts).",
      "A light box behind the letters with one sealed cell per letter, so light does not bleed into the next letter, and four LEDs.",
      "A mock-up of the lighting before the plate is sent to print.",
      "Room behind the letter row. If the original speedometer head is kept, its movement, odometer drums and lamp sit right there, so this option assumes a new speedometer."]),
    ("3  GEAR LETTERS ABOVE CHARGE AND BATTERY °C", "",
     "P R sit above Charge and N D above Battery °C, as black stick-on letters on the glass styled like the speedometer numerals. An LED behind each letter lights the selected gear.",
     ["A printed decal of the four letters, applied to the glass.",
      "Four LEDs, each with a small shield so only its own letter lights, mounted in the open space behind the two upper corners.",
      "Wiring from the dash board out to both corners.",
      "Measuring the space behind the corners before committing.",
      "Nothing goes behind the speedometer, so it works with the original speedometer head."]),
    ("4  GEAR LIGHT ON THE GEAR SELECTOR", "",
     "No gear letters on the dash. The gear selector shows the selected gear.",
     ["It depends on the gear selector, which is not chosen yet: either one with its own gear lights, or a lit gate plate made for it.",
      "Lighting and wiring at the selector instead of the dash.",
      "The dash keeps its original layout."]),
    ("5  GEAR SLOTS IN THE TRIP-METER WINDOW", "",
     "The trip meter's four slots show P R N D in black on off-white, like the odometer drums. The selected slot lights.",
     ["The trip meter is lost.",
      "A fixed P R N D strip in place of the trip drums, with an LED and a divider behind each slot.",
      "If the original speedometer head is kept, its trip drums come out and the strip and LEDs go inside the head in their place. The trip-reset knob on the back then has nothing to reset.",
      "If a new speedometer is used, the trip counter is simply not fitted."]),
]

T, LEAD = 1.8, 3.3          # body text size and leading, mm

def block(x, y, title, tag, what, entails, w=106):
    o = [note(x, y, title, 2.2, NAVY, ls=0.3)]
    if tag: o.append(note(x + w, y, tag, 1.6, GOLD_DEEP, "end", 0.3))
    yy = y + 5.6
    o.append(note(x, yy, "WHAT IT IS", 1.5, GOLD_DEEP, ls=0.3)); yy += 3.4
    lines = wrap(what, w, T); o.append(notes(x, yy, lines, T, LEAD, INK2)); yy += len(lines) * LEAD + 2.8
    o.append(note(x, yy, "WHAT IT ENTAILS", 1.5, GOLD_DEEP, ls=0.3)); yy += 3.4
    for e in entails:
        lines = wrap(e, w - 4, T)
        o.append(note(x, yy, "-", T, INK2)); o.append(notes(x + 4, yy, lines, T, LEAD, INK2)); yy += len(lines) * LEAD + 0.8
    return "".join(o), yy

def sheet_2():
    o = [heading("1937 BUICK SPECIAL · GEAR INDICATOR OPTIONS · WHAT EACH ENTAILS",
                 "THE SCOPE OF EACH OPTION ON SHEET 1, FROM gear-indicator-options.docx · THE CAR IS SHOWN IN D IN EVERY VIEW")]
    xs = (14, 131, 248); y0 = 32; bottoms = []
    for i, (title, tag, what, entails) in enumerate(OPTIONS[:3]):
        svg, yb = block(xs[i], y0, title, tag, what, entails); o.append(svg); bottoms.append(yb)
    y1 = max(bottoms) + 12
    o.append(sk.line(14, y1 - 6.5, 354, y1 - 6.5, 0.18, GOLD_DEEP))
    bottoms = []
    for i, (title, tag, what, entails) in enumerate(OPTIONS[3:]):
        svg, yb = block(xs[i], y1, title, tag, what, entails); o.append(svg); bottoms.append(yb)
    # the decision, third column of the second row
    x = xs[2]; yy = y1
    o.append(note(x, yy, "WHAT DECIDES BETWEEN THEM", 2.2, NAVY, ls=0.3)); yy += 5.6
    o.append(notes(x, yy, ["Whether the original speedometer head is kept. Options 1, 3 and 4 work either way; options 2 and 5 assume a new speedometer or give up the trip meter.",
                           "", "Option 1 is recommended: no new lights or light box, nothing behind the speedometer, and the needle is driven like the other new small gauges.",
                           "", "Still to decide: which small gauge gives way (option 1); the space behind the upper corners (option 3); the gear selector itself (option 4)."], T, LEAD, INK2, width=106))
    o.append(note(14, 285.5, "Concept scope only. Colours, lettering and positions are indicative; see sheet 1 for the views and details.", 1.4, INK2))
    return sk.sheet(420, 297, False, "A3", "".join(o), fields(2), notice=sk.NOTICE_PORTFOLIO), "AZR-BUICK-TS-001-2_Gear-Indicator-Options-Scope_A3"

if __name__ == "__main__":
    for fn in (sheet_1, sheet_2):
        svg, base = fn()
        sk.render(svg, os.path.join(HERE, base), 420, 300)
        print("wrote", base)
