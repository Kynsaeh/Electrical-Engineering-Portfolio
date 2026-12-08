"""Black Moon dash concept sketches on the Aozora Technical Sketch sheet (ISO A3).

Drawing AZR-BMOON-TS-001, three sheets:
  sheet 1  Main EV page: the whole 800 x 480 AEM CD-7 screen with the five-window strip lit.
  sheet 2  Windows and MODE selections: each window on its own, then the five MODE states.
  sheet 3  Lit states and alarm page: power bar drive / regen / limit, charge normal / low /
           charging, HV READY off / on, and the alarm takeover.

Geometry, colours and type come from the Black Moon dash design (tokens and component notes,
October 2026). The sheet, strip and fonts come from the Aozora brand kit, which lives in the
company's private Aozora-EE/Aozora-Internal repo, checked out inside this portfolio at
Projects/Personal-Builds/01-Projects/Aozora and git-ignored there; this script imports
Brand/Tools/make_sketch_sheet.py from that folder (override with the AOZORA_DIR environment
variable) and only draws the content.

Run from anywhere:
  python "Projects/Professional-Projects/Wingho-Concordia-II-Black-Moon-EV-Conversion/Dash-Design/Tools/make_dash_sketches.py"
Then print the HTML wrappers to PDF with headless Edge (see the Aozora Brand Kit, section 6).
"""
import os, sys, importlib.util

HERE = os.path.dirname(os.path.abspath(__file__))
PORTFOLIO = os.path.abspath(os.path.join(HERE, "..", "..", "..", "..", ".."))
AOZORA = os.environ.get("AOZORA_DIR", os.path.join(PORTFOLIO, "Projects", "Personal-Builds", "01-Projects", "Aozora"))   # the private brand-kit repo, checked out in the tree and git-ignored
OUT = os.path.abspath(os.path.join(HERE, "..", "Sketches"))
os.makedirs(OUT, exist_ok=True)

spec = importlib.util.spec_from_file_location("sketch", os.path.join(AOZORA, "Brand", "Tools", "make_sketch_sheet.py"))
sk = importlib.util.module_from_spec(spec); spec.loader.exec_module(sk)
NAVY, INK2, GOLD_DEEP, esc, label, line = sk.NAVY, sk.INK2, sk.GOLD_DEEP, sk.esc, sk.label, sk.line
NOTE = sk.DRAFT_FONT                                   # osifont: the sheet's own drafting lettering

# ---- dash design tokens (Black Moon Dash, tokens.json) -------------------------------------
VOID = "#000000"; TRIM = "#e8b42c"; LEGEND = "#ff5a36"; AMBER = "#ffb000"; AMBER_DIM = "#b87a00"
GHOST = "#2a1a00"; RULE = "#4a3000"; RED = "#ff3b1f"; RED_DEEP = "#5a0a03"; CYAN = "#38e1ff"; HOT = "#fff1cc"
DISPLAY = "Bahnschrift, Michroma, sans-serif"          # panel print (legends, units, scale marks)
MONO = "Consolas, 'Share Tech Mono', monospace"        # lit readouts
GLOW = ' filter="url(#glow)"'

P_MPH = "M68,164 H190 Q204,164 204,178 V302 Q204,316 190,316 H28 Z"
P_BAR = ("M228,164 H312 Q324,176 336,164 H418 Q430,176 442,164 H512 A31,31 0 0 1 512,226 H442 Q430,214 418,226 "
         "H336 Q324,214 312,226 H228 Q214,226 214,212 V178 Q214,164 228,164 Z")
P_MODE = "M567,164 H732 L772,316 H567 Q553,316 553,302 V178 Q553,164 567,164 Z"
P_ALARM = "M68,164 H732 L772,316 H28 Z"
TRIM_ATTR = f'fill="none" stroke="{TRIM}" stroke-width="4" stroke-linejoin="round" stroke-linecap="round"'
MODES = [("RANGE", 190), ("PACK", 216), ("CELL", 242), ("MOTOR", 268), ("12V", 294)]
UNITS = {"RANGE": "MI", "PACK": "V", "CELL": "°F", "MOTOR": "°F", "12V": "V"}
BBOX = {"mph": (28, 164, 204, 316), "power": (214, 164, 543, 226), "charge": (214, 236, 474, 316),
        "hv": (484, 262, 543, 316), "mode": (553, 164, 772, 316)}

DEFS = ('<defs><filter id="glow" x="-40%" y="-40%" width="180%" height="180%">'
        '<feGaussianBlur in="SourceGraphic" stdDeviation="2.2" result="b"/>'
        '<feMerge><feMergeNode in="b"/><feMergeNode in="SourceGraphic"/></feMerge></filter></defs>')

# ---- panel drawing, in screen pixels -------------------------------------------------------
def ptext(x, y, s, font, size, fill, anchor="start", ls=0, glow=False):
    return (f'<text x="{x}" y="{y}" font-family="{font}" font-size="{size}" fill="{fill}" '
            f'text-anchor="{anchor}" letter-spacing="{ls}"{GLOW if glow else ""}>{esc(s)}</text>')

def legend(s, x, y, anchor="start"):
    return ptext(x, y, s, DISPLAY, 12, LEGEND, anchor, ls=1)

def w_mph(speed=None, gear=None):
    o = [f'<path d="{P_MPH}" {TRIM_ATTR}/>', legend("MPH", 78, 186)]
    for g, x in zip("PRND", (154, 166, 178, 190)):
        on = g == gear
        o.append(ptext(x, 188, g, MONO, 16, AMBER if on else GHOST, "middle", glow=on))
    o.append(ptext(194, 302, "888", MONO, 84, GHOST, "end", ls=-1))
    if speed is not None:
        o.append(ptext(194, 302, str(speed), MONO, 84, AMBER, "end", ls=-1, glow=True))
    return "".join(o)

def w_power(lit=0, kind="drive"):
    o = [f'<path d="{P_BAR}" {TRIM_ATTR}/>',
         ptext(224, 200, "0", DISPLAY, 12, TRIM, "middle"), ptext(524, 200, "kW", DISPLAY, 12, TRIM, "middle")]
    for i in range(31):
        x = 234 + i * 9; on = i < lit; red = i >= 26
        if not on:
            o.append(f'<rect x="{x}" y="175" width="6" height="40" fill="{RED_DEEP if red else GHOST}"/>')
            continue
        col = AMBER
        if kind == "regen": col = CYAN
        elif kind == "limit" or red: col = RED
        elif i == lit - 1: col = HOT
        o.append(f'<rect x="{x}" y="175" width="6" height="40" fill="{col}"{GLOW}/>')
    return "".join(o)

def w_charge(soc=None, charging=False):
    o = [f'<rect x="214" y="236" width="260" height="80" rx="14" {TRIM_ATTR}/>', legend("CHARGE", 226, 256)]
    n = 0 if soc is None else round(soc / 10); low = soc is not None and soc < 20
    col = CYAN if charging else (RED if low else AMBER)
    for i in range(10):
        x = 226 + i * 13
        if i < n: o.append(f'<rect x="{x}" y="276" width="10" height="20" fill="{col}"{GLOW}/>')
        else: o.append(f'<rect x="{x}" y="276" width="10" height="20" fill="{GHOST}"/>')
    o.append(ptext(428, 304, "888", MONO, 36, GHOST, "end"))
    if soc is not None:
        o.append(ptext(428, 304, str(soc), MONO, 36, RED if (low and not charging) else AMBER, "end", glow=True))
    o.append(ptext(434, 304, "%", DISPLAY, 12, AMBER_DIM, ls=1))
    return "".join(o)

def w_hv(ready=False):
    o = [f'<rect x="484" y="262" width="59" height="54" rx="12" {TRIM_ATTR}/>', legend("HV", 513, 281, "middle"),
         ptext(513, 303, "READY", MONO, 13, CYAN if ready else GHOST, "middle", glow=ready)]
    return "".join(o)

def mode_edge(y): return 732 + (y - 164) * 40 / 152 - 12

def w_mode(mode=None, value=None):
    o = [f'<path d="{P_MODE}" {TRIM_ATTR}/>', legend("MODE", 565, 302),
         f'<circle cx="628" cy="297" r="8" fill="none" stroke="{RULE}" stroke-width="2"/>']
    for n, y in MODES:
        o.append(legend(n, round(mode_edge(y)), y, "end"))
        if n == mode:                                  # the pip marks the active legend
            px = round(mode_edge(y) - len(n) * 8.6 - 12)
            o.append(f'<rect x="{px}" y="{y - 9}" width="6" height="6" fill="{AMBER}"{GLOW}/>')
    o.append(ptext(660, 246, "888", MONO, 48, GHOST, "end"))
    if value is not None:
        o.append(ptext(660, 246, str(value), MONO, 48, AMBER, "end", glow=True))
        o.append(ptext(600, 266, UNITS[mode], DISPLAY, 12, AMBER_DIM, ls=1))
    return "".join(o)

def screen():
    return f'<rect x="0" y="0" width="800" height="480" fill="{VOID}"/><rect x="0.5" y="0.5" width="799" height="479" fill="none" stroke="{RULE}" stroke-width="1"/>'

def main_page(speed=64, gear="D", kw=90, soc=78, charging=False, ready=True, mode="RANGE", value=186):
    if kw < 0: bar = w_power(round(-kw / 60 * 31), "regen")
    else: bar = w_power(round(kw / 200 * 31), "limit" if kw >= 190 else "drive")
    return screen() + w_mph(speed, gear) + bar + w_charge(soc, charging) + w_hv(ready) + w_mode(mode, value)

def alarm_page():
    o = [screen(), f'<path d="{P_ALARM}" fill="{RED_DEEP}" stroke="{RED}" stroke-width="4" stroke-linejoin="round"/>',
         ptext(400, 222, "WARNING", DISPLAY, 32, RED, "middle", ls=4, glow=True),
         ptext(400, 262, "CELL TEMP 131 °F", MONO, 22, HOT, "middle"),
         ptext(400, 292, "POWER LIMITED · PULL OVER SAFELY", MONO, 22, AMBER, "middle"),
         ptext(28, 352, "MPH", DISPLAY, 12, AMBER_DIM, ls=1), ptext(78, 358, "64", MONO, 36, AMBER, glow=True),
         ptext(772, 352, "PRESS MODE TO ACKNOWLEDGE", DISPLAY, 12, AMBER_DIM, "end", ls=1)]
    return "".join(o)

# ---- placing pixels on the millimetre sheet ------------------------------------------------
def place(px_svg, X, Y, s, ox=0, oy=0):
    """Draw pixel-space SVG so that pixel (ox, oy) lands at sheet point (X, Y) mm, at s mm per px."""
    return f'<g transform="translate({X - ox*s:.3f} {Y - oy*s:.3f}) scale({s:.4f})">{px_svg}</g>'

def tile(px_svg, X, Y, s, bbox, pad=10):
    """A window on its own black tile: `bbox` in px lands with its top-left at (X, Y)."""
    x0, y0, x1, y1 = bbox
    bg = (f'<rect x="{x0-pad}" y="{y0-pad}" width="{x1-x0+2*pad}" height="{y1-y0+2*pad}" rx="{pad}" fill="{VOID}"/>')
    return place(bg + px_svg, X, Y, s, x0, y0)

# annotation helpers (notes, balloons, leaders, dimensions, heading) are shared from the Aozora sheet module
note, notes, balloon, leader, dim_h, dim_v, heading = sk.note, sk.notes, sk.balloon, sk.leader, sk.dim_h, sk.dim_v, sk.heading

# ---- the three sheets ----------------------------------------------------------------------
def common_fields(no, title, sheet_no):
    # One drawing number for the dash concept; its three sheets are 1 OF 3 to 3 OF 3.
    return dict(project="BLACK MOON EV", subproject="WINGHO CONCORDIA II CONVERSION", title=title,
                client="Electric Supercar", dwg="BMOON-TS-001", date="2026-11-08", rev="A", scale="NTS",
                sheet=f"{sheet_no} OF 3", units="mm", drawn="Bradley Lim", drawn_date="2026-11-08")

def sheet_001():
    s = 0.36; X, Y = 22, 34; W, H = 800 * s, 480 * s
    o = [DEFS, heading("BLACK MOON DASH · MAIN EV PAGE",
                       "AEM CD-7 / CD-7L · 800 × 480 PX · PANEL STRIP LETTERBOXED AT Y 160–320 · DRAWN AT 0.36 MM PER PX · PX VALUES ARE SCREEN PIXELS")]
    o.append(place(main_page(), X, Y, s))
    o.append(dim_h(X, X + W, Y - 5, "800 PX", Y))
    o.append(dim_v(Y, Y + H, X - 6, "480 PX", X))
    xr = X + W + 7
    o.append(dim_v(Y, Y + 160 * s, xr, "160", X + W))
    o.append(dim_v(Y + 160 * s, Y + 320 * s, xr, "160 STRIP", X + W))
    o.append(dim_v(Y + 320 * s, Y + H, xr, "160", X + W))
    # balloons under the screen, leaders up to each window's bottom edge
    by = Y + H + 7
    for n, key in enumerate(("mph", "power", "charge", "hv", "mode"), 1):
        x0, y0, x1, y1 = BBOX[key]
        bx = X + (x0 + x1) / 2 * s; ty = Y + y1 * s
        if key == "power": ty = Y + 226 * s; bx = X + 300 * s
        o.append(leader(bx, by - 2.6, bx, ty))
        o.append(balloon(bx, by, n))
    # key
    ky = by + 9
    items = [("MPH WINDOW", "Speed, three digits, amber over an unlit 888 ghost (Consolas 84 px). Gear P R N D top right: active letter amber, the rest ghost."),
             ("POWER BAR", "31 segments × 6 px, 3 px gaps. Drive power amber, leading segment hot. Regen fills cyan. Segments 27–31 red (above continuous rating)."),
             ("CHARGE WINDOW", "State of charge: 10 segments of 10 % and the percent (36 px). Red under 20 %. Cyan while plugged in and charging."),
             ("HV BOX", "READY lights cyan when the contactors are closed and the car will move. Unlit ghost otherwise. Never amber or red."),
             ("MODE WINDOW", "One value at a time: RANGE (MI), PACK (V), CELL (°F), MOTOR (°F), 12V (V). Amber pip marks the active legend. Ring = MODE button.")]
    for i, (h, body) in enumerate(items):
        yy = ky + i * 10.5
        o.append(balloon(17, yy - 0.8, i + 1, 2.3))
        o.append(note(22, yy, h, 2.0, NAVY, ls=0.3))
        # wrap the body by hand at about 95 characters
        words = body.split(); lines = []; cur = ""
        for w in words:
            if len(cur) + len(w) + 1 > 98: lines.append(cur); cur = w
            else: cur = (cur + " " + w).strip()
        lines.append(cur)
        o.append(notes(22, yy + 3.4, lines, 1.6, 2.9, INK2))
    # general notes, right column
    gx = 232; gy = ky
    o.append(note(gx, gy, "PRINT IS STATIC, LIGHT IS LIVE", 2.0, NAVY, ls=0.3))
    o.append(notes(gx, gy + 3.4, ["Outlines trim yellow #E8B42C, 4 px, round joins, 14 px corners.",
                                   "Legends red-orange #FF5A36, Bahnschrift 12 px. Never move or glow.",
                                   "Readings amber #FFB000. Regen, charging, READY cyan #38E1FF.",
                                   "Limits, low charge and faults red #FF3B1F. Black #000 is the panel face."], 1.6, 2.9, INK2))
    gy2 = gy + 18
    o.append(note(gx, gy2, "BUILD IN AEM DASHDESIGN", 2.0, NAVY, ls=0.3))
    o.append(notes(gx, gy2 + 3.4, ["DashDesign has no custom fonts: all lettering is baked into PNG layers",
                                    "(background.png + image sets switched by channel). MODE value is the",
                                    "only numeric field: right-aligned x 660, baseline y 246, amber."], 1.6, 2.9, INK2))
    gy3 = gy2 + 15.5
    o.append(note(gx, gy3, "CHANNELS (CAN, VCU275 / BMS / INVERTER)", 2.0, NAVY, ls=0.3))
    o.append(notes(gx, gy3 + 3.4, ["Vehicle speed, gear, motor kW (negative = regen), SOC %, HV ready,",
                                    "charging, pack V, highest cell °F, motor °F, 12 V battery."], 1.6, 2.9, INK2))
    f = common_fields(1, "DASH · MAIN EV PAGE", 1)
    return sk.sheet(420, 297, False, "A3", "".join(o), f, notice=sk.NOTICE_PORTFOLIO), "AZR-BMOON-TS-001-1_Dash-Main-EV-Page_A3"

def caption(x, y, head, coords):
    return note(x, y, head, 2.0, NAVY, ls=0.3) + note(x, y + 3.2, coords, 1.5, INK2)

def sheet_002():
    s = 0.5
    o = [DEFS, heading("BLACK MOON DASH · WINDOWS AND MODE SELECTIONS",
                       "EACH WINDOW ON ITS OWN AT 0.5 MM PER PX · POSITIONS ARE PIXEL COORDINATES ON THE 800 × 480 CANVAS · BALLOON NUMBERS MATCH SHEET 1")]
    # row 1
    o.append(caption(22, 31, "1  MPH WINDOW · SPEED AND GEAR", "x 28–204 · y 164–316 · left edge slants (28,316) to (68,164)"))
    o.append(tile(w_mph(64, "D"), 22, 40, s, BBOX["mph"]))
    o.append(caption(124, 31, "2  POWER BAR · DRIVE AND REGEN", "x 214–543 · y 164–226 · pinches at x 324 and 430 · 31 px cap radius"))
    o.append(tile(w_power(14, "drive"), 124, 40, s, BBOX["power"]))
    o.append(caption(302, 31, "4  HV", "x 484–543 · y 262–316"))
    o.append(tile(w_hv(True), 302, 40, s, BBOX["hv"]))
    # row 2
    o.append(caption(124, 83, "3  CHARGE WINDOW · STATE OF CHARGE", "x 214–474 · y 236–316 · segments x 226–353, y 276–296 · percent right-aligned x 428"))
    o.append(tile(w_charge(78), 124, 92, s, BBOX["charge"]))
    o.append(caption(22, 134, "5  MODE WINDOW · ONE VALUE, FIVE LEGENDS", "x 553–772 · y 164–316 · right edge slants (732,164) to (772,316)"))
    o.append(tile(w_mode("RANGE", 186), 22, 146, s, BBOX["mode"]))
    # window notes beside MODE
    nx, ny = 145, 154
    o.append(note(nx, ny, "WHAT EACH WINDOW CARRIES", 2.0, NAVY, ls=0.3))
    o.append(notes(nx, ny + 3.6, [
        "1  Speed 0–199 mph and the gear letter. In R the speed stays visible.",
        "2  Each segment is a share of peak motor kW. Drive from the left in amber, regen from the left in cyan,",
        "   scaled to peak regen kW. Last five segments sit above the continuous rating and light red.",
        "3  SOC in 10 % steps plus the exact percent. Both turn red under 20 %; lit segments cyan while charging.",
        "4  READY: contactors closed, drive enabled. Cyan only, so it never reads as a warning.",
        "5  MODE button steps RANGE → PACK → CELL → MOTOR → 12V. Pip marks the active legend; unit shows under the value.",
        "   Values turn red at caution thresholds: RANGE < 30 mi, CELL ≥ 113 °F, 12V < 12.0 V, PACK and MOTOR per spec."], 1.6, 3.0, INK2))
    # row 3: the five MODE selections
    s3 = 0.28
    o.append(note(22, 232, "5  MODE SELECTIONS · THE SAME WINDOW IN EACH OF ITS FIVE STATES", 2.0, NAVY, ls=0.3))
    states = [("RANGE", 186, "RANGE · 186 MI · miles left"), ("PACK", 352, "PACK · 352 V · HV pack"),
              ("CELL", 88, "CELL · 88 °F · hottest cell"), ("MOTOR", 142, "MOTOR · 142 °F"), ("12V", "13.8", "12V · 13.8 V · auxiliary")]
    for i, (m, v, cap) in enumerate(states):
        x = 22 + i * 68
        o.append(tile(w_mode(m, v), x, 237, s3, BBOX["mode"]))
        o.append(note(x, 237 + 152 * s3 + 6.5, cap, 1.6, INK2))
    f = common_fields(2, "DASH · WINDOWS & MODES", 2)
    return sk.sheet(420, 297, False, "A3", "".join(o), f, notice=sk.NOTICE_PORTFOLIO), "AZR-BMOON-TS-001-2_Dash-Windows-and-Modes_A3"

def sheet_003():
    s = 0.5
    o = [DEFS, heading("BLACK MOON DASH · LIT STATES AND ALARM PAGE",
                       "HOW THE SAME PRINT READS IN EACH STATE · WINDOWS AT 0.5 MM PER PX · ALARM PAGE AT 0.2 MM PER PX")]
    # power bar states
    o.append(note(22, 29, "2  POWER BAR STATES", 2.0, NAVY, ls=0.3))
    for i, (lit, kind, cap) in enumerate([(14, "drive", "DRIVE · 90 kW of 200 kW peak · 14 segments amber, leading segment hot"),
                                          (16, "regen", "REGEN · −30 kW of 60 kW peak regen · 16 segments cyan, filling from the left"),
                                          (31, "limit", "POWER LIMIT · controller derating · every lit segment red")]):
        y = 36 + i * 46
        o.append(tile(w_power(lit, kind), 22, y, s, BBOX["power"]))
        o.append(note(22, y + 31 + 7.5, cap, 1.6, INK2))
    # charge states
    o.append(note(205, 29, "3  CHARGE STATES", 2.0, NAVY, ls=0.3))
    for i, (soc, chg, cap) in enumerate([(78, False, "78 % · normal · amber"), (15, False, "15 % · under 20 % · red"),
                                         (45, True, "45 % · plugged in and charging · cyan")]):
        y = 36 + i * 56
        o.append(tile(w_charge(soc, chg), 205, y, s, BBOX["charge"]))
        o.append(note(205, y + 40 + 7.5, cap, 1.6, INK2))
    # HV ready
    o.append(note(205, 207, "4  HV READY", 2.0, NAVY, ls=0.3))
    o.append(tile(w_hv(False), 205, 214, s, BBOX["hv"])); o.append(note(205, 214 + 27 + 7.5, "OFF · ghost", 1.6, INK2))
    o.append(tile(w_hv(True), 245, 214, s, BBOX["hv"])); o.append(note(245, 214 + 27 + 7.5, "ON · cyan", 1.6, INK2))
    # alarm page
    sa = 0.2
    o.append(note(22, 181, "6  ALARM PAGE · FULL-SCREEN TAKEOVER IN THE STRIP SILHOUETTE", 2.0, NAVY, ls=0.3))
    o.append(place(alarm_page(), 22, 186, sa))
    o.append(notes(205, 258, ["WARNING in red (CRITICAL for an isolation fault), Bahnschrift 32 px, 4 px tracking.",
                              "Line 1 names the system and the reading: CELL TEMP 131 °F · ISOLATION FAULT ·",
                              "MOTOR TEMP 302 °F · LOW CHARGE · RANGE 9 MI · 12V LOW 11.2 V.",
                              "Line 2, amber, is the consequence: POWER LIMITED · PULL OVER SAFELY.",
                              "Speed stays visible below. Fill flashes at 2 Hz for 3 s, then holds.",
                              "MODE button acknowledges and returns to the main page."], 1.6, 3.0, INK2))
    f = common_fields(3, "DASH · STATES AND ALARM", 3)
    return sk.sheet(420, 297, False, "A3", "".join(o), f, notice=sk.NOTICE_PORTFOLIO), "AZR-BMOON-TS-001-3_Dash-States-and-Alarm_A3"

if __name__ == "__main__":
    for fn in (sheet_001, sheet_002, sheet_003):
        svg, base = fn()
        sk.render(svg, os.path.join(OUT, base), 420, 300)
        print("wrote", base)
