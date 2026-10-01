# TC Charger CD-LWK02 (OBC + DC/DC) — working notes

## Sources

- `TC-Charger-CD-LWK02-Pinout.xlsx`, transcribed from TC drawing
  TCKH-1485BX A.0 (2024-07-12). Not measured.
- `2-in-1 Charger (Port A).png`, `2-in-1 Charger (Port B).jpg`.

## Connectors: device side vs mate

| Connector | On charger (Device) | Mate (harness) | Brand |
|---|---|---|---|
| AC IN | REM II-Z3AH-6-A | REM II-T3AH-6-A | Recodeal |
| SIGNAL | 64334-0100 (32-way CMC header, 8 large + 24 small) | 64319-3211 housing, 64323-1029 big pins, 64322-1039 small pins, seals, rear cover 64319-1201 | Molex |
| HVDC | EVH2-M2ZJ-SB | EVH2-M2TK-SDB + 2 x 21E8-556-1755-A1 | JONHON |
| LV DC+ | M8 bolt | ring terminal | — |
| LV DC− | M8 threaded hole in housing | supplied 25 mm² black wire, RNB22-8 / RNBL22-6 rings | — |

The drawing settles the signal connector: the charger carries 64334-0100
and the harness carries 64319-3211. Still open: the 64319-3211
cavity-numbering drawing (not on file) and a look at the real charger.

Signal cavities are named by grid as drawn in view B: rows 1–4 bottom to
top, columns A–H right to left (e.g. `1H`, `4A`). Which cavities are large
vs small is not yet known.

## Pins

Every pin the drawing documents is on the Device, reserved ones included
(same rule as the VCU+ and J1772 Devices). The signal plug's other 22
cavities are NC and left off.

| Designator | Pin | Function | Signal name (RH) |
|---|---|---|---|
| ACIN | 1 | L | `CHG_AC_L` |
| ACIN | 2 | PE | `CHG_AC_PE` |
| ACIN | 3 | N | `CHG_AC_N` |
| ACIN | A | HVIL (loop with B) | `CHG_ACIN_HVIL_A` |
| ACIN | B | HVIL (loop with A) | `CHG_ACIN_HVIL_B` |
| SIG | 1H | KL30 | `CHG_KL30` |
| SIG | 2A | 12 V 200 mA (reserved) | `CHG_12V_OUT` |
| SIG | 2C | DC enable (reserved) | `CHG_DC_EN` |
| SIG | 3A | CC (reserved) | `CHG_CC` |
| SIG | 3B | CP (reserved) | `CHG_CP` |
| SIG | 4A | CAN_H | `CHG_CAN_H` |
| SIG | 4B | CAN_L | `CHG_CAN_L` |
| SIG | 4C | HVIL | `CHG_HVIL_IN` |
| SIG | 4D | HVIL | `CHG_HVIL_OUT` |
| SIG | 4G | GND | `CHG_GND` |
| HVDC | A | HV + | `CHG_HV_POS` |
| HVDC | B | HV − | `CHG_HV_NEG` |
| HVDC | 1 | HVIL (loop with 2) | `CHG_HVDC_HVIL_1` |
| HVDC | 2 | HVIL (loop with 1) | `CHG_HVDC_HVIL_2` |
| LVP | M8 stud | 14 V out, 143 A | `CHG_LV_POS` |
| LVN | M8 hole | negative / ground | `CHG_LV_NEG` |

The VCU+ pinout (`03-VCU-and-Control-Electronics/Docs/997EV_VCUplus_Pinout_RevB.csv`)
runs the VCU+ HVIL out/return (J1-30/J1-31) to 4C/4D and puts the
charger on CAN2.

## J1772 earth

The drawing requires AC PE to the grounding point ≤ 100 mΩ, so the charger
bonds PE to its housing, and the housing is grounded through the 25 mm²
LV negative wire. The J1772 inlet therefore needs no separate chassis bond,
**provided that wire is in the harness**.

## RapidHarness plan

- Part Number `CD-LWK02`, Manufacturer `TC Charger` (Tiecheng), Location
  `Carrera`.
- Connectors: `ACIN` REM II-Z3AH-6-A (cavities 1, 2, 3, A, B), `SIG`
  64334-0100 (cavities named by grid), `HVDC` EVH2-M2ZJ-SB (cavities A, B,
  1, 2). Terminal Points `LVP` (DC+ stud) and `LVN` (housing ground).
- Signals: `CD-LWK02-ICD.csv` (`Endpoint,Signal`, no header). Connector
  endpoints are `Designator.Cavity`. The Terminal Point rows assume the
  endpoint is the designator alone, as for Loose Wire Ends; check this
  against the Electrical Interface.

## To do

- [x] Build the Device in RapidHarness and import `CD-LWK02-ICD.csv`
      (part number `CD-LWK02 (2-in-1 Charger)`, Manufacturer `TC Charger`,
      colour magenta, Location `Carrera`; connectors `ACIN`, `SIG`, `HVDC`
      and Terminal Points `LVP`, `LVN`; all 21 signals verified by
      screenshot 2026-09-30).
- [x] Letter and grid cavity names are accepted: the three connector parts
      have cavities 1/2/3/A/B, 1H…4G and A/B/1/2 (screenshots 2026-09-30).
- [x] A Terminal Point's endpoint is its designator alone (`LVP`, `LVN`),
      like a Loose Wire End: the ICD import accepted both (2026-09-30).
- [ ] Find the 64319-3211 cavity drawing; check the real charger.
- [ ] Harness: include the 25 mm² LV negative wire (it grounds the charger
      housing and the J1772 PE).
