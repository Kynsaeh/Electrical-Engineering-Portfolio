"""Aozora Technical Sketch Template, ISO A3 and A1 (ISO 5457 sheet, mm units).

Right-hand title strip, full height: logo (mark + Aozora), gold bar, ENGINEERING at the top;
open space in the middle; the title-block fields grouped at the bottom (PROJECT / TITLE,
CLIENT, DATE, DWG NO., REV, SIZE, SCALE, SHEET, UNITS, DRAWN / CHECKED / APPROVED).
Lettering in Bahnschrift, the same face as ENGINEERING in the logo.

Outputs SVG masters, PNGs and HTML wrappers for printing to PDF.
Run from the Aozora folder: python Brand/tools/make_sketch_sheet.py .

Other scripts import this module to draw a filled sheet: `sheet(W, H, grid, name, body, fields)`
takes extra SVG for the sketch field (`body`, in mm) and a dict of title-block values
(`fields`: project, subproject, title, client, dwg, date, rev, scale, sheet, units, drawn,
drawn_date, checked, checked_date, approved, approved_date). `render(svg, out_base, W, dpi)`
writes the SVG, PNG and HTML wrapper.
"""
import os, re, sys
import resvg_py

HERE = os.path.dirname(os.path.abspath(__file__))
AOZORA = os.path.abspath(os.path.join(HERE, "..", ".."))                  # the Aozora folder
ROOT = os.path.abspath(sys.argv[1]) if (__name__ == "__main__" and len(sys.argv) > 1) else AOZORA
LOGO_DIR = os.path.join(ROOT, "Brand", "Logo")
FONT_FILE = os.path.join(ROOT, "Brand", "fonts", "osifont.ttf")
OUT = os.path.join(ROOT, "Templates", "Technical-Sketch")

NAVY = "#0a1628"; GOLD = "#c4a882"; GOLD_DEEP = "#8c7150"; GRID = "#b9c8dd"; INK2 = "#5a6b84"; PAPER = "#ffffff"
FONT = "Bahnschrift, 'Bahnschrift Light', Arial, sans-serif"   # same face as ENGINEERING in the logo
PT = 25.4 / 72

def load_svg(name):
    s = open(os.path.join(LOGO_DIR, name), encoding="utf-8").read()
    vb = re.search(r'viewBox="0 0 ([\d.]+) ([\d.]+)"', s)
    inner = s[s.index(">", s.index("<svg")) + 1 : s.rindex("</svg>")]
    return inner, float(vb.group(1)), float(vb.group(2))
HEAD, HW, HH = load_svg("aozora-header-text-navy.svg")
MARK, MKW, MKH = load_svg("aozora-mark-navy.svg")

DRAFT_FONT = "osifont, Consolas, monospace"                             # document band and footer line

def esc(t):
    return str(t).replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")

def label(x, y, text, mm=1.8, fill=NAVY, anchor="start", ls=0.0, font=None):
    """Text with cap height about `mm` millimetres (Bahnschrift caps are ~0.70 em)."""
    return (f'<text x="{x:.2f}" y="{y:.2f}" font-family="{font or FONT}" font-size="{mm/0.70:.3f}" '
            f'fill="{fill}" letter-spacing="{ls:.2f}" text-anchor="{anchor}">{esc(text)}</text>')

def line(x1, y1, x2, y2, w=0.18, c=NAVY):
    return f'<line x1="{x1:.2f}" y1="{y1:.2f}" x2="{x2:.2f}" y2="{y2:.2f}" stroke="{c}" stroke-width="{w}"/>'

def strip(tx0, x1, y0, y1, size_name, big, fields=None):
    """Title strip from x = tx0 to x1, y0 to y1. `fields` fills the title block (blank template if None)."""
    F = fields or {}
    sw = x1 - tx0; L = tx0 + 2.0; R = x1 - 2.0; o = []
    def hl(y, w=0.18): o.append(line(tx0, y, x1, y, w))
    def vl(x, ya, yb, w=0.18): o.append(line(x, ya, x, yb, w))
    # ---- header: logo, bar, ENGINEERING ----
    sc = (sw - 12) / HW
    hh = HH * sc
    o.append(f'<g transform="translate({tx0 + 6:.2f} {y0 + 6:.2f}) scale({sc:.6f})">{HEAD}</g>')
    y = y0 + 6 + hh + 6
    hl(y, 0.35)
    o.append(label(tx0 + sw/2, y + 4.4, "TECHNICAL SKETCH", 2.2, NAVY, anchor="middle", ls=0.4, font=DRAFT_FONT))
    o.append(label(tx0 + sw/2, y + 7.8, "NOT FOR MANUFACTURE", 1.5, INK2, anchor="middle", ls=0.3, font=DRAFT_FONT))
    y += 10; hl(y, 0.35)
    # ---- bottom group ----
    # Row height follows information density: title biggest, drawing number next,
    # short fixed-format fields (date, rev, size, scale, sheet, units) share slim rows.
    rows = [("title", 28 if big else 24), ("client", 10), ("dwg", 7),
            ("date_rev", 6), ("size_scale", 6), ("sheet_units", 6),
            ("drawn", 7), ("checked", 7), ("approved", 7), ("seal", 16 if big else 14)]
    total = sum(h for _, h in rows)
    y = y1 - total
    hl(y, 0.35)
    LAB = 1.5; VAL = 2.5
    mid = tx0 + sw/2
    def cell(x, yy, h, lab, val=None, val_fill=INK2, xr=None):
        if h >= 10:                                  # tall cell: label above, value below
            o.append(label(x + 2, yy + 2.4, lab, LAB, GOLD_DEEP, ls=0.25))
            if val: o.append(label(x + 2, yy + h - 1.7, val, VAL, val_fill))
        else:                                        # slim cell: label and value on one line
            base = yy + h/2 + 0.9
            o.append(label(x + 2, base, lab, LAB, GOLD_DEEP, ls=0.25))
            if val: o.append(label((xr if xr else x + sw/2) - 2, base, val, 2.0, val_fill, anchor="end"))
    for key, h in rows:
        if key == "title":
            cell(tx0, y, h, "PROJECT / TITLE")
            if F.get("project"):                     # filled: project, its descriptor, then the sheet title at the foot
                o.append(label(L, y + 8.6, F["project"], 2.4, NAVY))
                if F.get("subproject"): o.append(label(L, y + 12.4, F["subproject"], 1.6, INK2, ls=0.15))
                o.append(label(L, y + h - 2.6, F.get("title", ""), 2.6, NAVY))
        elif key == "client":
            cell(tx0, y, h, "CLIENT", F.get("client"), NAVY)
        elif key == "dwg":
            # one line: label at the left, the AZR- prefix right after it, the rest written in by hand
            base = y + h/2 + 0.9
            o.append(label(L, base, "DWG NO.", LAB, GOLD_DEEP, ls=0.25))
            if F.get("dwg"): o.append(label(L + 15, base, "AZR-" + F["dwg"], 2.2, NAVY))
            else: o.append(label(L + 15, base, "AZR-", 2.2, INK2))
        elif key == "date_rev":
            vl(mid, y, y + h); cell(tx0, y, h, "DATE", F.get("date"), NAVY, xr=mid)
            cell(mid, y, h, "REV", F.get("rev", "A"), NAVY if F else INK2, xr=x1)
        elif key == "size_scale":
            vl(mid, y, y + h); cell(tx0, y, h, "SIZE", size_name, NAVY, xr=mid)
            cell(mid, y, h, "SCALE", F.get("scale", "NTS"), NAVY if F else INK2, xr=x1)
        elif key == "sheet_units":
            vl(mid, y, y + h); cell(tx0, y, h, "SHEET", F.get("sheet", "1 OF 1"), NAVY if F else INK2, xr=mid)
            cell(mid, y, h, "UNITS", F.get("units", "mm"), NAVY if F else INK2, xr=x1)
        elif key == "seal":
            # the mark, centred at full ink: the seal that closes the strip
            msc = (h - 4) / MKH
            o.append(f'<g transform="translate({mid - MKW*msc/2:.2f} {y + 2:.2f}) scale({msc:.6f})">{MARK}</g>')
        else:
            # approvals: label at the left, room for a name, then a DATE sub-cell, all on one line
            base = y + h/2 + 0.9
            dx = mid                                 # lines up with the REV / SCALE / UNITS column
            o.append(label(L, base, key.upper(), LAB, GOLD_DEEP, ls=0.25))
            if F.get(key): o.append(label(dx - 1.5, base, F[key], 1.4, NAVY, anchor="end"))  # small, so a full name clears the label
            vl(dx, y, y + h, 0.12)
            o.append(label(dx + 2, base, "DATE", LAB, GOLD_DEEP, ls=0.25))
            if F.get(key + "_date"): o.append(label(R, base, F[key + "_date"], 2.0, NAVY, anchor="end"))
        y += h
        if y < y1 - 0.01: hl(y, 0.35 if key in ("title", "dwg", "sheet_units", "approved") else 0.18)
    return "\n".join(o)

# ---- annotation toolkit for filled sheets (all in sheet millimetres) ---------------------
# Sketch-field lettering is osifont (ISO 3098), so the drawing's own notes read differently
# from the Bahnschrift title-block fields.
LIGHT = "#eef1f5"

def note(x, y, text, mm=1.8, fill=NAVY, anchor="start", ls=0.1):
    return label(x, y, text, mm, fill, anchor, ls, font=DRAFT_FONT)

def wrap(text, width_mm, mm):
    """Greedy word wrap for osifont at cap height `mm` (about 0.75 x mm per character)."""
    n = max(8, int(width_mm / (mm * 0.75))); lines = []; cur = ""
    for w in str(text).split():
        if cur and len(cur) + 1 + len(w) > n: lines.append(cur); cur = w
        else: cur = (cur + " " + w).strip()
    return lines + [cur] if cur else lines

def notes(x, y, lines, mm=1.7, lead=None, fill=NAVY, width=None):
    """Lines of notes; with `width` each line is wrapped to that many millimetres first."""
    lead = lead or mm * 1.75
    if width: lines = [l for t in lines for l in (wrap(t, width, mm) or [""])]
    return "".join(note(x, y + i * lead, t, mm, fill) for i, t in enumerate(lines))

def balloon(x, y, n, r=2.6):
    return (f'<circle cx="{x:.2f}" cy="{y:.2f}" r="{r}" fill="#ffffff" stroke="{NAVY}" stroke-width="0.3"/>'
            + label(x, y + 0.9, str(n), 2.2, NAVY, "middle"))

def leader(x1, y1, x2, y2, c=GOLD_DEEP):
    return line(x1, y1, x2, y2, 0.25, c) + f'<circle cx="{x2:.2f}" cy="{y2:.2f}" r="0.55" fill="{c}"/>'

def tick(x, y):                                        # ISO oblique dimension tick
    return line(x - 0.8, y + 0.8, x + 0.8, y - 0.8, 0.3)

def dim_h(x1, x2, y, text, ext_y):
    o = [line(x1, ext_y, x1, y - 1.2, 0.18), line(x2, ext_y, x2, y - 1.2, 0.18), line(x1, y, x2, y, 0.25),
         tick(x1, y), tick(x2, y), note((x1 + x2) / 2, y - 1.1, text, 1.8, NAVY, "middle")]
    return "".join(o)

def dim_v(y1, y2, x, text, ext_x):
    o = [line(ext_x, y1, x + 1.2, y1, 0.18), line(ext_x, y2, x + 1.2, y2, 0.18), line(x, y1, x, y2, 0.25),
         tick(x, y1), tick(x, y2),
         f'<g transform="rotate(-90 {x:.2f} {(y1+y2)/2:.2f})">{note(x, (y1 + y2) / 2 - 1.1, text, 1.8, NAVY, "middle")}</g>']
    return "".join(o)

def heading(title, sub):
    return note(14, 17.5, title, 3.2, NAVY, ls=0.3) + note(14, 22.8, sub, 1.7, INK2, ls=0.15)

def table(x, y, widths, rows, mm=1.5, pad=1.2, header=True):
    """A ruled table whose cells wrap. Returns (svg, y_below)."""
    lead = mm * 1.75; o = []; yy = y
    for r, row in enumerate(rows):
        cells = [wrap(c, w - 2 * pad, mm) or [""] for c, w in zip(row, widths)]
        h = max(len(c) for c in cells) * lead + 2 * pad
        if r == 0 and header:
            o.append(f'<rect x="{x:.2f}" y="{yy:.2f}" width="{sum(widths):.2f}" height="{h:.2f}" fill="{LIGHT}"/>')
        xx = x
        for c, w in zip(cells, widths):
            for i, t in enumerate(c):
                o.append(note(xx + pad, yy + pad + (i + 0.8) * lead, t, mm, GOLD_DEEP if (r == 0 and header) else NAVY, ls=0.2 if (r == 0 and header) else 0.1))
            xx += w
        o.append(line(x, yy, x + sum(widths), yy, 0.3 if r in (0, 1) else 0.15))
        yy += h
    o.append(line(x, yy, x + sum(widths), yy, 0.3))
    xx = x
    for w in widths + [0]:
        o.append(line(xx, y, xx, yy, 0.15)); xx += w
    return "".join(o), yy

def field_box(W, H):
    """The sketch field in mm: (x0, y0, x1, y1) inside the border and left of the title strip."""
    big = W > 500; M = 7.0; sw = 60.0 if big else 50.0
    return M, M, W - M - sw, H - M

def sheet(W, H, grid, name, body="", fields=None):
    big = W > 500
    M = 7.0                                                 # equal margin all round, mm (centred on the sheet)
    x0, y0, x1, y1 = M, M, W - M, H - M
    sw = 60.0 if big else 50.0
    tx0 = x1 - sw
    o = [f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" width="{W}mm" height="{H}mm">',
         f'<rect width="{W}" height="{H}" fill="{PAPER}"/>']
    if grid:
        p = 5.0
        o.append(f'<defs><pattern id="dots" width="{p}" height="{p}" patternUnits="userSpaceOnUse" x="{x0}" y="{y0}">'
                 f'<circle cx="{p/2}" cy="{p/2}" r="0.18" fill="{GRID}"/></pattern></defs>')
        o.append(f'<rect x="{x0}" y="{y0}" width="{tx0-x0:.2f}" height="{y1-y0:.2f}" fill="url(#dots)"/>')
    if body:
        o.append(body)                                      # the sketch itself, drawn in sheet millimetres
    o.append(f'<rect x="{x0}" y="{y0}" width="{x1-x0:.2f}" height="{y1-y0:.2f}" fill="none" stroke="{NAVY}" stroke-width="0.5"/>')
    o.append(line(tx0, y0, tx0, y1, 0.5))
    for (cx, cy, dx, dy) in ((W/2, 0, 0, 1), (W/2, H, 0, -1), (0, H/2, 1, 0), (W, H/2, -1, 0)):
        o.append(line(cx, cy, cx + dx*M, cy + dy*M, 0.35))               # sheet edge to the border, stopping at it
    o.append(strip(tx0, x1, y0, y1, name, big, fields))
    o.append(label(x1, y1 + 2.8, "PROPERTY OF AOZORA. CONCEPT SKETCH FOR INTERNAL REVIEW. REPRODUCE ONLY WITH PERMISSION.", 1.4, INK2, anchor="end", ls=0.2, font=DRAFT_FONT))
    o.append("</svg>")
    return "\n".join(o)

def render(s, out_base, W, dpi):
    """Write <out_base>.svg, .png (at `dpi`) and .html (print wrapper for headless Edge)."""
    font_url = "file:///" + FONT_FILE.replace("\\", "/")
    H = float(re.search(r'viewBox="0 0 [\d.]+ ([\d.]+)"', s).group(1))
    open(out_base + ".svg", "w", encoding="utf-8").write(s)
    png = resvg_py.svg_to_bytes(svg_string=s, dpi=dpi, width=round(W/25.4*dpi), font_files=[FONT_FILE], font_dirs=[r"C:\Windows\Fonts"])
    open(out_base + ".png", "wb").write(bytes(png))
    html = (f'<!doctype html><html><head><meta charset="utf-8"><title>{os.path.basename(out_base)}</title>'
            f'<style>@font-face{{font-family:osifont;src:url("{font_url}") format("truetype")}}'
            f'@page{{size:{W:g}mm {H:g}mm;margin:0}}html,body{{margin:0;padding:0}}svg{{display:block}}</style>'
            f'</head><body>{s}</body></html>')
    open(out_base + ".html", "w", encoding="utf-8").write(html)

if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    # Sheet set: A3 is the everyday sheet, A1 for full-vehicle layouts. A2 and A5 are candidates.
    for key, W, H in (("A3-420x297", 420, 297), ("A1-841x594", 841, 594)):
        for grid in (False,):                      # blank sheets only; pass True for a 5 mm dot grid
            base = f"Aozora-Technical-Sketch_{key}"
            s = sheet(W, H, grid, key.split("-")[0])
            render(s, os.path.join(OUT, base), W, 300 if W <= 420 else 150)
            print("wrote", base)
