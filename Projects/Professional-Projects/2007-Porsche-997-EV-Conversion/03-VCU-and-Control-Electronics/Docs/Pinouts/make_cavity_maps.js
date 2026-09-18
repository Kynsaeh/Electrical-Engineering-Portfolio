// Cavity-map generator for the 997 EV VCU+ (TE Superseal 1.0, 4-row housings).
// Reads ../997EV_VCUplus_ICD_RevA.csv and writes one SVG per connector per view.
// Layout source: TE customer drawing 2-1437285-3 rev P (fetched 2026-09-18).
//   34-way rows: 1-9 / 10-17 / 18-25 / 26-34 (9-8-8-9), rows 2 and 3 staggered half a pitch.
//   26-way rows: 1-7 / 8-13 / 14-19 / 20-26 (7-6-6-7).
//   Cavity 1 top-left, last cavity bottom-right, latch at top, as numbered on the drawing.
//   Note 3 on the drawing: 1.25 mm2 wire only in the outer columns; all other cavities 0.5-0.85 mm2.
// Run: node make_cavity_maps.js
'use strict';
const fs = require('fs');
const path = require('path');

const here = __dirname;
const csv = fs.readFileSync(path.join(here, '..', '997EV_VCUplus_ICD_RevA.csv'), 'utf8');
const signals = {};
for (const line of csv.split(/\r?\n/)) {
  if (!line.trim()) continue;
  const [ep, sig] = line.split(',');
  const [conn, cav] = ep.split('.');
  (signals[conn] = signals[conn] || {})[Number(cav)] = sig.trim();
}

const CONNECTORS = [
  { id: 'J1', pn: '4-1437290-1', ways: 34, key: 2, rows: [9, 8, 8, 9] },
  { id: 'J2', pn: '4-1437290-0', ways: 34, key: 1, rows: [9, 8, 8, 9] },
  { id: 'J3', pn: '3-1437290-7', ways: 26, key: 1, rows: [7, 6, 6, 7] },
];

// Cavities that accept 1.25 mm2 (drawing note 3). Everything else: 0.5-0.85 mm2.
const BIG = { 34: [1, 9, 10, 17, 18, 25, 26, 34], 26: [1, 7, 8, 13, 14, 19, 20, 26] };

const PX = 118;      // horizontal pitch, px
const PY = 96;       // vertical pitch, px
const R = 20;        // cavity radius
const M = 60;        // margin

function kind(sig) {
  if (!sig) return 'empty';
  if (sig === 'NC' || sig.startsWith('DNC_')) return 'nc';
  if (sig.startsWith('SPARE_')) return 'spare';
  return 'wired';
}

function esc(s) { return s.replace(/&/g, '&amp;').replace(/</g, '&lt;'); }

function render(c, mirrored) {
  const cols = Math.max(...c.rows);
  const W = M * 2 + (cols - 1) * PX + 2 * R + 40;
  const H = M + 70 + (c.rows.length - 1) * PY + 2 * R + 40 + 70;
  const sig = signals[c.id] || {};
  const view = mirrored
    ? 'MIRRORED VIEW: opposite face to the TE drawing numbering'
    : 'VIEW AS NUMBERED ON TE DWG 2-1437285-3 (latch at top)';
  let out = [];
  out.push(`<svg xmlns="http://www.w3.org/2000/svg" width="${W}" height="${H}" viewBox="0 0 ${W} ${H}" font-family="Segoe UI, Arial, sans-serif">`);
  out.push(`<rect width="${W}" height="${H}" fill="#ffffff"/>`);
  // Housing outline and latch
  const bx = M - 30, by = M + 40, bw = W - 2 * (M - 30), bh = (c.rows.length - 1) * PY + 2 * R + 50;
  out.push(`<rect x="${bx}" y="${by}" width="${bw}" height="${bh}" rx="18" fill="none" stroke="#333" stroke-width="2"/>`);
  out.push(`<rect x="${W / 2 - 40}" y="${by - 14}" width="80" height="14" fill="none" stroke="#333" stroke-width="2"/>`);
  out.push(`<text x="${W / 2}" y="${by - 20}" text-anchor="middle" font-size="11" fill="#333">LATCH</text>`);
  // Titles
  out.push(`<text x="${M - 30}" y="28" font-size="20" font-weight="bold" fill="#111">VCU+ ${c.id}  ·  TE ${c.pn}  ·  Superseal 1.0, ${c.ways}-way, 4-row, key ${c.key}, socket contacts</text>`);
  out.push(`<text x="${M - 30}" y="50" font-size="13" fill="#444">${view}. Thick ring = accepts 1.25 mm² (drawing note 3); all other cavities 0.5–0.85 mm². Grey = SPARE, hatched = NC/DNC.</text>`);
  // Hatch pattern
  out.push(`<defs><pattern id="h" width="6" height="6" patternUnits="userSpaceOnUse" patternTransform="rotate(45)"><line x1="0" y1="0" x2="0" y2="6" stroke="#999" stroke-width="2"/></pattern></defs>`);
  let n = 1;
  c.rows.forEach((count, ri) => {
    const offset = (cols - count) / 2; // stagger short rows by half a pitch
    for (let i = 0; i < count; i++) {
      const cav = n++;
      const col = mirrored ? (count - 1 - i) : i;
      const cx = M + R + (offset + col) * PX + 20;
      const cy = M + 70 + ri * PY + R;
      const s = sig[cav] || '';
      const k = kind(s);
      const fill = k === 'wired' ? '#dbe9ff' : k === 'spare' ? '#e6e6e6' : k === 'nc' ? 'url(#h)' : '#fff';
      const big = BIG[c.ways].includes(cav);
      out.push(`<circle cx="${cx}" cy="${cy}" r="${R}" fill="${fill}" stroke="#222" stroke-width="${big ? 4 : 1.5}"/>`);
      out.push(`<text x="${cx}" y="${cy + 5}" text-anchor="middle" font-size="15" font-weight="bold" fill="#111">${cav}</text>`);
      if (s) {
        const fs_ = s.length > 15 ? 9.5 : 11;
        out.push(`<text x="${cx}" y="${cy + R + 15}" text-anchor="middle" font-size="${fs_}" fill="${k === 'wired' ? '#0b3d91' : '#666'}">${esc(s)}</text>`);
      }
    }
  });
  const foot1 = `Source: net names from RapidHarness ICD export 997EV_VCUplus_Pinout_RevA_DRAFT (2026-09-17); cavity layout from TE dwg 2-1437285-3 rev P.`;
  const foot2 = `The drawing does not state which physical face it numbers. Confirm against the numbers moulded on the housing before inserting contacts.`;
  out.push(`<text x="${M - 30}" y="${H - 34}" font-size="10" fill="#555">${esc(foot1)}</text>`);
  out.push(`<text x="${M - 30}" y="${H - 20}" font-size="10" fill="#555">${esc(foot2)}</text>`);
  out.push(`</svg>`);
  return out.join('\n');
}

const made = [];
for (const c of CONNECTORS) {
  for (const mirrored of [false, true]) {
    const f = `VCUplus_${c.id}_${c.pn}_cavity_map_${mirrored ? 'mirrored' : 'as-drawn'}.svg`;
    fs.writeFileSync(path.join(here, f), render(c, mirrored));
    made.push(f);
  }
}
// One HTML sheet with all six for PDF printing
const html = `<!doctype html><html><head><meta charset="utf-8"><title>VCU+ cavity maps</title>
<style>body{margin:0;font-family:Segoe UI,Arial}img{display:block;margin:12px auto;max-width:100%}.pg{page-break-after:always}</style></head><body>
${made.map(f => `<div class="pg"><img src="${f}"></div>`).join('\n')}
</body></html>`;
fs.writeFileSync(path.join(here, 'VCUplus_cavity_maps.html'), html);
console.log(made.join('\n'));
