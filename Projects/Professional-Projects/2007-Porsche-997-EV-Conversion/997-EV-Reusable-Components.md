# Porsche 997 EV — component reuse list

Compiled from the 997 wiring set (Rev AF, October 2026) for carry-over into another build. A **?** marks anything never pinned down on the 997 — resolve before reusing.

| Item | 997 component | Key specs / notes |
|---|---|---|
| Main negative contactor (K2) | GIGAVAC GV200MA-1 | 800 V, 400 A continuous, PWM-economized coil (3.6 A pickup / 0.13 A hold), no flyback diode needed |
| Main positive contactor (K1) | GIGAVAC GV200MA-1 | Same part both positions |
| Pre-charge contactor (K3) | **? — never selected.** Branch is a 20 Ω 50 W resistor (R1) and 50 A midget fuse (F5), ~20 A inrush at 403 V | Any small HV relay rated ~450 V / 20 A momentary works |
| Charge contactor (K4) | Littelfuse DCNHR40PF12 mini contactor | 40 A class; same part at K5 (heater) and K6 (compressor); built-in coil suppression |
| HV main fuse (F1) | Mersen A50QS600-4 | 600 A, 500 V AC **and** 500 V DC rated, 100 kA DC interrupting — sized on the time-current curve (SH-8) |
| IMD | ThunderStruck GFM v2 ($299) | **? (Q41):** manual says 30–500 V, EV West listing says 48–408 V; the 997 pack is 403 V full. Confirm max voltage with ThunderStruck before reuse on any pack this size or larger |
| HVIL | No purchased part — a 0.5 mm² loop from VCU J1-30/31 through the charger's Molex 4C/4D only | Tesla LDU/FDU and the MSD have no HVIL contacts, so the loop covers the charger alone |
| HV cable, lugs, junction box | Shielded HV cable: 4/0 AWG (107 mm²) pack loop; 2/0 AWG (67 mm²) to each drive unit; 6 mm² AC inlet run; 4 mm² charger and compressor branches; 2.5 mm² heater. Junction box is the custom HV bus inside the battery enclosure carrying F2–F4 (McMaster 600 V DC midget fuse family). Lugs **? — never specified** | Same chain: MSD = Rincon HVBD4AXR (400 A); shunt = Isabellenhütte IVT-S-2K5-U3-I-CAN2-12/24 |
| 12 V battery | **? — never specified** on this build | Isolator: the E-Stopp battery-disconnect module is the 12 V kill (FB-12, 15 A feed, billet button + VCU LS 10 input) |
| Main 12 V fuses | F0 = 125 A ANL at the battery (feeds the fuse box). DC-DC LV output = 175 A ANL at the LV **bus** end of L-01 — never at the converter end | Interpreting "CCU 12 V output" as the CD-LWK02 charger/DC-DC LV output — that is the 175 A ANL |
| VCU main relay / PDM | Neither — a 24-way mini-blade fuse/relay box (15 fused ways + 7 relays used). **Specific box part number ? — spec'd for sourcing, never picked** | VCU has no main relay by design: logic lives on permanent KL30 (FB-1, 5 A) so a charge plug can wake it; everything switched goes through its own outputs |
| Radiator fans | OEM 997 Behr fan assembly, retained | **? (Q33):** actual current never measured — 30 A fuses and 40 A-class relays (K10/K11) are provisional placeholders |

## Reuse cautions

The GV200's economized coil is what lets it drive straight off a VCU output. If the next build's controller can't tolerate the PWM coil, or you substitute a non-economized contactor, it needs a proper driver and a flyback diode.

The A50QS600-4's 500 V DC rating is real but sits close to a 403 V pack. On a higher-voltage build it is not reusable.
