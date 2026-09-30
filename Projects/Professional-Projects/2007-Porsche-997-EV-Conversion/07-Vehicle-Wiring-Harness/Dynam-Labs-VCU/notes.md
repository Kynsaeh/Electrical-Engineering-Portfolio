# Dynam Labs VCU+ — working notes

Notes for building the VCU+ in RapidHarness and the harnesses that plug into it.
Source of truth for pins: `Dynam-Labs-VCUplus-Pinout.xlsx`, transcribed from the
Dynam Labs VCU+ Quick Start Guide (Apr 16, 2026), pages 2–6:
`03-VCU-and-Control-Electronics/Docs/Vendor-Docs/Dynam_Labs_VCU_Quick_Start_Guide.pdf`.

## Parts for the harness side

| Item | TE part number | Notes |
|---|---|---|
| J1 plug, 34-pos | 4-1437290-1 | Superseal 1.0 |
| J2 plug, 34-pos | 4-1437290-0 | Superseal 1.0 |
| J3 plug, 26-pos | 3-1437290-7 | Superseal 1.0 |
| Socket contacts (all three plugs) | 3-1447221-4 | Quick Start Guide p.2 footnote |
| Cavity plugs (unused pins) | 4-1437284-3 | J2-24 and J3-10 at minimum |
| J4 | RP-SMA | GPS antenna |

**Wire size conflict:** the guide prints the contact as "AWG 20, 1.5mm²", but
20 AWG is about 0.5 mm² (1.5 mm² is about 16 AWG). Check the TE datasheet for
3-1447221-4 before cutting wire. It sets the largest wire that fits a VCU+ pin,
which matters most for the output supply pins J3-6/7 (+12 V) and J3-1/8/9 (GND).

## RapidHarness Device (VCU+)

- J1–J3 are modelled with the **mating plug** part numbers because the VCU's own
  male-pin headers are not in the RapidHarness library. The Device's drawing
  has a Note saying so. The Device's own BOM is not used for ordering.
- The VCU's headers have **male pins** inside a shroud; the harness plugs hold
  **female sockets**. If RapidHarness asks for gender, it means contact gender.
- Pin names come from `VCUplus-ICD.csv` (Electrical Interface → Import ICD).
  No header row; 92 rows. J2-24 (AIN7, not implemented) and J3-10 (N/C) are
  deliberately left out so they stay blank.
- Every signal is prefixed `VCU_`. RapidHarness joins pins with the same signal
  name into one net in a System, so the prefix stops VCU pins merging with
  other devices by accident. Pins that are the same node inside the VCU share
  a name (`VCU_AGND` ×4, `VCU_LS_GND` ×3, `VCU_HS_12V_IN` ×2, `VCU_5V_A` ×2,
  `VCU_5V_B` ×2).

## Design notes for the harness

- The VCU boots only when J1-34 (logic +12 V) and J1-27 (Wakeup) are both +12 V.
  Feed J1-34 from KL30 if the VCU must wake for charging (J1772 plug-in).
- J3-6/7 and J3-1/8/9 power every HS/LS output (1.5 A max each). Size them once
  the loads are assigned.
- PWM1–7 are 250 mA max. +5 V A (J1-32) and +5 V B (J1-16) are 150 mA max.
- All three CAN buses are terminated inside the VCU.
- With the Tesla FDU, the brake switch must go to a digital input (DINL/DINH).

## To do

- [x] ICD imported (92 valid lines), spot-checked, VCU+ Device saved (2026-09-29).
- [ ] Check the TE 3-1447221-4 datasheet for the real wire range.
- [x] Commit `VCUplus-ICD.csv` and this file.
- [ ] The vacuum pump draws < 10 A average but a VCU HS output is 1.5 A max,
      so the pump needs a relay (probably in the Eaton box) switched by the VCU.
- [ ] Next Device: vacuum pump (2 pins). Then brake switch → coolant pump →
      throttle pedal → FDU → IVT-S → J1772 inlet → GFM v2 IMD → AC compressor →
      TC charger → LDU → Eaton fuse/relay box.
