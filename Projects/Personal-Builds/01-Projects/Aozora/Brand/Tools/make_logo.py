"""Generate Aozora logo SVGs.

The mark is the founder's "A" glyph (source: Brand/Logo/Source/aozora-mark-source.png,
vector path below, a serif glyph rotated 180 degrees). The wordmark is "Aozora" in
DM Serif Display, converted to outlines. ENGINEERING is Bahnschrift, 青空 is
Zen Kaku Gothic New. Run: python Brand/Tools/make_logo.py Brand/Logo
"""
import os, sys
from fontTools.ttLib import TTFont
from fontTools.pens.svgPathPen import SVGPathPen
from fontTools.pens.boundsPen import BoundsPen

OUT = sys.argv[1]
os.makedirs(OUT, exist_ok=True)
UF = os.path.join(os.environ["LOCALAPPDATA"], "Microsoft", "Windows", "Fonts")
SERIF = os.path.join(UF, "DMSerifDisplay-Regular.ttf")
SANS = r"C:\Windows\Fonts\bahnschrift.ttf"
KANJI = os.path.join(UF, "ZenKakuGothicNew-Medium.ttf")

NAVY = "#0a1628"; WHITE = "#f0f6ff"; GOLD = "#c4a882"

# ---- The mark: raw glyph path (font units, y up) and its bounds ----
MARK_D = ("M678-708L678-708L678-688Q656-680 631.500-653Q607-626 586-569L586-569L375 2Q367 1 358 1"
          "L358 1L323 1Q314 1 306 2L306 2L51-624Q37-660 20-673.500Q3-687-12-688L-12-688L-12-708"
          "Q18-707 58.500-706Q99-705 140-705L140-705Q186-705 226.500-706Q267-707 292-708L292-708"
          "L292-688Q260-687 242-680.500Q224-674 222-656.500Q220-639 234-604L234-604L410-156L533-488"
          "Q560-563 561-606Q562-649 540-668Q518-687 477-688L477-688L477-708Q511-707 541-706Q571-705 602-705"
          "L602-705Q624-705 643.500-706Q663-707 678-708Z")
MX0, MY0, MX1, MY1 = -12, -708, 678, 2          # raw bounds (rotation keeps the same box)
MW, MH = MX1 - MX0, MY1 - MY0
MCX, MCY = (MX0 + MX1) / 2, (MY0 + MY1) / 2

def mark(x, y, h, fill):
    """Place the mark with its top-left at (x, y) and height h."""
    s = h / MH
    return (f'<g fill="{fill}" transform="translate({x - MX0*s:.3f} {y - MY0*s:.3f}) scale({s:.6f}) '
            f'rotate(180 {MCX} {MCY})"><path d="{MARK_D}"/></g>')

# ---- Text to outlines ----
def kern_pairs(font):
    pairs = {}
    if "GPOS" not in font: return pairs
    for lookup in font["GPOS"].table.LookupList.Lookup:
        for st in lookup.SubTable:
            if lookup.LookupType == 9: st = st.ExtSubTable
            if getattr(st, "LookupType", lookup.LookupType) != 2: continue
            if st.Format == 1:
                for i, g in enumerate(st.Coverage.glyphs):
                    for pvr in st.PairSet[i].PairValueRecord:
                        v = getattr(pvr.Value1, "XAdvance", 0) if pvr.Value1 else 0
                        if v: pairs[(g, pvr.SecondGlyph)] = v
            elif st.Format == 2:
                c1 = st.ClassDef1.classDefs; c2 = st.ClassDef2.classDefs
                for g1 in st.Coverage.glyphs:
                    k1 = c1.get(g1, 0)
                    for g2, k2 in c2.items():
                        rec = st.Class1Record[k1].Class2Record[k2]
                        v = getattr(rec.Value1, "XAdvance", 0) if rec.Value1 else 0
                        if v and (g1, g2) not in pairs: pairs[(g1, g2)] = v
    return pairs

def text_paths(fontpath, text, size, tracking=0):
    font = TTFont(fontpath)
    upm = font["head"].unitsPerEm; s = size / upm
    cmap = font.getBestCmap(); gs = font.getGlyphSet(); hmtx = font["hmtx"]
    kp = kern_pairs(font)
    names = [cmap[ord(c)] for c in text]
    x = 0; out = []; xmin = ymin = 1e9; xmax = ymax = -1e9
    for i, n in enumerate(names):
        pen = SVGPathPen(gs); gs[n].draw(pen); out.append((pen.getCommands(), x * s))
        b = BoundsPen(gs); gs[n].draw(b)
        if b.bounds:
            x0, y0, x1, y1 = b.bounds
            xmin = min(xmin, x + x0); xmax = max(xmax, x + x1); ymin = min(ymin, y0); ymax = max(ymax, y1)
        adv = hmtx[n][0]
        if i + 1 < len(names): adv += kp.get((n, names[i + 1]), 0)
        x += adv + tracking
    return out, s, (xmin * s, ymin * s, xmax * s, ymax * s)

def group(paths, scale, x, y, fill):
    g = [f'<g fill="{fill}" transform="translate({x:.2f} {y:.2f}) scale({scale:.6f} {-scale:.6f})">']
    for d, xo in paths:
        g.append(f'<path transform="translate({xo/scale:.2f} 0)" d="{d}"/>')
    g.append("</g>")
    return "\n".join(g)

def svg(w, h, body, bg=None):
    bgr = f'<rect width="{w:.0f}" height="{h:.0f}" fill="{bg}"/>' if bg else ""
    return (f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {w:.0f} {h:.0f}" '
            f'width="{w:.0f}" height="{h:.0f}">{bgr}\n{body}\n</svg>')

def write(name, content):
    with open(os.path.join(OUT, name), "w", encoding="utf-8") as f: f.write(content)
    print("wrote", name)

COLORWAYS = (("navy", NAVY, None), ("white", WHITE, None), ("white-on-navy", WHITE, NAVY))
PAD = 40

# Wordmark geometry
wp, ws, (wx0, wy0, wx1, wy1) = text_paths(SERIF, "Aozora", 200)
WW, WH = wx1 - wx0, wy1 - wy0
CAP = wy1                              # cap height above baseline
# ENGINEERING geometry
sp, ss, (sx0, sy0, sx1, sy1) = text_paths(SANS, "ENGINEERING", 54, tracking=330)
SW, SH = sx1 - sx0, sy1 - sy0
# 青空 geometry
kp_, ks, (kx0, ky0, kx1, ky1) = text_paths(KANJI, "青空", 60)
KW, KH = kx1 - kx0, ky1 - ky0

# ---- 1. Mark alone (square tile) ----
S = 800; mh = 520
for v, fill, bg in COLORWAYS:
    mw = mh * MW / MH
    write(f"aozora-mark-{v}.svg", svg(S, S, mark((S - mw) / 2, (S - mh) / 2, mh, fill), bg))

# ---- 2. Wordmark alone ----
for v, fill, bg in COLORWAYS:
    write(f"aozora-wordmark-{v}.svg", svg(WW + 2*PAD, WH + 2*PAD, group(wp, ws, PAD - wx0, PAD + wy1, fill), bg))

# ---- 3. Lockup: mark + Aozora | ENGINEERING ----
mh = CAP * 1.18; mw = mh * MW / MH; mgap = 30; gap = 34; bar = 3
W = PAD + mw + mgap + WW + gap + bar + gap + SW + PAD
H = max(mh, WH) + 2*PAD
for v, fill, bg in COLORWAYS:
    top = PAD + (max(mh, WH) - mh) / 2
    base = top + mh                                   # mark sits on the wordmark baseline
    body = mark(PAD, base - mh, mh, fill)
    x = PAD + mw + mgap
    body += "\n" + group(wp, ws, x - wx0, base, fill)
    bx = x + WW + gap
    body += f'\n<rect x="{bx:.2f}" y="{base - CAP:.2f}" width="{bar}" height="{CAP:.2f}" fill="{GOLD}"/>'
    body += "\n" + group(sp, ss, bx + bar + gap - sx0, base - CAP/2 + SH/2, fill)
    write(f"aozora-lockup-{v}.svg", svg(W, H, body, bg))

# ---- 3b. Header: mark + Aozora on one line, gold bar beneath, ENGINEERING beneath (for title strips) ----
mh3 = CAP * 1.18; mw3 = mh3 * MW / MH; mgap3 = 30; bar_gap = 26
row_w = mw3 + mgap3 + WW
W3 = row_w + 2*PAD
H3 = PAD + max(mh3, WH) + bar_gap + 3 + bar_gap + SH + PAD
for v, fill, bg in COLORWAYS:
    top = PAD; base = top + max(mh3, WH) - (WH - CAP)   # baseline so descender-free wordmark sits on the mark's foot
    base = PAD + mh3
    body = mark(PAD, base - mh3, mh3, fill)
    body += "\n" + group(wp, ws, PAD + mw3 + mgap3 - wx0, base, fill)
    bar_y = PAD + max(mh3, WH) + bar_gap
    body += f'\n<rect x="{PAD}" y="{bar_y:.2f}" width="{row_w:.2f}" height="3" fill="{GOLD}"/>'
    eng_y = bar_y + 3 + bar_gap + SH
    body += "\n" + group(sp, ss, PAD + (row_w - SW)/2 - sx0, eng_y, fill)
    write(f"aozora-header-{v}.svg", svg(W3, H3, body, bg))

# ---- 3c. Header, text only: Aozora, gold bar beneath, ENGINEERING beneath (no mark) ----
W4 = WW + 2*PAD
H4 = PAD + WH + bar_gap + 3 + bar_gap + SH + PAD
for v, fill, bg in COLORWAYS:
    body = group(wp, ws, PAD - wx0, PAD + wy1, fill)
    bar_y = PAD + WH + bar_gap
    body += f'\n<rect x="{PAD}" y="{bar_y:.2f}" width="{WW:.2f}" height="3" fill="{GOLD}"/>'
    eng_y = bar_y + 3 + bar_gap + SH
    body += "\n" + group(sp, ss, PAD + (WW - SW)/2 - sx0, eng_y, fill)
    write(f"aozora-header-text-{v}.svg", svg(W4, H4, body, bg))

# ---- 4. Stacked: mark over Aozora, rule, 青空 ENGINEERING ----
mh2 = 150; mw2 = mh2 * MW / MH; vgap = 34; line_gap = 28
W2 = WW + 2*PAD
H2 = PAD + mh2 + vgap + WH + line_gap + max(KH, SH) + PAD
for v, fill, bg in COLORWAYS:
    body = mark((W2 - mw2) / 2, PAD, mh2, fill)
    base = PAD + mh2 + vgap + wy1
    body += "\n" + group(wp, ws, PAD - wx0, base, fill)
    rule_y = PAD + mh2 + vgap + WH + line_gap / 2
    body += f'\n<rect x="{PAD}" y="{rule_y:.2f}" width="{WW:.2f}" height="2" fill="{GOLD}"/>'
    row = rule_y + line_gap / 2 + max(ky1, sy1)
    body += "\n" + group(kp_, ks, PAD - kx0, row, fill)
    body += "\n" + group(sp, ss, PAD + WW - SW - sx0, row - 2, fill)
    write(f"aozora-stacked-{v}.svg", svg(W2, H2, body, bg))
