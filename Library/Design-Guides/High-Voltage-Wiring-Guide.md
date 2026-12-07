# High-Voltage Wiring Guide

Applies to anything above 60 V DC or 30 V AC. The 12 V side, including the wire colour of the HVIL (high-voltage interlock loop), is in the [Low-Voltage Wiring Guide](Low-Voltage-Wiring-Guide.md).

## Voltage classes

| Class | DC | AC (rms) | Basis |
| --- | --- | --- | --- |
| A (low voltage) | ≤ 60 V | ≤ 30 V | ISO 6469-3 Table 1 |
| B (high voltage) | 60–1500 V | 30–1000 V | ISO 6469-3 Table 1, UNECE R100, FMVSS 305 |

## Colour and marking

| Item | Rule | Basis |
| --- | --- | --- |
| HV cable outside an enclosure | Orange outer covering (jacket or conduit) | UNECE R100 §5.1.1.5.3, FMVSS 305 S5.4.1.2 |
| HV cable inside an enclosure | Orange anyway | House rule |
| HV+ | Red heat-shrink band at both ends + printed "HV+" legend | House rule |
| HV− | Black heat-shrink band at both ends + printed "HV−" legend | House rule |
| Motor phases U / V / W | Brown / Black / Grey bands at both ends + printed "U", "V", "W" legend | House rule, colours from IEC 60445 L1/L2/L3 |
| Each HV branch (pack, inverter, DC fast charge, charger, DC-DC, compressor, heater) | Printed legend at both ends naming the branch, e.g. "HV+ PACK→INV" | House rule |
| Battery, and any cover or barrier that exposes live parts when removed | Warning symbol: yellow triangle, black border, black lightning bolt (ISO 7010 W012) | UNECE R100 §5.1.1.5.1–2, FMVSS 305 S5.4.1.1 |
| HV connectors near each other | Different coding (keying) so they can't be swapped. Record each connector's code letter on the diagram | SAE J1673; TE and Rosenberger coding options |
| Nothing else | Never use orange on non-HV wiring or covering | House rule |

On OEM (original equipment manufacturer) parts, don't assume a cable is safe because it isn't orange. Some hybrids used blue or yellow for HV.

## Cable

- **Spec:** LV 216 or ISO 19642-9/-10, shielded.
- **Voltage rating:** at least 600 V AC / 1000 V DC, and above the pack's maximum voltage.
- **Temperature class:** 150 °C minimum. Use 180 °C near the motor, inverter or exhaust.
- **Protection:** fuse every HV circuit.
- **Shield coverage:** ≥ 90%.

Starting point for sizing, copper at 125 °C. Confirm against the cable maker's derating curve. Go up one size for a 180 °C environment.

| Cross-section (mm²) | Continuous current (A) |
| --- | --- |
| 6 | 50 |
| 10 | 70 |
| 16 | 100 |
| 25 | 125 |
| 35 | 150 |
| 50 | 200 |
| 70 | 250 |
| 95 | 280 |
| 120 | 320 |

## Shielding and bonding

- **Shield termination:** 360° termination at both ends, grounded to the enclosure or chassis. No pigtails.
- **Bonding:** every conductive enclosure and barrier bonds to chassis at under 0.1 Ω, measured at 0.2 A or more (UNECE R100 §5.1.2, FMVSS 305 S9.2).

## High-voltage interlock loop (HVIL)

- **The loop:** a 12 V loop through every HV connector and removable cover, supervised by the BMS (battery management system) or VCU (vehicle control unit). An open loop shuts off HV.
- **Pin sequence:** HVIL pins are shorter than the power pins. On mating, power connects first. On unmating, HVIL breaks first.
- **Manual service disconnect (MSD):** opens the HVIL before the HV contacts separate, and is touch-safe (IPXXB) when removed (UNECE R100 §5.1.1.4, FMVSS 305 S5.4.1.3).

## Isolation

| Bus | Minimum isolation resistance | Basis |
| --- | --- | --- |
| DC | 100 Ω/V of working voltage | UNECE R100 §5.1.3, FMVSS 305 S5.4.3 |
| AC | 500 Ω/V | UNECE R100 §5.1.3, FMVSS 305 S5.4.3 |
| AC charge inlet, unplugged | 500 Ω/V | FMVSS 305 S5.4.3.3 |

At 400 V DC, the DC minimum is 40 kΩ.

## Battery pack sense wiring

- **Cell voltage taps:** fused as close to the cell as possible, ≤ 5 A, rated for the pack's maximum DC voltage.
- **Thermistor leads:** fused where a short to a cell terminal is possible.
- **Before changing pack wiring:** unplug the taps from the BMS first.
- **Routing:** away from sharp edges and busbars. No splices.
- **Colours:** per the BMS maker's tap harness. Tap wires sit at HV potential, so they stay inside the pack enclosure.

## Routing

All routing figures are house rules. No OEM figures were found, so these are the most conservative values from cable and harness suppliers.

| Rule | Value |
| --- | --- |
| Separation from 12 V harness | ≥ 100 mm; cross at 90° only |
| Separation from fuel lines | ≥ 100 mm |
| HV+ and HV− pair | Run together, ≤ 20 mm apart |
| Bend radius (shielded) | ≥ 6 × cable outer diameter |
| Clamp spacing | ≤ 300 mm, and ≤ 150 mm from each connector |
| Clearance to fixed parts | ≥ 10 mm |
| Clearance to moving parts | ≥ 25 mm |
| Through sheet metal | Grommet every pass-through |
| Splash zones | Keep HV connections out of them |

## Sources

Regulations (primary text read):
- [FMVSS 305, 2017 final rule](https://www.govinfo.gov/content/pkg/FR-2017-09-27/pdf/2017-20350.pdf)
- [UNECE R100, 2011 EU version](https://eur-lex.europa.eu/LexUriServ/LexUriServ.do?uri=OJ:L:2011:057:0054:0085:EN:PDF). Later revisions may differ.
- [ISO 6469-3:2021 preview](https://cdn.standards.iteh.ai/samples/81746/b711cfe011e041019cc893b9e92ace4c/ISO-6469-3-2021.pdf)

Secondary (summaries of paywalled standards and vendor guidance):
- [Lectromec on SAE J1673](https://lectromec.com/blog/hv_automotive_standard/)
- [Coroflex HV cable, LV 216](https://www.coroflex-cable.com/en/high-voltage-cables-for-electromobility/)
- [Aptiv on HVIL](https://www.aptiv.com/en/insights/article/what-is-hvil)
- [BatteryDesign on HVIL](https://www.batterydesign.net/high-voltage-interlock-loop/)
- [TE manual service disconnect](https://www.te.com/en/products/connectors/automotive-connectors/intersection/amp-manual-service-disconnect.html)
- [FPIC on HV shielding](https://fpiconn.com/high-voltage-connector-shielding-design-how-to-manage-emc-in-ev-systems/)
- [Aichie HV harness layout](https://www.aichie.com/blog/high-voltage-wiring-harness-layout-design-all-points_b181)
- [Bonnen on HV cables](https://www.bonnenbatteries.com/high-voltage-cables-for-electric-vehicles-evs-everything-you-need-to-know/)
- [Guchen HV harness design factors](https://www.guchen-connector.com/blog/industry-blog/top-9-critical-factors-affecting-the-design-of-hv-wiring-harness.html)
- [TE HVA 280 connector](https://www.dalroad.com/wp-content/uploads/2015/06/AMP_HVA_280.pdf) and [TE HVP 800 connector](https://www.dalroad.com/wp-content/uploads/2015/06/AMP-HVP-800.pdf)
- [Rosenberger HV connector catalogue](https://www.rosenberger.com/fileadmin/content/headquarter/Downloads/Power_Connectors/AUT_EMO_Catalog_2024.pdf)
- [Orion BMS wiring manual](https://www.orionbms.com/manuals/pdf/wiring.pdf)
- [Firehouse on HV cable colours](https://www.firehouse.com/rescue/article/10494931/hybrid-vehicle-update-part-1-color-coding-high-voltage-cables-connectors)
