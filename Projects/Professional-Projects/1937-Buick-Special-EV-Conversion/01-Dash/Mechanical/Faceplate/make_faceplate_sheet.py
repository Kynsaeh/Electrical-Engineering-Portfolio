"""1937 Buick Special, 01-Dash: the dash face as chosen, on the Aozora Technical Sketch sheet (ISO A3).

Drawing AZR-BUICK-TS-003, one sheet, rev B. The main view is faceplate v10 (gen_faceplate.py) at full
size, in an indicative cluster case, with the two green turn arrows in the upper corners beside
Charge and Battery °C, where option A of the 2026-12-03 arrow mock-up put them (PRD FR-37).
Around it, enlarged details of the four small gauges and of one turn arrow, each boxed and
lettered on the main view, as on AZR-BUICK-TS-001.

Rev A (2026-12-03) drew faceplate v9, gear scale P at the bottom. Rev B (2026-12-04) draws v10:
P at the top, then R, N and D, as a shift lever reads (owner, PRD v0.29, FR-23), and notes that
the odometer and trip meter work again (FR-5).

The sheet, strip and fonts come from the Aozora brand kit, which lives in the company's
private Aozora-EE/Aozora-Internal repo, checked out inside this portfolio at
Projects/Personal-Builds/01-Projects/Aozora and git-ignored there; this script imports
Brand/Tools/make_sketch_sheet.py from that folder (override with the AOZORA_DIR environment
variable) and gen_faceplate.py beside it. Outputs land beside this script.

Run from anywhere:
  python "Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash/Mechanical/Faceplate/make_faceplate_sheet.py"
Then print the HTML wrapper to PDF with headless Edge (see the Aozora Brand Kit, section 6).
"""
import os, importlib.util

HERE = os.path.dirname(os.path.abspath(__file__))
PORTFOLIO = os.path.abspath(os.path.join(HERE, "..", "..", "..", "..", "..", ".."))
AOZORA = os.environ.get("AOZORA_DIR", os.path.join(PORTFOLIO, "Projects", "Personal-Builds", "01-Projects", "Aozora"))   # the private brand-kit repo, checked out in the tree and git-ignored

def load(name, path):
    spec = importlib.util.spec_from_file_location(name, path)
    m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
    return m
sk = load("sketch", os.path.join(AOZORA, "Brand", "Tools", "make_sketch_sheet.py"))
gf = load("gen_faceplate", os.path.join(HERE, "gen_faceplate.py"))      # MODE defaults to "mm"
NAVY, INK2, GOLD_DEEP = sk.NAVY, sk.INK2, sk.GOLD_DEEP
note, notes, heading = sk.note, sk.notes, sk.heading

def fields():
    return dict(project="1937 BUICK SPECIAL EV", subproject="01 DASH · INSTRUMENT CLUSTER", title="DASH FACE · AS CHOSEN",
                dwg="BUICK-TS-003", date="2026-12-04", rev="B", scale="1:1", sheet="1 OF 1", units="mm",
                drawn="Bradley Lim", drawn_date="2026-12-03")

# ---- the scene, in plate millimetres: origin at the speedometer pivot, x right, y down ----------
S = gf.S
PL_X0, PL_X1 = -gf.OPEN_X * S, gf.OPEN_X * S                 # plate cut edges, +-125 mm
PL_Y0, PL_Y1 = gf.OPEN_TOP * S, gf.OPEN_BOT * S
CASE = (PL_X0 - 20, PL_Y0 - 6, PL_X1 + 20, PL_Y1 + 6)        # indicative: the case's real shape isn't drawn yet
# Turn arrows in the upper corners, beside Charge and Battery °C: option A of the arrow mock-up
# (2026-12-03), chosen by the owner the same day. Centre, size and look as in that mock-up, in fu.
ARROW_X, ARROW_Y = 478.0 * S, -300.0 * S                     # +-109.6, -68.8 mm from the pivot
ARROW_L, ARROW_H, ARROW_SHAFT, ARROW_HEAD = (v * S for v in (64.0, 38.0, 13.0, 30.0))   # 14.7 x 8.7 mm
ARROWS = ((-ARROW_X, -1, True), (ARROW_X, 1, False))         # (centre x, points, lit)
CASE_FILL, GREEN, GREEN_CORE, UNLIT = "#6E685F", "#4CFF6A", "#E8FFE9", gf.LETTER   # unlit, it reads as print

def arrow_path(cx, cy, d):
    """An arrow centred on (cx, cy), pointing left (d = -1) or right (d = 1)."""
    x0, x1, x2 = cx - d * ARROW_L / 2, cx + d * (ARROW_L / 2 - ARROW_HEAD), cx + d * ARROW_L / 2
    pts = [(x0, cy - ARROW_SHAFT / 2), (x1, cy - ARROW_SHAFT / 2), (x1, cy - ARROW_H / 2), (x2, cy),
           (x1, cy + ARROW_H / 2), (x1, cy + ARROW_SHAFT / 2), (x0, cy + ARROW_SHAFT / 2)]
    return "M" + " L".join(f"{x:.2f},{y:.2f}" for x, y in pts) + " Z"

def arrows():
    o = []
    for cx, d, lit in ARROWS:
        p = arrow_path(cx, ARROW_Y, d)
        if lit:                                              # glow through the diffuser, then the lit face
            o.append(f'<path d="{p}" fill="none" stroke="{GREEN}" stroke-width="{22 * S:.2f}" stroke-linejoin="round" opacity="0.18"/>')
            o.append(f'<path d="{p}" fill="{GREEN}" stroke="{GREEN}" stroke-width="{9 * S:.2f}" stroke-linejoin="round" opacity="0.55"/>')
            o.append(f'<path d="{p}" fill="{GREEN_CORE}"/>')
        else:
            o.append(f'<path d="{p}" fill="{UNLIT}"/>')
    return "".join(o)

def scene(sfx):
    """Case, plate artwork and arrows in plate mm. sfx keeps each copy's ids apart."""
    x0, y0, x1, y1 = CASE
    case = (f'<rect x="{x0:.2f}" y="{y0:.2f}" width="{x1 - x0:.2f}" height="{y1 - y0:.2f}" rx="10" fill="{CASE_FILL}"/>'
            f'<rect x="{x0:.2f}" y="{y0:.2f}" width="{x1 - x0:.2f}" height="{y1 - y0:.2f}" rx="10" fill="none" '
            f'stroke="{NAVY}" stroke-width="0.3" stroke-dasharray="2.4 1.4"/>')
    art = "\n".join(f'<g id="{n}">{c}</g>' for n, c in (
        ("Head_dial", gf.layer_head_dial()), ("Scale_plates", gf.layer_back()),
        ("Face_print", gf.layer_face()), ("Preview", gf.layer_preview())))
    art = gf.suffix_ids(art.replace("xlink:href", "href"), sfx)   # the Aozora sheet declares no xlink namespace
    return case + f'<g transform="scale({S:.6f})">{art}</g>' + arrows()

# ---- layout, sheet mm -------------------------------------------------------------------------
PIV = (157.0, 149.0)                                         # the pivot on the sheet; main view at 1:1
KD = 1.2                                                     # the gauge details
BOX_W, BOX_H = 66.0, 62.0
ROW_Y = 199.0
ROW_X = [12 + i * (BOX_W + (290 - 4 * BOX_W) / 3) for i in range(4)]
RW, RH = BOX_W / KD, BOX_H / KD                              # region of plate each gauge detail shows
DETAILS = [   # letter, region (x, y) top-left in plate mm, box (x, y, w, h), scale, caption
    ("A", (-120.0, -49.2), (ROW_X[0], ROW_Y, BOX_W, BOX_H), KD, "MOTOR °C · 0 / 60 / 120"),
    ("B", (-96.0, -98.5), (ROW_X[1], ROW_Y, BOX_W, BOX_H), KD, "CHARGE · E / ½ / F"),
    ("C", (44.0, -98.5), (ROW_X[2], ROW_Y, BOX_W, BOX_H), KD, "BATTERY °C · -20 / 20 / 60"),
    ("D", (65.0, -49.2), (ROW_X[3], ROW_Y, BOX_W, BOX_H), KD, "GEAR · P R N D, P AT THE TOP"),
    ("E", (-ARROW_X - 11, ARROW_Y - 11), (309.0, 34.0, 48.0, 48.0), 48.0 / 22, "LEFT TURN ARROW, LIT GREEN"),
]

NOTES = [
    "1. The plate is faceplate v10 (gen_faceplate.py): cut 250 x 137.5 mm; the face measured on the car is 250.8 x 136.5 mm. Option 1 of AZR-BUICK-TS-001 as chosen by the customer on 2026-11-11, with the original look kept.",
    "2. Printed on the plate: the bands, the speed numerals 0 to 120, SAFETY FIRST in red, and the four small gauges' legends. No MPH is printed, as on the original.",
    "3. The plate opens onto the original AC head's own dial, an existing part, not printed: speed dots every 5 mph, BRIGHT LIGHTS and its lens, and the odometer and trip windows. The head's MILES and 1562867 sit below the opening.",
    "4. Odometer and trip windows stay open on their drums, shown at 71313 and 000.0. Both counters work: the owner repaired them on 2026-12-04, and the drive box's cable turns them with the needle (PRD FR-5).",
    "5. Gear gauge in Regen kW's place: P at the top, where the needle rests against the motor's stop, then R, N, and D at the bottom, as a shift lever reads (owner, 2026-12-04; FR-23, FR-24). Charge E / ½ / F (FR-9). Motor °C 0 / 60 / 120 with unequal halves (FR-10). Battery °C -20 / 20 / 60 (FR-12).",
    "6. Turn arrows: green LEDs (owner, 2026-12-03), in the upper corners beside Charge and Battery °C, as option A of the arrow mock-up (owner, 2026-12-03). Each lights from its own light cell behind a diffuser (FR-37). That spot is inside the plate's outline: whether the arrow is cut through the plate or the case there is open. Size 15 x 9 mm and the case outline are proposed. Left arrow shown lit; unlit, the arrows read as print.",
    "7. Needles shown for reading only: speedometer at 0, Charge ½, Motor 60, Battery 20, Gear D.",
    "8. Artwork traced from one angled photo, arcs assumed concentric on the speedometer pivot: check on the car before cutting. Small-needle pivots and the fit under the bezel are open.",
    "9. Lettering is Bodoni MT Black, narrowed; convert it to outlines before the plate goes to print.",
]

def detail(letter, region, box, k, cap):
    rx, ry = region; bx, by, bw, bh = box
    clip = f'clip{letter}'
    o = [f'<clipPath id="{clip}"><rect x="{bx:.2f}" y="{by:.2f}" width="{bw:.2f}" height="{bh:.2f}"/></clipPath>',
         f'<g clip-path="url(#{clip})"><rect x="{bx:.2f}" y="{by:.2f}" width="{bw:.2f}" height="{bh:.2f}" fill="#ffffff"/>'
         f'<g transform="translate({bx - rx * k:.3f} {by - ry * k:.3f}) scale({k:.4f})">{scene("d" + letter)}</g></g>',
         f'<rect x="{bx:.2f}" y="{by:.2f}" width="{bw:.2f}" height="{bh:.2f}" fill="none" stroke="{NAVY}" stroke-width="0.35"/>',
         note(bx + bw / 2, by + bh + 5.0, f"DETAIL {letter}", 2.2, NAVY, "middle", 0.3),
         note(bx + bw / 2, by + bh + 8.6, cap, 1.5, INK2, "middle", 0.15)]
    # its box and letter on the main view
    w, h = bw / k, bh / k
    mx, my = PIV[0] + rx, PIV[1] + ry
    o.append(f'<rect x="{mx:.2f}" y="{my:.2f}" width="{w:.2f}" height="{h:.2f}" fill="none" stroke="{NAVY}" stroke-width="0.3"/>')
    o.append(f'<rect x="{mx:.2f}" y="{my - 4.6:.2f}" width="4.6" height="4.6" fill="#ffffff" stroke="{NAVY}" stroke-width="0.3"/>')
    o.append(sk.label(mx + 2.3, my - 1.1, letter, 2.4, NAVY, "middle"))
    return "".join(o)

def sheet():
    o = [heading("1937 BUICK SPECIAL · DASH FACE · AS CHOSEN",
                 "OPTION 1 (GEAR GAUGE IN PLACE OF REGEN kW) WITH THE ORIGINAL LOOK KEPT · GREEN TURN ARROWS BESIDE CHARGE AND BATTERY °C · FACEPLATE v10 · 2026-12-04")]
    o.append(f'<g transform="translate({PIV[0]:.2f} {PIV[1]:.2f})">{scene("main")}</g>')
    o.append(note(PIV[0] + CASE[0], PIV[1] + CASE[1] - 1.6, "CLUSTER CASE, INDICATIVE", 1.4, INK2, ls=0.15))
    cy = PIV[1] + CASE[3]
    o.append(note(PIV[0], cy + 5.4, "DASH FACE", 2.2, NAVY, "middle", 0.3))
    o.append(note(PIV[0], cy + 9.0, "FULL SIZE WHEN PRINTED ON A3 AT 100 % · CAR IN D, LEFT SIGNAL ON", 1.5, INK2, "middle", 0.15))
    o += [detail(*d) for d in DETAILS]
    y = 101.0
    o.append(note(309, y, "NOTES", 2.2, NAVY, ls=0.3)); y += 5.2
    for t in NOTES:
        lines = sk.wrap_measured(t, 48, 1.45)
        o.append(notes(309, y, lines, 1.45, 2.55, INK2)); y += len(lines) * 2.55 + 1.6
    o.append(note(14, 285.5, "Source: gen_faceplate.py v10 (faceplate_v10.svg) and the PRD. Main view 1:1; details A to D 1.2:1, detail E 2.2:1. "
                  "Supersedes the option 1 view on AZR-BUICK-TS-001 for the plate's content.", 1.4, INK2))
    return sk.sheet(420, 297, False, "A3", "".join(o), fields(), notice=sk.NOTICE_PORTFOLIO), "AZR-BUICK-TS-003_Dash-Face-As-Chosen_A3"

if __name__ == "__main__":
    svg, base = sheet()
    sk.render(svg, os.path.join(HERE, base), 420, 300)
    print("wrote", base)
