"""Generate the 1937 Buick Special faceplate draft as a layered SVG.

Geometry is in "face units" (fu): 1 fu = 1 photo pixel at the dial's horizontal
scale in the reference photo, origin at the speedometer pivot, x right, y down.
Angles a are measured from the left horizontal, over the top, to the right
horizontal: a = 0 is 9 o'clock, 90 is 12 o'clock, 180 is 3 o'clock.

Everything is scaled to mm from PLATE_W_MM, the plate's cut width. PLATE_H_MM
only resizes the plate outline: the artwork inside keeps the traced proportions.

v9 (2026-12-03) is the plate as chosen: option 1 of AZR-BUICK-TS-001 with the original
look kept. The plate opens onto the original AC head's own dial (speed dots, BRIGHT
LIGHTS, odometer windows), which is an existing part and is drawn on its own layer, not
printed. SAFETY FIRST is printed red again. The gear gauge takes Regen kW's place, P at
the bottom and D at the top (PRD FR-23). The backlit gear letters, the message ring and
the modes section of v3-v8 are gone. The turn arrows sit in the upper corners, beside
Charge and Battery °C (owner, 2026-12-03); they are drawn on the sheet
(make_faceplate_sheet.py), not here, until it's settled whether they cut the plate or the case.

v10 (2026-12-04) turns the gear scale over (owner, PRD v0.29, FR-23): P at the top, where the
needle rests, then R, N and D at the bottom, as a shift lever reads. The preview's gear needle
moves to D at the bottom. The odometer and trip meter work again (owner's repair, FR-5); the
drums still show the readings last seen. Nothing else changes from v9.

Usage:  python gen_faceplate.py mm faceplate_v10.svg
        python gen_faceplate.py overlay out.svgfrag   (body only, in photo pixels,
                                                       for laying over the reference photo)
Written for Illustrator: no paint-order, xlink:href on text paths, one named
top-level group per layer.
"""
import math
import re
import sys

VERSION = "v10"    # every draft is kept: faceplate_v1.svg, faceplate_v2.svg, ...
PLATE_W_MM = 250.0            # plate cut size, set by the user 2026-10-29
PLATE_H_MM = 137.5            # (face measured on the car: 250.8 x 136.5)
MODE = sys.argv[1] if len(sys.argv) > 1 else "mm"   # "mm" or "overlay"

# ---- measured geometry (fu) -------------------------------------------------
OPEN_X = 545.0                # visible opening half-width
OPEN_TOP, OPEN_BOT = -466.0, 122.5
OPEN_R = 70.0                 # face corner radius

R_FRAME, Y_FRAME = 431.5, 75.5          # outermost single line
R_OB_O, R_OB_I = 425.0, 354.0           # outer band (gauge windows)
R_NB_O, R_NB_I = 347.0, 240.0           # numeral band
R_DIAL = 234.0                          # inner speedometer dial: the opening onto the head's own dial
Y_BAND = 69.5                           # bottom of all three bands
LINE_W = 2.6

R_DOTS, DOT_BIG, DOT_SMALL = 211.0, 5.3, 2.8
R_NUM = 287.0
NUM_ANG = [-2.5, 12.0, 25.5, 40.0, 56.0, 73.0, 90.0]   # 0..60 mph, mirrored for 70..120

# gauge windows (angle ranges) and their scales
WIN = {
    "motor":   (0.0, 23.0),
    "charge":  (34.5, 58.5),
    "battc":   (121.5, 145.5),
    "gear":    (157.0, 180.0),      # Regen kW's window until v8
}
# gear marks, P at the top of the window to D at the bottom, as a shift lever reads (owner,
# 2026-12-04; PRD FR-23). P is where the needle rests against the motor's stop (FR-24).
# Evenly spaced, as the Dash-Brain firmware runs them (SPAN/3 apart), over the span v5-v8
# gave Regen kW's dots. (v9 had D at the top and P at the bottom.)
GEAR_MARKS = [("P", 161.5), ("R", 166.17), ("N", 170.83), ("D", 175.5)]
R_GEAR_TXT = 460.0                       # letters outside the window, as option 1 / detail A
SCALE_DOTS = {   # (angle, radius, big?)
    # Motor °C 0 / 60 / 120 (v5) on the original water-gauge dots: the two halves differ in
    # length, so the needle is mapped per half
    "motor":  [(3.65, 413, 1),(6.45, 413, 0), (8.85, 413, 0), (11.7, 413, 1),
               (13.5, 413, 0), (15.3, 413, 0), (18.05, 413, 1)],
    "charge": [(40.0, 407, 1), (43.15, 407, 0), (46.3, 407, 1), (49.45, 407, 0), (52.6, 407, 1)],
    "battc":  [(140.0, 407, 1), (136.85, 407, 0), (133.7, 407, 1), (130.55, 407, 0), (127.4, 407, 1)],
    "gear":   [(a, 401, 1) for _, a in GEAR_MARKS],
}

# On the head's own dial (existing, not printed): the odometer windows and the lamp lens
ODO_TOTAL = (-65.5, -70.2, 131.0, 28.3, 5)     # x, y, w, h, cells
ODO_TRIP = (-50.5, 32.5, 101.0, 25.1, 4)
ODO_READ = ("71313", "0000")                   # readings last seen; both counters work again
                                               # since the owner's repair (FR-5, 2026-12-04)
LAMP = (0.0, -192.7, 23.0, 10.5)               # bright-lights indicator lens

R_SAFETY = 379.5                               # SAFETY FIRST baseline, as on the original

# needles in the preview (not printed): the car in D, gauges mid-scale
PREVIEW_NEEDLES = (("motor", 11.7), ("charge", 46.3), ("battc", 133.7), ("gear", dict(GEAR_MARKS)["D"]))

# ---- palette (factory-new, sampled from the photo and cleaned up) ----------
FACE, DIAL, WINDOW = "#B8B39E", "#8E8D74", "#8C8763"
LINE, CREAM, RED, DARK = "#ECE9DC", "#EFEBDD", "#A8332B", "#3B362D"
LETTER = "#4A463C"

# Bodoni MT Black, narrowed, is the closest installed match to the 1937 lettering.
# Convert all text to outlines before sending the file out.
DECO_FONT = "'Bodoni MT Black', 'Bodoni Moda', serif"
NUM_SX, WORD_SX = 0.82, 0.85
SANS_FONT = "'Bahnschrift SemiCondensed', 'Bahnschrift', 'Arial Narrow', sans-serif"

S = PLATE_W_MM / (2 * OPEN_X)          # mm per fu

# stretch the traced face top and bottom about the pivot to the plate height
_h = PLATE_H_MM / S / (OPEN_BOT - OPEN_TOP)
OPEN_TOP, OPEN_BOT = OPEN_TOP * _h, OPEN_BOT * _h


def P(a, r):
    t = math.radians(a)
    return (-r * math.cos(t), -r * math.sin(t))


def f(v):
    return f"{v:.2f}"


def pt(p):
    return f"{f(p[0])},{f(p[1])}"


def arc_over_top(r, sweep):
    """Two quarter arcs from one side to the other through 12 o'clock."""
    if sweep:
        return f"A{f(r)},{f(r)} 0 0 1 0,{f(-r)} A{f(r)},{f(r)} 0 0 1 {f(r)},0"
    return f"A{f(r)},{f(r)} 0 0 0 0,{f(-r)} A{f(r)},{f(r)} 0 0 0 {f(-r)},0"


def d_shape(r, yb):
    return f"M{f(-r)},{f(yb)} L{f(-r)},0 {arc_over_top(r, 1)} L{f(r)},{f(yb)} Z"


def horseshoe(ro, ri, yb):
    return (f"M{f(-ro)},{f(yb)} L{f(-ro)},0 {arc_over_top(ro, 1)} L{f(ro)},{f(yb)} "
            f"L{f(ri)},{f(yb)} L{f(ri)},0 {arc_over_top(ri, 0)} L{f(-ri)},{f(yb)} Z")


def sector(a1, a2, ri, ro):
    big = 1 if a2 - a1 > 180 else 0
    return (f"M{pt(P(a1, ro))} A{f(ro)},{f(ro)} 0 {big} 1 {pt(P(a2, ro))} "
            f"L{pt(P(a2, ri))} A{f(ri)},{f(ri)} 0 {big} 0 {pt(P(a1, ri))} Z")


def rrect(x, y, w, h, r):
    return (f"M{f(x + r)},{f(y)} H{f(x + w - r)} A{f(r)},{f(r)} 0 0 1 {f(x + w)},{f(y + r)} "
            f"V{f(y + h - r)} A{f(r)},{f(r)} 0 0 1 {f(x + w - r)},{f(y + h)} H{f(x + r)} "
            f"A{f(r)},{f(r)} 0 0 1 {f(x)},{f(y + h - r)} V{f(y + r)} A{f(r)},{f(r)} 0 0 1 {f(x + r)},{f(y)} Z")


def circle_path(cx, cy, r):
    return (f"M{f(cx - r)},{f(cy)} A{f(r)},{f(r)} 0 1 0 {f(cx + r)},{f(cy)} "
            f"A{f(r)},{f(r)} 0 1 0 {f(cx - r)},{f(cy)} Z")


def deco_text(x, y, s, fs, font=DECO_FONT, anchor="middle", sx=NUM_SX):
    """Cream lettering with a thin dark edge and a red drop shadow, as on the original.
    (x, y) is the visual centre of the capitals; sx narrows the font."""
    base = y + 0.34 * fs
    common = f'font-family="{font}" font-size="{f(fs)}" text-anchor="{anchor}"'
    dx, dy = 0.05 * fs, 0.035 * fs
    return (f'<g transform="translate({f(x)},{f(base)}) scale({sx},1)">'
            f'<text x="{f(dx / sx)}" y="{f(dy)}" {common} fill="{RED}">{s}</text>'
            f'<text {common} fill="{DARK}" stroke="{DARK}" stroke-width="{f(0.044 * fs)}">{s}</text>'
            f'<text {common} fill="{CREAM}">{s}</text></g>')


def dot(cx, cy, r):
    o = 0.28 * r
    return (f'<circle cx="{f(cx + o)}" cy="{f(cy + o)}" r="{f(r)}" fill="{RED}" opacity="0.75"/>'
            f'<circle cx="{f(cx)}" cy="{f(cy)}" r="{f(r)}" fill="{CREAM}" stroke="{DARK}" '
            f'stroke-width="0.5"/>')


# ---- layers -----------------------------------------------------------------
def dial_opening():
    """The opening onto the head's dial: inside the printed line, so all of the line stays on the plate."""
    return d_shape(R_DIAL - LINE_W / 2, Y_BAND - LINE_W / 2)


def holes():
    """Every opening through the face plate, as (path, label)."""
    out = []
    for name, (a1, a2) in WIN.items():
        out.append((sector(a1, a2, R_OB_I + LINE_W / 2, R_OB_O - LINE_W / 2), f"window {name}"))
    out.append((dial_opening(), "opening onto the speedometer head's dial"))
    return out


def plate_outline():
    return rrect(-OPEN_X, OPEN_TOP, 2 * OPEN_X, OPEN_BOT - OPEN_TOP, OPEN_R)


def layer_head_dial():
    """Not printed: the original AC head's own dial, an existing part seen through the plate's
    opening. Speed dots every 5 mph, BRIGHT LIGHTS and its lens, the odometer and trip windows
    on their drums. Its MILES and 1562867 sit below the opening, out of sight."""
    o = [f'<path d="{d_shape(R_DIAL + 6, Y_BAND + 6)}" fill="{DIAL}"/>']
    for i in range(25):                         # 1.5 deg per mph
        x, y = P(i * 7.5, R_DOTS)
        o.append(dot(x, y, DOT_BIG if i % 2 == 0 else DOT_SMALL))
    lx, ly, lw, lh = LAMP
    o.append(f'<path d="{rrect(lx - lw / 2, ly - lh / 2, lw, lh, lh / 2)}" fill="#2A2E3A"/>')
    o.append('<path id="brightArc" d="M-150,-137.3 A420,420 0 0 1 150,-137.3" fill="none"/>')
    o.append(f'<text font-family="{SANS_FONT}" font-size="18.5" letter-spacing="1.2" fill="{RED}">'
             f'<textPath xlink:href="#brightArc" startOffset="50%" text-anchor="middle">BRIGHT LIGHTS</textPath></text>')
    for (x, y, w, h, n), digits in zip((ODO_TOTAL, ODO_TRIP), ODO_READ):
        o.append(f'<rect x="{f(x - 3)}" y="{f(y - 3)}" width="{f(w + 6)}" height="{f(h + 6)}" fill="#1E1C18"/>')
        cw = w / n
        for i in range(n):
            last = (i == n - 1) and n == 4      # the trip meter's tenths drum is dark
            o.append(f'<rect x="{f(x + i * cw + 0.8)}" y="{f(y)}" width="{f(cw - 1.6)}" height="{f(h)}" '
                     f'fill="{"#2B2925" if last else "#E9E6DA"}"/>')
            o.append(f'<text x="{f(x + (i + 0.5) * cw)}" y="{f(y + h * 0.8)}" font-family="Arial, sans-serif" '
                     f'font-size="{f(h * 0.85)}" text-anchor="middle" fill="{"#E9E6DA" if last else "#1E1C18"}">'
                     f'{digits[i]}</text>')
    return "\n".join(o)


def layer_back():
    """Scale plates behind the windows: the needles run between these and the face."""
    o = []
    grow = 8.0
    for name, (a1, a2) in WIN.items():
        o.append(f'<path d="{sector(a1 - 3, a2 + 3, R_OB_I - grow, R_OB_O + grow)}" fill="{WINDOW}"/>')
        for a, r, big in SCALE_DOTS[name]:
            x, y = P(a, r)
            o.append(dot(x, y, 5.6 if big else 3.0))
    return "\n".join(o)


def layer_face():
    o = []
    face_d = plate_outline() + " " + " ".join(p for p, _ in holes())
    o.append(f'<path d="{face_d}" fill="{FACE}" fill-rule="evenodd"/>')
    for d in (d_shape(R_DIAL, Y_BAND), horseshoe(R_NB_O, R_NB_I, Y_BAND),
              horseshoe(R_OB_O, R_OB_I, Y_BAND), d_shape(R_FRAME, Y_FRAME)):
        o.append(f'<path d="{d}" fill="none" stroke="{LINE}" stroke-width="{LINE_W}" stroke-linejoin="round"/>')
    # speedometer numerals
    angs = NUM_ANG + [180 - a for a in reversed(NUM_ANG[:-1])]
    for i, a in enumerate(angs):
        x, y = P(a, R_NUM)
        o.append(deco_text(x, y, str(i * 10), 52))
    # small-gauge legends (EV words, original lettering)
    W = 30
    o.append(deco_text(-291, -396, "Charge", W, font=DECO_FONT, sx=WORD_SX, anchor="end"))
    o.append(deco_text(-261.5, -388, "F", W, font=DECO_FONT, sx=WORD_SX))
    o.append(deco_text(-328.5, -334, "1/2", 26, sx=0.8))
    o.append(deco_text(-375, -267, "E", W, font=DECO_FONT, sx=WORD_SX))
    o.append(deco_text(-458, -198.5, "Motor °C", W, font=DECO_FONT, sx=WORD_SX))
    o.append(deco_text(-444, -162.5, "120", W))
    o.append(deco_text(-456.5, -89, "60", W))
    o.append(deco_text(-460.7, -11, "0", W))
    o.append(deco_text(257, -388, "60", W))
    o.append(deco_text(291, -396, "Battery °C", W, font=DECO_FONT, sx=WORD_SX, anchor="start"))
    o.append(deco_text(328.5, -334, "20", W))
    o.append(deco_text(378, -267, "−20", W))
    o.append(deco_text(458, -198.5, "Gear", W, font=DECO_FONT, sx=WORD_SX))
    for s, a in GEAR_MARKS:
        x, y = P(a, R_GEAR_TXT)
        o.append(deco_text(x, y, s, W, font=DECO_FONT, sx=WORD_SX))
    # SAFETY FIRST, printed red over the top of the outer band, as on the original (restored v9)
    o.append(f'<path id="safetyArc" d="M{f(-R_SAFETY)},0 {arc_over_top(R_SAFETY, 1)}" fill="none"/>')
    o.append(f'<text font-family="{SANS_FONT}" font-size="22" letter-spacing="1.5" fill="{RED}">'
             f'<textPath xlink:href="#safetyArc" startOffset="50%" text-anchor="middle">SAFETY FIRST</textPath></text>')
    return "\n".join(o)


def layer_cut():
    st = f'fill="none" stroke="#FF0000" stroke-width="{f(0.1 / S)}"'
    o = [f'<path d="{plate_outline()}" {st}/>']
    o += [f'<path d="{p}" {st}><title>{lab}</title></path>' for p, lab in holes()]
    return "\n".join(o)


def layer_preview():
    """Not printed: the small needles and the head's own needle and cap, so the draft reads like the dash."""
    o = []
    for name, a in PREVIEW_NEEDLES:            # drawn radial: the real small-needle pivots are still open
        x1, y1 = P(a, R_OB_I - 2)
        x2, y2 = P(a, R_OB_O - 6)
        o.append(f'<line x1="{f(x1)}" y1="{f(y1)}" x2="{f(x2)}" y2="{f(y2)}" stroke="{CREAM}" stroke-width="5" stroke-linecap="round"/>')
    # speedometer needle at 0 mph, with its open loop and the red cap
    o.append(f'<path d="M-212,0 L-100,-2.2 L-100,2.2 Z" fill="{CREAM}"/>')
    o.append(f'<rect x="-104" y="-8.5" width="72" height="17" rx="8.5" fill="none" stroke="{CREAM}" stroke-width="4.5"/>')
    o.append(f'<circle r="32.5" fill="{CREAM}" stroke="{DARK}" stroke-width="0.8"/><circle r="25" fill="#A6443B"/>')
    return "\n".join(o)


def layer_construction():
    st = f'fill="none" stroke="#0077CC" stroke-width="{f(0.15 / S)}"'
    o = [f'<path d="M-30,0 H30 M0,-30 V30" {st}/>']
    for name, (a1, a2) in WIN.items():
        r = sum(r for _, r, _ in SCALE_DOTS[name]) / len(SCALE_DOTS[name])
        o.append(f'<path d="M{pt(P(a1, r))} A{f(r)},{f(r)} 0 0 1 {pt(P(a2, r))}" {st} stroke-dasharray="4 4"/>')
    o.append(f'<path d="M{f(-R_DOTS)},0 {arc_over_top(R_DOTS, 1)}" {st} stroke-dasharray="4 4"/>')
    return "\n".join(o)


def notes(y0):
    mm = 1 / S
    lines = [
        f"1937 Buick Special faceplate, EV legends: DRAFT {VERSION}, the plate as chosen (option 1, original look)",
        f"Plate {PLATE_W_MM:.1f} x {PLATE_H_MM:.1f} mm (cut size). Face measured on the car: 250.8 x 136.5 mm.",
        "Artwork traced from one angled photo; arcs assumed concentric on the speedometer pivot. Check on the car before cutting.",
        "Groups: Head dial (existing, not printed), Scale plates (behind windows), Face print, Preview (not printed), Cut lines (red), Construction (blue).",
        "The plate opens onto the original head's own dial: its dots, BRIGHT LIGHTS, lens and odometer windows are not printed.",
        "SAFETY FIRST printed red. Gear gauge in Regen kW's place: P at the top (needle rest), then R, N, and D at the bottom (PRD FR-23, FR-24).",
        "Text is live (Bodoni MT Black, Bahnschrift): convert to outlines before sending out.",
        "Open: small-needle pivot points, fit under the bezel. Turn arrows (FR-37): upper corners, drawn on AZR-BUICK-TS-003; plate or case cut open.",
    ]
    return "\n".join(
        f'<text x="{f(-OPEN_X)}" y="{f(y0 + i * 6.5 * mm)}" font-family="Arial, sans-serif" '
        f'font-size="{f(4.2 * mm)}" fill="#333">{t}</text>' for i, t in enumerate(lines))


def suffix_ids(svg, sfx):
    """Rename every id and reference in an SVG fragment so several copies can share one file."""
    svg = re.sub(r'id="([^"]+)"', rf'id="\1_{sfx}"', svg)
    svg = re.sub(r'url\(#([^)]+)\)', rf'url(#\1_{sfx})', svg)
    return re.sub(r'href="#([^"]+)"', rf'href="#\1_{sfx}"', svg)


def build():
    layers = [
        ("Head_dial_existing", layer_head_dial()),
        ("Scale_plates", layer_back()),
        ("Face_print", layer_face()),
        ("Preview_not_printed", layer_preview()),
        ("Cut_lines", layer_cut()),
        ("Construction", layer_construction()),
    ]
    body = "\n".join(f'<g id="{name}">\n{c}\n</g>' for name, c in layers)
    if MODE == "overlay":
        return body
    pad = 10 / S
    x0, y0 = -OPEN_X - pad, OPEN_TOP - pad
    w = 2 * (OPEN_X + pad)
    note_y = OPEN_BOT + 12 / S
    h = note_y + 58 / S - y0
    body += f'\n<g id="Notes">\n{notes(note_y)}\n</g>'
    return (f'<svg xmlns="http://www.w3.org/2000/svg" '
            f'xmlns:xlink="http://www.w3.org/1999/xlink" '
            f'width="{w * S:.2f}mm" height="{h * S:.2f}mm" viewBox="{f(x0)} {f(y0)} {f(w)} {f(h)}">\n'
            f'<title>1937 Buick Special faceplate draft {VERSION}</title>\n'
            f'<rect x="{f(x0)}" y="{f(y0)}" width="{f(w)}" height="{f(h)}" fill="#FFFFFF"/>\n'
            f'{body}\n</svg>\n')


if __name__ == "__main__":
    with open(sys.argv[2], "w", encoding="utf-8") as fh:
        fh.write(build())
