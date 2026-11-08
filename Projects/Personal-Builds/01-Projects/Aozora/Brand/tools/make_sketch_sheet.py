"""Aozora Technical Sketch Template, ISO A3 and A1 (ISO 5457 sheet, mm units).

Right-hand title strip, full height: logo (mark + Aozora), gold bar, ENGINEERING at the top;
open space in the middle; the title-block fields grouped at the bottom (PROJECT / TITLE,
CLIENT, DATE, DWG NO., REV, SIZE, SCALE, SHEET, UNITS, DRAWN / CHECKED / APPROVED).
Lettering in Bahnschrift, the same face as ENGINEERING in the logo.

Outputs SVG masters, PNGs and HTML wrappers for printing to PDF.
Run from the Aozora folder: python Brand/tools/make_sketch_sheet.py .
"""
import os, re, sys
import resvg_py

ROOT = os.path.abspath(sys.argv[1])
LOGO_DIR = os.path.join(ROOT, "Brand", "Logo")
FONT_FILE = os.path.join(ROOT, "Brand", "fonts", "osifont.ttf")
OUT = os.path.join(ROOT, "Templates", "Technical-Sketch")
os.makedirs(OUT, exist_ok=True)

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

def label(x, y, text, mm=1.8, fill=NAVY, anchor="start", ls=0.0, font=None):
    """Text with cap height about `mm` millimetres (Bahnschrift caps are ~0.70 em)."""
    return (f'<text x="{x:.2f}" y="{y:.2f}" font-family="{font or FONT}" font-size="{mm/0.70:.3f}" '
            f'fill="{fill}" letter-spacing="{ls:.2f}" text-anchor="{anchor}">{text}</text>')

def line(x1, y1, x2, y2, w=0.18, c=NAVY):
    return f'<line x1="{x1:.2f}" y1="{y1:.2f}" x2="{x2:.2f}" y2="{y2:.2f}" stroke="{c}" stroke-width="{w}"/>'

def strip(tx0, x1, y0, y1, size_name, big):
    """Title strip from x = tx0 to x1, y0 to y1."""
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
        elif key == "client":
            cell(tx0, y, h, "CLIENT")
        elif key == "dwg":
            # one line: label at the left, the AZR- prefix right after it, the rest written in by hand
            base = y + h/2 + 0.9
            o.append(label(L, base, "DWG NO.", LAB, GOLD_DEEP, ls=0.25))
            o.append(label(L + 15, base, "AZR-", 2.2, INK2))
        elif key == "date_rev":
            vl(mid, y, y + h); cell(tx0, y, h, "DATE", xr=mid); cell(mid, y, h, "REV", "A", xr=x1)
        elif key == "size_scale":
            vl(mid, y, y + h); cell(tx0, y, h, "SIZE", size_name, NAVY, xr=mid); cell(mid, y, h, "SCALE", "NTS", xr=x1)
        elif key == "sheet_units":
            vl(mid, y, y + h); cell(tx0, y, h, "SHEET", "1 OF 1", xr=mid); cell(mid, y, h, "UNITS", "mm", xr=x1)
        elif key == "seal":
            # the mark, centred at full ink: the seal that closes the strip
            msc = (h - 4) / MKH
            o.append(f'<g transform="translate({mid - MKW*msc/2:.2f} {y + 2:.2f}) scale({msc:.6f})">{MARK}</g>')
        else:
            # approvals: label at the left, room for a name, then a DATE sub-cell, all on one line
            base = y + h/2 + 0.9
            dx = mid                                 # lines up with the REV / SCALE / UNITS column
            o.append(label(L, base, key.upper(), LAB, GOLD_DEEP, ls=0.25))
            vl(dx, y, y + h, 0.12)
            o.append(label(dx + 2, base, "DATE", LAB, GOLD_DEEP, ls=0.25))
        y += h
        if y < y1 - 0.01: hl(y, 0.35 if key in ("title", "dwg", "sheet_units", "approved") else 0.18)
    return "\n".join(o)

def sheet(W, H, grid, name):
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
    o.append(f'<rect x="{x0}" y="{y0}" width="{x1-x0:.2f}" height="{y1-y0:.2f}" fill="none" stroke="{NAVY}" stroke-width="0.5"/>')
    o.append(line(tx0, y0, tx0, y1, 0.5))
    for (cx, cy, dx, dy) in ((W/2, 0, 0, 1), (W/2, H, 0, -1), (0, H/2, 1, 0), (W, H/2, -1, 0)):
        o.append(line(cx, cy, cx + dx*M, cy + dy*M, 0.35))               # sheet edge to the border, stopping at it
    o.append(strip(tx0, x1, y0, y1, name, big))
    o.append(label(x1, y1 + 2.8, "PROPERTY OF AOZORA. CONCEPT SKETCH FOR INTERNAL REVIEW. REPRODUCE ONLY WITH PERMISSION.", 1.4, INK2, anchor="end", ls=0.2, font=DRAFT_FONT))
    o.append("</svg>")
    return "\n".join(o)

font_url = "file:///" + FONT_FILE.replace("\\", "/")
# Sheet set: A3 is the everyday sheet, A1 for full-vehicle layouts. A2 and A5 are candidates.
for key, W, H in (("A3-420x297", 420, 297), ("A1-841x594", 841, 594)):
    for grid in (False,):                      # blank sheets only; pass True for a 5 mm dot grid
        base = f"Aozora-Technical-Sketch_{key}"
        s = sheet(W, H, grid, key.split("-")[0])
        open(os.path.join(OUT, base + ".svg"), "w", encoding="utf-8").write(s)
        dpi = 300 if W <= 420 else 150
        png = resvg_py.svg_to_bytes(svg_string=s, dpi=dpi, width=round(W/25.4*dpi), font_files=[FONT_FILE], font_dirs=[r"C:\Windows\Fonts"])
        open(os.path.join(OUT, base + ".png"), "wb").write(bytes(png))
        html = (f'<!doctype html><html><head><meta charset="utf-8"><title>{base}</title>'
                f'<style>@font-face{{font-family:osifont;src:url("{font_url}") format("truetype")}}'
                f'@page{{size:{W}mm {H}mm;margin:0}}html,body{{margin:0;padding:0}}svg{{display:block}}</style>'
                f'</head><body>{s}</body></html>')
        open(os.path.join(OUT, base + ".html"), "w", encoding="utf-8").write(html)
        print("wrote", base)
