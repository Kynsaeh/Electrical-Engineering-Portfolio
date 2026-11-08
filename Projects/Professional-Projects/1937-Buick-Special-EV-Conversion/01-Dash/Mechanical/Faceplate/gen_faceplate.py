"""Generate the 1937 Buick Special faceplate draft as a layered SVG.

Geometry is in "face units" (fu): 1 fu = 1 photo pixel at the dial's horizontal
scale in the reference photo, origin at the speedometer pivot, x right, y down.
Angles a are measured from the left horizontal, over the top, to the right
horizontal: a = 0 is 9 o'clock, 90 is 12 o'clock, 180 is 3 o'clock.

Everything is scaled to mm from PLATE_W_MM, the plate's cut width. PLATE_H_MM
only resizes the plate outline: the artwork inside keeps the traced proportions.

Usage:  python gen_faceplate.py mm faceplate_v8.svg
        python gen_faceplate.py overlay out.svgfrag   (body only, in photo pixels,
                                                       for laying over the reference photo)
Written for Illustrator: no paint-order, xlink:href on text paths, one named
top-level group per layer.
"""
import math
import re
import sys

VERSION = "v8"     # every draft is kept: faceplate_v1.svg, faceplate_v2.svg, ...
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
R_DIAL = 234.0                          # inner speedometer dial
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
    "power":   (157.0, 180.0),
}
SCALE_DOTS = {   # (angle, radius, big?)
    # Motor °C 0 / 60 / 120 (v5) on the original water-gauge dots: the two halves differ in
    # length, so the needle is mapped per half
    "motor":  [(3.65, 413, 1),(6.45, 413, 0), (8.85, 413, 0), (11.7, 413, 1),
               (13.5, 413, 0), (15.3, 413, 0), (18.05, 413, 1)],
    "charge": [(40.0, 407, 1), (43.15, 407, 0), (46.3, 407, 1), (49.45, 407, 0), (52.6, 407, 1)],
    "battc":  [(140.0, 407, 1), (136.85, 407, 0), (133.7, 407, 1), (130.55, 407, 0), (127.4, 407, 1)],
    # 0 kW in the middle of the window, 25 kW steps up to 75 kW (the 1937 engine's 100 hp)
    # and the same steps mirrored for regen, which starts at 0; 7 deg a side, about the
    # old ammeter's +/- spread (v5)
    "power":  [(161.5, 401, 1), (163.83, 401, 0), (166.17, 401, 0), (168.5, 401, 1),
               (170.83, 401, 0), (173.17, 401, 0), (175.5, 401, 1)],
}

ODO_TOTAL = (-65.5, -70.2, 131.0, 28.3, 5)     # x, y, w, h, cells
ODO_TRIP = (-50.5, 32.5, 101.0, 25.1, 4)
LAMP = (0.0, -192.7, 23.0, 10.5)               # bright-lights indicator lens
PIVOT_HOLE_MM = 4.0                            # depends on the stepper/needle hub

# backlit gear letters: see-through, one LED behind each (added v2)
GEAR_Y, GEAR_DX, GEAR_FS = -108.0, 36.0, 34.0  # P R N D between BRIGHT LIGHTS and the odometer
PREVIEW_GEAR = "D"                             # lit in the preview; the other glows are hidden

# message ring (added v3): a ring behind the face, turned by a stepper, shows one word
# through the window where SAFETY FIRST was printed. Words sit MSG_STEP apart on the ring.
R_MSG = 379.5                                  # text baseline, as SAFETY FIRST on the original
MSG_WIN = (75.5, 104.5, 372.0, 404.0)          # a1, a2, r inner, r outer
MSG_STEP = 32.0                                # keeps the neighbouring words hidden
MESSAGES = [("SAFETY FIRST", "red"), ("READY", "green"), ("CHARGING", "yellow"),
            ("POWER LIMITED", "amber"), ("SERVICE", "red")]
PREVIEW_MSG = 0                                # index shown through the window in the draft

# modes sheet (added v7): the dash in each message-ring state, drawn below the notes.
# (title, MESSAGES index, lit gear or None). Gears are spread so every letter shows lit
# somewhere (v8). Needles stay put.
DASH_STATES = [("Off", 0, "P"), ("Ready", 1, "P"), ("Charging", 2, "N"),
               ("Power limited", 3, "D"), ("Service", 4, "R")]
STATES_K = 0.48                                # scale of each copy, two to a row
# ---- palette (factory-new, sampled from the photo and cleaned up) ----------
FACE, DIAL, WINDOW = "#B8B39E", "#8E8D74", "#8C8763"
LINE, CREAM, RED, DARK = "#ECE9DC", "#EFEBDD", "#A8332B", "#3B362D"
LETTER = "#4A463C"
GLOW = {"white": ("#FFC768", "#FFF6E0")}      # (halo, core)
MSG_INK = {"red": RED, "green": "#3D7A45", "yellow": "#EBC026", "amber": "#D9641A"}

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


def lit_legends():
    """(x, y, text, font size, font, sx, letter-spacing, lit colour) for every backlit legend."""
    return [((i - 1.5) * GEAR_DX, GEAR_Y, g, GEAR_FS, DECO_FONT, WORD_SX, 0, "white")
            for i, g in enumerate("PRND")]


def lit_text(x, y, s, fs, font, sx, ls, layers):
    """Text centred on (x, y) drawn once per (attributes) entry in layers, back to front."""
    common = f'font-family="{font}" font-size="{f(fs)}" letter-spacing="{ls}" text-anchor="middle"'
    body = "".join(f'<text {common} {a}>{s}</text>' for a in layers)
    return f'<g transform="translate({f(x)},{f(y + 0.34 * fs)}) scale({sx},1)">{body}</g>'


def dot(cx, cy, r):
    o = 0.28 * r
    return (f'<circle cx="{f(cx + o)}" cy="{f(cy + o)}" r="{f(r)}" fill="{RED}" opacity="0.75"/>'
            f'<circle cx="{f(cx)}" cy="{f(cy)}" r="{f(r)}" fill="{CREAM}" stroke="{DARK}" '
            f'stroke-width="0.5"/>')


# ---- layers -----------------------------------------------------------------
def holes():
    """Every opening through the face plate, as (path, label)."""
    out = []
    for name, (a1, a2) in WIN.items():
        out.append((sector(a1, a2, R_OB_I + LINE_W / 2, R_OB_O - LINE_W / 2), f"window {name}"))
    for (x, y, w, h, _), lab in ((ODO_TOTAL, "odometer"), (ODO_TRIP, "trip odometer")):
        out.append((rrect(x, y, w, h, 2.5), lab))
    lx, ly, lw, lh = LAMP
    out.append((rrect(lx - lw / 2, ly - lh / 2, lw, lh, lh / 2), "bright-lights lens"))
    out.append((circle_path(0, 0, PIVOT_HOLE_MM / S / 2), "speedometer pivot"))
    out.append((sector(*MSG_WIN), "window message ring"))
    return out


def plate_outline():
    return rrect(-OPEN_X, OPEN_TOP, 2 * OPEN_X, OPEN_BOT - OPEN_TOP, OPEN_R)


def layer_back():
    """Scale plates behind the windows: the needles run between these and the face."""
    o = []
    grow = 8.0
    for name, (a1, a2) in WIN.items():
        o.append(f'<path d="{sector(a1 - 3, a2 + 3, R_OB_I - grow, R_OB_O + grow)}" fill="{WINDOW}"/>')
        for a, r, big in SCALE_DOTS[name]:
            x, y = P(a, r)
            o.append(dot(x, y, 5.6 if big else 3.0))
    for x, y, w, h, _ in (ODO_TOTAL, ODO_TRIP):
        o.append(f'<rect x="{f(x - 4)}" y="{f(y - 4)}" width="{f(w + 8)}" height="{f(h + 8)}" fill="#1E1C18"/>')
    lx, ly, lw, lh = LAMP
    o.append(f'<rect x="{f(lx - lw / 2 - 3)}" y="{f(ly - lh / 2 - 3)}" width="{f(lw + 6)}" height="{f(lh + 6)}" fill="#2A2E3A"/>')
    return "\n".join(o)


def layer_face():
    o = []
    face_d = plate_outline() + " " + " ".join(p for p, _ in holes())
    o.append(f'<path d="{face_d}" fill="{FACE}" fill-rule="evenodd"/>')
    # dial fill keeps the holes that fall inside it, then the band outlines
    inner = " ".join(p for p, lab in holes() if not lab.startswith("window"))
    o.append(f'<path d="{d_shape(R_DIAL, Y_BAND)} {inner}" fill="{DIAL}" fill-rule="evenodd"/>')
    for d in (d_shape(R_DIAL, Y_BAND), horseshoe(R_NB_O, R_NB_I, Y_BAND),
              horseshoe(R_OB_O, R_OB_I, Y_BAND), d_shape(R_FRAME, Y_FRAME)):
        o.append(f'<path d="{d}" fill="none" stroke="{LINE}" stroke-width="{LINE_W}" stroke-linejoin="round"/>')
    # speedometer dots every 5 mph, 1.5 deg per mph
    for i in range(25):
        x, y = P(i * 7.5, R_DOTS)
        o.append(dot(x, y, DOT_BIG if i % 2 == 0 else DOT_SMALL))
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
    o.append(deco_text(458, -198.5, "Regen kW", W, font=DECO_FONT, sx=WORD_SX))
    o.append(deco_text(444, -162.5, "75", W))
    o.append(deco_text(456.5, -80, "0", W))
    o.append(deco_text(460.7, -11, "75", W))
    # backlit gear letters, unlit: they read like the printed BRIGHT LIGHTS
    o.append('<g id="Lit_legends">')
    o += [lit_text(x, y, s, fs, font, sx, ls, [f'fill="{LETTER}"'])
          for x, y, s, fs, font, sx, ls, _ in lit_legends()]
    o.append('</g>')
    # arced caption (SAFETY FIRST is on the message ring since v3)
    o.append(f'<path id="brightArc" d="M-150,-137.3 A420,420 0 0 1 150,-137.3" fill="none"/>')
    o.append(f'<text font-family="{SANS_FONT}" font-size="18.5" letter-spacing="1.2" fill="{LETTER}">'
             f'<textPath xlink:href="#brightArc" startOffset="50%" text-anchor="middle">BRIGHT LIGHTS</textPath></text>')
    return "\n".join(o)


def layer_cut():
    st = f'fill="none" stroke="#FF0000" stroke-width="{f(0.1 / S)}"'
    o = [f'<path d="{plate_outline()}" {st}/>']
    o += [f'<path d="{p}" {st}><title>{lab}</title></path>' for p, lab in holes()]
    return "\n".join(o)


def layer_preview(gear=PREVIEW_GEAR):
    """Not printed: needles, cap, odometer drums and lit gear so the draft reads like the dash."""
    o = []
    # glow over each gear letter; only gear shows, the rest are display="none"
    for x, y, s, fs, font, sx, ls, c in lit_legends():
        halo, core = GLOW[c]
        hide = "" if s == gear else ' display="none"'
        o.append(f'<g id="lit_{s.replace(" ", "_")}"{hide}>' + lit_text(x, y, s, fs, font, sx, ls, [
            f'fill="none" stroke="{halo}" stroke-width="{f(0.6 * fs)}" stroke-linejoin="round" opacity="0.15"',
            f'fill="{halo}" stroke="{halo}" stroke-width="{f(0.3 * fs)}" stroke-linejoin="round" opacity="0.55"',
            f'fill="{core}"']) + '</g>')
    # small needles at mid-scale, drawn radial (real pivots are still open)
    for name, a in (("motor", 11.7), ("charge", 46.3), ("battc", 133.7), ("power", 168.5)):
        x1, y1 = P(a, R_OB_I - 2)
        x2, y2 = P(a, R_OB_O - 6)
        o.append(f'<line x1="{f(x1)}" y1="{f(y1)}" x2="{f(x2)}" y2="{f(y2)}" stroke="{CREAM}" stroke-width="5" stroke-linecap="round"/>')
    # odometer drums
    for x, y, w, h, n in (ODO_TOTAL, ODO_TRIP):
        cw = w / n
        for i in range(n):
            last = (i == n - 1) and n == 4      # trip meter shows tenths
            o.append(f'<rect x="{f(x + i * cw + 0.8)}" y="{f(y)}" width="{f(cw - 1.6)}" height="{f(h)}" fill="{"#2B2925" if last else "#E9E6DA"}"/>')
            o.append(f'<text x="{f(x + (i + 0.5) * cw)}" y="{f(y + h * 0.8)}" font-family="Arial, sans-serif" font-size="{f(h * 0.85)}" text-anchor="middle" fill="{"#E9E6DA" if last else "#1E1C18"}">0</text>')
    # edge of the message window, so it reads as an opening
    o.append(f'<path d="{sector(*MSG_WIN)}" fill="none" stroke="{DARK}" stroke-width="1.5" opacity="0.5"/>')
    # speedometer needle at 0 mph, with its open loop and the red cap
    o.append(f'<path d="M-212,0 L-100,-2.2 L-100,2.2 Z" fill="{CREAM}"/>')
    o.append(f'<rect x="-104" y="-8.5" width="72" height="17" rx="8.5" fill="none" stroke="{CREAM}" stroke-width="4.5"/>')
    o.append(f'<circle r="32.5" fill="{CREAM}" stroke="{DARK}" stroke-width="0.8"/><circle r="25" fill="#A6443B"/>')
    return "\n".join(o)


def layer_message_ring(msg=PREVIEW_MSG):
    """Behind everything: the ring of words, turned so MESSAGES[msg] shows through the window.
    Clipped to the plate in the drawing; the real ring runs on behind the dash below it."""
    ri, ro = MSG_WIN[2] - 8, MSG_WIN[3] + 8
    o = [f'<path d="{circle_path(0, 0, ro)} {circle_path(0, 0, ri)}" fill="{FACE}" fill-rule="evenodd"/>']
    for i, (s, ink) in enumerate(MESSAGES):
        a = 90 - i * MSG_STEP
        o.append(f'<path id="msgArc{i}" d="M{pt(P(a - 40, R_MSG))} A{f(R_MSG)},{f(R_MSG)} 0 0 1 '
                 f'{pt(P(a + 40, R_MSG))}" fill="none"/>')
        o.append(f'<text font-family="{SANS_FONT}" font-size="22" letter-spacing="1.5" fill="{MSG_INK[ink]}">'
                 f'<textPath xlink:href="#msgArc{i}" startOffset="50%" text-anchor="middle">{s}</textPath></text>')
    return (f'<clipPath id="plateClip"><path d="{plate_outline()}"/></clipPath>\n'
            f'<g clip-path="url(#plateClip)"><g transform="rotate({f(msg * MSG_STEP)})">\n'
            + "\n".join(o) + "\n</g></g>")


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
        f"1937 Buick Special faceplate, EV legends: DRAFT {VERSION}",
        f"Plate {PLATE_W_MM:.1f} x {PLATE_H_MM:.1f} mm (cut size). Face measured on the car: 250.8 x 136.5 mm.",
        "Artwork traced from one angled photo; arcs assumed concentric on the speedometer pivot. Check on the car before cutting.",
        "Groups: Face print, Scale plates (behind windows), Cut lines (red), Preview (not printed), Construction (blue).",
        "Gear letters P R N D: see-through, one LED behind each. Preview shows D lit.",
        f"Message ring behind the top window: SAFETY FIRST, READY, CHARGING, POWER LIMITED, SERVICE, {MSG_STEP:.0f} deg apart.",
        "Text is live (Bodoni MT Black, Bahnschrift): convert to outlines before sending out.",
        "Open: small-needle pivot points, pivot hole size, message-ring drive, fit under the bezel.",
    ]
    return "\n".join(
        f'<text x="{f(-OPEN_X)}" y="{f(y0 + i * 6.5 * mm)}" font-family="Arial, sans-serif" '
        f'font-size="{f(4.2 * mm)}" fill="#333">{t}</text>' for i, t in enumerate(lines))


def suffix_ids(svg, sfx):
    """Rename every id and reference in an SVG fragment so several copies can share one file."""
    svg = re.sub(r'id="([^"]+)"', rf'id="\1_{sfx}"', svg)
    svg = re.sub(r'url\(#([^)]+)\)', rf'url(#\1_{sfx})', svg)
    return re.sub(r'href="#([^"]+)"', rf'href="#\1_{sfx}"', svg)


def layer_states(y0):
    """Not printed: a scaled copy of the dash per DASH_STATES entry, two to a row with the
    last one centred if it is alone. Returns (svg, height used)."""
    mm, k = 1 / S, STATES_K
    w, h = 2 * OPEN_X * k, (OPEN_BOT - OPEN_TOP) * k
    gap = 2 * OPEN_X - 2 * w
    row = h + 14 * mm
    txt = f'font-family="Arial, sans-serif" fill="#333"'
    o = [f'<text x="{f(-OPEN_X)}" y="{f(y0)}" {txt} font-size="{f(5 * mm)}">'
         f'Modes: message ring and gear letter in each state (preview, not printed, {k * 100:.0f} % scale)</text>']
    for i, (title, msg, gear) in enumerate(DASH_STATES):
        col, r = i % 2, i // 2
        alone = col == 0 and i == len(DASH_STATES) - 1
        x = -w / 2 if alone else -OPEN_X + col * (w + gap)
        y = y0 + 6 * mm + r * row
        body = "\n".join(f'<g id="{n}">\n{c}\n</g>' for n, c in (
            ("Message_ring", layer_message_ring(msg)), ("Scale_plates", layer_back()),
            ("Face_print", layer_face()), ("Preview_not_printed", layer_preview(gear))))
        o.append(f'<g transform="translate({f(x + OPEN_X * k)},{f(y - OPEN_TOP * k)}) scale({k})">\n'
                 f'{suffix_ids(body, f"s{i + 1}")}\n</g>')
        lit = f"{gear} lit" if gear else "no gear lit"
        o.append(f'<text x="{f(x)}" y="{f(y + h + 6 * mm)}" {txt} font-size="{f(4.2 * mm)}">'
                 f'{i + 1}. {title}: {MESSAGES[msg][0]}, {lit}</text>')
    rows = (len(DASH_STATES) + 1) // 2
    return "\n".join(o), 6 * mm + rows * row


def build():
    layers = [
        ("Message_ring", layer_message_ring()),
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
    states_y = note_y + 62 / S
    states, states_h = layer_states(states_y)
    h = states_y + states_h - y0
    body += f'\n<g id="Notes">\n{notes(note_y)}\n</g>'
    body += f'\n<g id="Modes_not_printed">\n{states}\n</g>'
    return (f'<svg xmlns="http://www.w3.org/2000/svg" '
            f'xmlns:xlink="http://www.w3.org/1999/xlink" '
            f'width="{w * S:.2f}mm" height="{h * S:.2f}mm" viewBox="{f(x0)} {f(y0)} {f(w)} {f(h)}">\n'
            f'<title>1937 Buick Special faceplate draft {VERSION}</title>\n'
            f'<rect x="{f(x0)}" y="{f(y0)}" width="{f(w)}" height="{f(h)}" fill="#FFFFFF"/>\n'
            f'{body}\n</svg>\n')


if __name__ == "__main__":
    with open(sys.argv[2], "w", encoding="utf-8") as fh:
        fh.write(build())
