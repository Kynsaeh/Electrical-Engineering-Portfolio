# Low-Voltage Wiring Guide

## Power and ground

| Circuit | Color | Notes |
| --- | --- | --- |
| Battery + (unswitched, always hot) | Red | Fused within 18 in (457 mm) of the battery |
| Fused battery feed to a load | Red with white tracer | Downstream of a fuse or breaker |
| Ignition-switched + (Run and Start) | Pink | Live in Run and Start only |
| Start (crank solenoid) | Yellow with black tracer | Live in Start only |
| Accessory + (ACC) | Orange | Live in ACC and Run |
| Relay coil feed | Violet | Switch side of a relay coil |
| Chassis or body ground | Black | Ring terminal to a bare-metal ground point |
| Sensor or signal ground (clean) | Black with white tracer | Returns to the ECU sensor ground, never to chassis |
| Switched ground (switch side) | Black with green tracer | Ground-side switching, e.g. horn or dome light |

## Lighting, signal and data

| Circuit | Color | Notes |
| --- | --- | --- |
| Headlight low beam | Tan | |
| Headlight high beam | Light green | |
| Park, tail and marker lamps | Brown | |
| Instrument and dash illumination | Gray | Dimmer output |
| Left turn signal | Light blue | |
| Right turn signal | Dark green | |
| Brake lamps | White | |
| Reverse lamps | Light green with black tracer | |
| Horn | Dark blue | Relay output to horn |
| Fuel pump | Gray with red tracer | Relay output to pump |
| Cooling fan | Dark blue with white tracer | Relay output to fan |
| Analog sensor signal (0–5 V) | Light blue with tracer | One tracer color per sensor |
| 5 V sensor reference | Gray with black tracer | ECU reference out |
| Digital or switch input to a controller | Violet with tracer | One tracer color per input |
| CAN High | Yellow | Twisted pair, about 1 twist per inch (33–50 twists/m) |
| CAN Low | Green | Twisted with CAN High |
| LIN bus | Violet with white tracer | Single wire |
| High-voltage interlock loop (HVIL) | Violet with yellow tracer | 12 V loop through every HV connector and cover |
| Shielded cable (crank or cam sensor, audio) | Per cable | Shield drain grounded at the ECU end only |

## Reserved colors and harness covering

| Item | Rule | Basis |
| --- | --- | --- |
| High-voltage cable and conduit (above 60 V DC or 30 V AC) | Orange only. See [High-Voltage Wiring Guide](High-Voltage-Wiring-Guide.md) | SAE J1673, ISO 6469-3 |
| Airbag / SRS circuits | Yellow conduit and yellow connectors | Industry practice |
| Standard 12 V harness covering | Black | UV- and heat-stable |
| Engine bay | Black braided PET sleeve or split convoluted loom rated to 125 °C or higher, finished with cloth harness tape | |
| Cabin | Black fleece or cloth harness tape | Cuts rattle and squeak |
| Near exhaust or turbo | Fiberglass or aluminized heat sleeve over the loom | Keep at least 6 in (150 mm) from the exhaust where possible |

## Tracers, wire spec and gauge

- **Naming:** base color first, then the tracer, e.g. RED/WHT. Use the abbreviations BLK, BRN, RED, ORN, YEL, GRN, LT GRN, DK GRN, BLU, LT BLU, DK BLU, VIO, GRY, WHT, PNK, TAN.
- **Tracers:** base color = function, tracer = circuit. Never reuse a color for a different function. Use contrasting tracers (no YEL/WHT).
- **Wire type:** SAE J1128 TXL as the default (thin wall, 125 °C). Use GXL where abrasion is a concern. PVC hookup wire (GPT) is not allowed.
- **Gauge:** size each wire for both current and voltage drop. Keep voltage drop at or below 3% on power circuits and below 0.1 V on sensor grounds. No wire smaller than 20 AWG (0.5 mm²), except inside a sealed multi-pin connector that calls for 22 AWG.
- **Fusing:** fuse rating at or below the wire's ampacity.

## Labeling and documentation

- **Wire labels:** heat-shrink printed labels within 3 in (75 mm) of each termination, showing the wire number and destination, e.g. `W104 → ECU-B12`.
- **Connectors:** label each connector with its reference designator (e.g. C12) and mating half.
- **Diagram:** every harness ships with a wiring diagram listing wire number, color, gauge, from pin, to pin, and fuse.
- **Changes:** deviations from this guide are noted on the diagram and approved before build.

## Open questions

- [ ] Do we use US (black ground) or European DIN 72551 (brown ground) as the house convention? This draft uses US.
