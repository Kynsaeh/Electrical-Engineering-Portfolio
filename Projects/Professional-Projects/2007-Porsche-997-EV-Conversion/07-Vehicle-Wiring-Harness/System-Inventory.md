# 997 EV harness — system inventory

Everything the LV harness connects to, and how far along each one is.
Started 2026-09-30 from the owner's list and checked against the Rev B CSV
(`03-VCU-and-Control-Electronics/Docs/997EV_VCUplus_Pinout_RevB.csv`) and
the device notes. Open items link to `Open-Questions.md`.

**How it connects:** `Plug` = new harness plug on the device · `Splice` =
tap into OEM car wiring · `Custom` = part we're making.
**Status:** `Drawn` = wires in RapidHarness · `CSV` = in the pinout, not
drawn · `Missing` = not in the CSV or the harness yet.

## New EV parts

| Item | How | Status | What's drawn / what's left | Questions |
|---|---|---|---|---|
| Battery box (K1–K6 contactors, precharge, BMS) | Plug (30-pin, owner 2026-09-30) | CSV | VCU pins J1.22, J1.23, J2.31/32, J3.2/3/4/14/15/19 in the CSV. Part number and pinout unknown; placeholder HDP26-24-31SE and proposed pinout in `Battery-Box/`. | INV-1, VCU-2, VCU-3 |
| Coolant pumps ×3 (CP1 LDU loop, CP2 FDU loop, CP3 battery loop) | Plug | Part drawn | Plugs placed, grounds W22–W24 drawn. Feeds wait on the Eaton relay mapping. | EAT-3 |
| Rear drive unit (Tesla LDU) | Plug | Part drawn | KL15 W1, CAN1 W8/W9, ground W21 drawn. Left: KL30 (pin 23), accelerator wires (13/14/15/22), encoder (below). | DU-1, DU-4, PWR-1 |
| LDU encoder | Plug (TE 444046-1) | Missing | LDU pins 9, 10, 16, 17, 18 (shielded). | DU-2 |
| Front drive unit (Tesla FDU) | Plug | Part drawn | KL15 W2, grounds W17/W18 drawn. CAN waits on Dynam. KL30 (pin 13) open. | CAN-1, PWR-1 |
| Vacuum pump (Hella UP28) | Splice + inline disconnect | Part drawn | Splice into its wiring with a connector on each side for quick disconnect (owner, 2026-09-30). Harness has a `VP` plug (Yazaki 7282-5575-10) and ground W26. | INV-2b, INV-2c |
| Vacuum pressure switch | Custom | Missing | Not in the CSV. Needs a VCU input (or it switches the pump relay directly). | INV-3 |
| 2-in-1 charger (TC CD-LWK02) | Plug | Part drawn | `CHG-SIG` plug placed, HVIL W6/W7 and ground W19 drawn. Left: LVP/LVN rings, KL30 SIG.1H, CAN, other ports. | INV-4, CHG-3, PWR-3 |
| J1772 charge port (Phoenix) | Splice or plug | CSV | CP/PP to J1.8/J1.9 in the CSV, not drawn. | CHG-1, CHG-2 |
| A/C compressor (Benling) | Plug | Part drawn | PWM W4, STB W5, ground W25 drawn. LV+ decided: Eaton relay, 15 A placeholder (relay and coil output open). Left: CAN, CASE ground. | EAT-7, EAT-8, CAN-3 |
| BMS (Sonal) | Inside the battery box | CSV | Inside the battery box (owner, 2026-09-30), so its wires go to the battery box. J1.23, CAN2. Waiting on the manufacturer (no pinout). | EAT-5, CAN-2 |
| IVT-S current sensor, IMD | Plug | Part drawn | Devices built; power, CAN and ground not drawn. | PWR-7, CAN-4 |
| Eaton relay box | Plug | Part drawn | Six plugs placed. Coil scheme decided; loads not mapped. | EAT-1…EAT-6 |
| Condenser fan | ? | CSV | K11 coil on J3.23. Waiting on the manufacturer. | EAT-4 |

## OEM car parts we splice into

| Item | How | Status | What's in the CSV | Questions |
|---|---|---|---|---|
| Radiator fans, left and right (OEM side radiators) | Splice | CSV | K10 coil on J3.22. Fan power, relay and PWM wire from the factory diagram. | FAN-1…FAN-5, INV-5 |
| A/C trinary switch | Custom? / Splice | CSV | SW4001C on J2.14 (LPCO), J2.15 (HPCO), J2.16 (fan request). Return unassigned. | INV-5, INV-12, VCU-4 |
| Power steering pump | Splice | Missing | Not in the CSV. | INV-6 |
| Electric parking brake ("E-Stopp" module) | Splice | CSV | Confirmed EPB, not an emergency stop (owner, 2026-09-30). J1.25 indicator, J3.24 switch command. | INV-7b, INV-2c |
| Key switch | Splice | Part drawn | J1.27 KL15_WAKE → `SP-IGNITION-SW` (W45), tap on the OEM ignition switch wire, OEM-fused, no inline fuse. | PWR-8 |
| Brake switch | Splice | Missing | No VCU pin in Rev B (Dynam requires one). | DU-3 |
| Cruise control stalk | Splice | CSV | J1.24 park button, J2.13 gear-select ladder, J1.10 stalk ground (`SP-STALK-GND`). | VCU-1, VCU-9 |
| Dash cluster | Splice (CAN) | CSV | CAN3 on J2.33/J2.34. Waiting on the manufacturer. | INV-8 |
| Accelerator pedal (OEM 997) | Splice | CSV | Splice into the car's pedal wiring (decided 2026-09-29, confirmed 2026-09-30). VCU J1.28 (+5 V), J2.18/J2.19 (signals), J2.28 (return). Cut the DME off these wires. Pedal wires not identified yet. Separate from the LDU accelerator pins 13/14/15/22, which the VCU drives itself. Rough draft: four placeholder splices `SP-PEDAL-5V/SIG1/SIG2/GND` drawn (W29–W32), 2026-09-30. | INV-13, INV-14 |
| HVAC blower | Splice | CSV | J2.17 HVAC_BLOWER_ON. | — |
| PTC heater (already installed) | Wire | ? | Confirmed a PTC heater (owner, 2026-09-30). The CSV has a PTC thermostat in series with the K5 coil (J3.14, tap on J1.22); link unclear. | INV-9, INV-12 |
| "Bleed temp" | Splice | ? | Not identified. | INV-10 |
