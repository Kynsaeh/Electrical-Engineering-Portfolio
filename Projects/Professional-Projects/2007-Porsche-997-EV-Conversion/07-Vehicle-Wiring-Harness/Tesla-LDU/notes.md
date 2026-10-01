# Tesla LDU (rear drive unit) — working notes

Notes for building the Tesla Large Drive Unit in RapidHarness and the harness
that plugs into it.

## Sources

- `Tesla-LDU-Pinout.xlsx`: **unverified**, transcribed from the Dynam Labs
  VCU+ Quick Start Guide, page 11 (LDU example diagram). Not a Tesla document.
  18 pins drawn, highest pin number 23.
- `Rear Drive Unit Inverter.png`: TE AMPSEAL **23-way** face view, cavities
  numbered 1 (top left), 8 (top right), 16 (bottom left), 23 (bottom right).
  Rows: 1–8, 9–15, 16–23.
- `Rear Drive Unit Encoder.png`: a 4-way connector outline (motor encoder).
- `Rear Drive Unit Encoder Face View.png` (2026-09-30): the same drawing on
  white, cropped to the outline with an even margin, 1000 px wide to match the
  VCU plug images. No cavity numbers yet: TE 444046-1 drawing (pin 1 side) not
  obtained (TE download and openinverter both blocked scripted access).
  No part number and no pin numbers.

## Connectors in use

From `../Research/Tesla-LDU-Resource-Links.md` §2 (TE part pages; the link to
the LDU is from community sources, so UNVERIFIED):

| Where | Part | TE P/N |
|---|---|---|
| Harness, logic plug | AMPSEAL 23-way plug housing | **770680-1** |
| Harness, logic contacts | AMPSEAL socket, 20–16 AWG, tin (gold: 770520-3) | **770520-1** |
| Harness, encoder plug | 4-way plug (TE: "Active, not currently available") | **444046-1** |

- This settles the pin count at **23**, matching Dynam and the face image.
- The wire schedule Rev AC (Connector Index, Connector Drawings) still says
  **TE 776164-1 AMPSEAL 35-way**, and `04-Powertrain-and-Subframes/Docs/
  997EV_LDU_ICD_RevA.csv` still lists pins J1.24–J1.35. Both are out of date;
  fix them to 770680-1 / 23 pins.
- The inverter-side header part number is still not given anywhere, so the
  Device keeps a `TBD` header; the parts above go on the harness.

## Pinout (Dynam) and wire schedule

| Pin | Dynam signal | Dynam connection | Schedule wire | Signal name (RH) |
|---|---|---|---|---|
| 1 | KL15_PWR | VCU J3-5 (HS 4), tied to 23 | L-13, 1 mm², from J3-5 | `LDU_KL15` |
| 2 | Brake On SW (NO) | brake switch NO | S-22 (Q22, unconfirmed) | `LDU_BRK_NO` |
| 3 | Brake Off SW (NC) | brake switch NC | S-23 (Q22, unconfirmed) | `LDU_BRK_NC` |
| 4 | CANH (in) | VCU J2-29 (CAN1 H) | C-01a, 0.5 mm² TP | `LDU_CAN_IN_H` |
| 5 | CANL (in) | VCU J2-30 (CAN1 L) | C-01a | `LDU_CAN_IN_L` |
| 9 | ENC_REF | motor encoder (shielded) | **missing** | `LDU_ENC_REF` |
| 10 | ENC_A | motor encoder | **missing** | `LDU_ENC_A` |
| 11 | KL31_DGND | ground | G-12, 2.5 mm², chassis single point | `LDU_GND` |
| 13 | ACCEL_1 | VCU J2-7 (AO 1) | **missing** | `LDU_ACCEL_1` |
| 14 | ACCEL_2 | VCU J2-8 (AO 2) | **missing** | `LDU_ACCEL_2` |
| 15 | ACCEL_RTN1 | VCU J2-9 (AGND), joined with 22 | **missing** | `LDU_ACCEL_RTN1` |
| 16 | ENC_B | motor encoder | **missing** | `LDU_ENC_B` |
| 17 | ENC_RTN | motor encoder | **missing** | `LDU_ENC_RTN` |
| 18 | Shield | encoder shield | **missing** | `LDU_ENC_SHLD` |
| 19 | CANH (out) | 120 Ω to 20 | C-01b to FDU pin 2 | `LDU_CAN_OUT_H` |
| 20 | CANL (out) | 120 Ω to 19 | C-01b to FDU pin 1 | `LDU_CAN_OUT_L` |
| 22 | ACCEL_RTN2 | VCU J2-9 (AGND), joined with 15 | **missing** | `LDU_ACCEL_RTN2` |
| 23 | KL30_PERM | VCU J3-5, tied to 1 | L-12, 2.5 mm², fuse box KL30, 15 A | `LDU_KL30` |

**missing** = not in the Wire Schedule tab (searched by "LDU", VCU pins J2-7 /
J2-8 / J2-9, "accel" and "encoder"), although the Connector Index claims 18
circuits for the LDU (5 encoder, 4 accel). Harness to-do: the 4 accelerator
wires (VCU AO1/AO2/AGND → pins 13/14/15/22) and the 5 encoder wires.

Other schedule facts: HV H-21 (+) / H-22 (−), 2/0, F1, own route. C-01b note:
"FDU pins are REVERSED. 120 Ω at this plug."

**Differences between Dynam and the schedule:**
- Pin 23: Dynam ties it to pin 1 on J3-5; the schedule feeds it permanent 12 V
  from the fuse box (L-12, 15 A). The schedule is the more usual wiring
  (KL30 permanent, KL15 wake). Confirm.
- CAN out: Dynam puts a 120 Ω across 19/20; the schedule runs 19/20 on to the
  FDU with the 120 Ω at the FDU plug. With the FDU on the bus, the schedule is
  right; drop the resistor at the LDU.

## RapidHarness Device (built)

- Part Number `Tesla LDU`, Manufacturer `Tesla`, Location `Carrera`.
- Description `UNVERIFIED pinout (Dynam VCU+ guide). Tesla large drive unit,
  rear. 23-way AMPSEAL logic plug + 4-way encoder plug.`
- Connector 1: the inverter's own header. P/N unknown, so Create New Connector
  `Tesla LDU logic header TBD`, Manufacturer `TE (assumed)`, cavities `1-23`,
  designator `LDU`. The harness side gets the AMPSEAL plug once the 23 vs 35
  question is settled.
- Signals: Import ICD with `LDU-ICD.csv` (18 rows; pins 6, 7, 8, 12 and 21 are
  unused and left out, since blank-signal rows fail).
- Connector 2 (encoder, 4-way): open question. Dynam draws pins 9/10/16/17
  going "To Motor Encoder", so the harness runs from the logic plug to the
  motor's encoder plug. Encoder pin order unknown. Decide whether it is a
  second connector on this Device (designator `ENC`) and what signal names it
  takes, given same-name signals form a net.
- HV terminals (H-21 / H-22): leave for later; not part of the LV harness.

## To do

- [x] Pin count: 23 (TE 770680-1 harness plug, per Research links).
- [ ] Update the wire schedule (776164-1 35-way → 770680-1 23-way) and
      `997EV_LDU_ICD_RevA.csv` (drop J1.24–J1.35).
- [ ] Find the inverter-side header part number (harness side is 770680-1).
- [ ] Find the encoder connector pinout (harness plug is TE 444046-1).
- [ ] Harness: add the 4 accel and 5 encoder wires missing from the schedule.
- [ ] Settle pin 23 feed (J3-5 vs fuse box KL30).
- [x] Build the LDU Device (2026-09-29): connector `Tesla LDU logic header TBD`
      (Library, cavities 1-23, designator `LDU`), 18 signals imported from
      `LDU-ICD.csv`. Encoder connector not added yet.
