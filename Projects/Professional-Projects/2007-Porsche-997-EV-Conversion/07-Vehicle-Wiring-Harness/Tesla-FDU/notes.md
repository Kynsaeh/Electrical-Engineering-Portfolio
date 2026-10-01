# Tesla FDU (front drive unit) — working notes

Notes for building the Tesla small drive unit (front) in RapidHarness and the
harness that plugs into it.

## Sources

- `Tesla-FDU-Pinout.xlsx`: **unverified**, transcribed from the Dynam Labs
  VCU+ Quick Start Guide, page 13 (FDU example diagram). Not a Tesla document.
  6 pins drawn, highest pin number 19.
- `Front Drive Unit Connector.png`: Molex MX150 sealed receptacle face, 2 rows
  of 10 (from SD-33472-0001 sheet 11). No cavity numbers on the image.

## Connectors

| Where | Part | P/N |
|---|---|---|
| Harness plug | Molex MX150 20-way sealed receptacle | **33472-2001** (wire schedule Connector Index) |
| FDU header (device side) | unknown | TBD |

- The sales drawing with the receptacle cavity numbering, SD-33472-201, is
  "NOT ON FILE" in the schedule. SD-33472-0001 only gives the header corners.
- The FDU side is a header whose P/N is not given anywhere, so the Device gets
  a `TBD` connector and the 33472-2001 goes on the harness.

## Pinout (Dynam) and wire schedule

| Pin | Dynam signal | Dynam connection | Schedule wire | Signal name (RH) |
|---|---|---|---|---|
| 1 | CANL (in) | VCU J2-30, 120 Ω at plug | C-01b from LDU pin 20 | `FDU_CAN_L` |
| 2 | CANH (in) | VCU J2-29, 120 Ω at plug | C-01b from LDU pin 19 | `FDU_CAN_H` |
| 10 | KL15_PWR | VCU J3-5 (HS 4), tied to 13 | L-15, 1 mm², from J3-11 (HS 5) | `FDU_KL15` |
| 13 | KL30_PERM | VCU J3-5, tied to 10 | L-14, 2.5 mm², fuse box KL30, 15 A | `FDU_KL30` |
| 18 | CHG_PROX | ground, with 19 | S-25, 0.5 mm², chassis single point | `FDU_CHG_PROX` |
| 19 | KL31_DGND | ground | G-13, 2.5 mm², chassis single point | `FDU_GND` |

HV: H-23 (+) / H-24 (−), 2/0, F1, SEG-C. Not part of the LV harness.

**Differences between Dynam and the schedule:**
- CAN: Dynam wires the FDU straight to the VCU (a standalone example). In this
  car the bus runs VCU → LDU 4/5 → LDU 19/20 → FDU 2/1 (C-01b), and the FDU
  CAN pins are **reversed** relative to the LDU (pin 1 is L, pin 2 is H).
  One 120 Ω at the FDU plug, the far end of the bus. Both sources agree on that.
- Power: Dynam ties 10 and 13 to J3-5. The schedule gives pin 13 permanent
  12 V from the fuse box (L-14) and pin 10 its own switched feed from J3-11
  (HS 5). Same split as the LDU. The schedule is the usual wiring.
- Brake switch: none on the FDU. Dynam p.7: with an FDU, the brake switch goes
  to a VCU digital input (J1-22, DIN-H1).

## RapidHarness Device (built 2026-09-29)

- Part Number `Tesla FDU`, Manufacturer `Tesla`, Location `Carrera`.
- Description `UNVERIFIED pinout (Dynam VCU+ guide). Tesla small drive unit,
  front. 20-way Molex MX150 logic plug.`
- Connector: Create New Connector `Tesla FDU logic header TBD`, Manufacturer
  `Molex`, cavities `1-20`, designator `FDU`.
- Signals: Import ICD with `FDU-ICD.csv` (6 rows; the other 14 pins are left
  empty).

## To do

- [ ] Get SD-33472-201 (receptacle cavity numbering) and check pin 1's position.
- [ ] Find the FDU header part number.
- [ ] Confirm the reversed CAN pins on the real unit before crimping.
- [x] Build the FDU Device (connector `Tesla FDU logic header TBD`, designator
      `FDU`, 6 signals from `FDU-ICD.csv`).
- [x] Molex 33472-2001 (the harness plug) is in the Library, kept for the
      harness (user confirmed 2026-09-29).
