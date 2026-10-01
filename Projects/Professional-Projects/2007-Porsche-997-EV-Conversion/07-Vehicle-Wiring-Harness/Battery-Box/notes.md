# Battery box — working notes

## Sources

- Owner, 2026-09-30: the BMS is inside the battery box (INV-15), and the box
  has one 30-pin connector (INV-1, part number and pinout still open).
- `Battery-Box-HDP26-24-31-Pinout.png` / `.csv`: placeholder plug and
  **proposed** pinout (drawn 2026-09-30).
- Cavity layout: TE Deutsch HD30 & HDP20 Series Technical Manual, p.9,
  arrangement 24-31 ("All insert arrangements show socket rear insert").
- VCU pins, wire colours: Rev B CSV
  (`03-VCU-and-Control-Electronics/Docs/997EV_VCUplus_Pinout_RevB.csv`).

## Placeholder plug

TE Deutsch `HDP26-24-31SE`: 31 × size 16 sockets, in-line plug, IP68,
Digi-Key. No common sealed connector has exactly 30 pins (NTSEAL 26/36,
Amphenol ATS 26/34, MX150 up to 20), so this is the nearest standard size.
Swap it for the builders' real part when known; wire numbers stay.

In RapidHarness: `BATT-BOX`, No Design; wires go in with No Cavity until the
pinout is confirmed.
Placed 2026-09-30 (screenshot) as a Library part `HDP26-24-31SE-L017`
instead of No Design. Renamed `C2` → `BATT-BOX` and saved (screenshot
2026-09-30: no `*`, Save greyed).
Wired (cropped screenshot 2026-09-30, save not seen): W39 `BATT-BOX.1` →
`VCU-J1.23`, W33 `BATT-BOX.4` → `VCU-J1.22`, both Blue 20 AWG. The face
labels on the placed part match the proposed pinout above.

## Proposed pinout

| Cavities | What | Source |
|---|---|---|
| 1, 4 | BMS_EMG (J1.23), K5_TAP (J1.22) | Rev B CSV |
| 2, 3 | CAN2 H/L (J2.31/J2.32), twisted pair | Rev B CSV |
| 8, 10, 12, 14 | K1, K2, K3, K4 coil + (J3.3, J3.4, J3.2, J3.19) | Rev B CSV |
| 9, 11, 13, 15 | K1–K4 coil returns to ground | Proposed |
| 17, 19 | K5, K6 coil − (J3.14, J3.15) | Rev B CSV |
| 16, 18 | K5, K6 coil +12 V feeds | Proposed |
| 20, 21 | BMS + IMD +12 V (K18), BMS ground | Proposed |
| 22, 23 | HVIL in/out, if the loop is extended to the pack (LAY-3) | Proposed |
| 5–7, 24–31 | Spare | — |

## Open

- INV-1: the builders' connector part number and pinout.
- Whether the IVT-S shunt (`../Battery Box Shunt.png`) is inside the box and
  needs pins here.
- Coil return / feed wiring for K1–K6 (VCU-2 inrush, VCU-3 K4 driven twice).
