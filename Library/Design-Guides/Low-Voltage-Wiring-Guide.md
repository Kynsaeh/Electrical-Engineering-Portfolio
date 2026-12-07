# Low-Voltage Wiring Guide

12 V wiring for battery-electric vehicles. High voltage is in the [High-Voltage Wiring Guide](High-Voltage-Wiring-Guide.md).

## Colour families

The base colour says what kind of circuit a wire is. The tracer says which circuit.

| Base colour | Family |
| --- | --- |
| Red | Permanent 12 V (KL30) |
| Pink | Switched 12 V: wake, ignition-on, charge wake (KL15) |
| Black | Ground (KL31) |
| Violet | Contactor coils, relay coils, HVIL (high-voltage interlock loop) |
| Yellow / Green | CAN High / CAN Low |
| Light blue | Analog sensor signals |
| Grey | 5 V sensor supply |
| Tan | Digital and switch inputs to controllers |
| Brown | Temperature sensors |
| Dark blue | Loads: pumps, fans, heater, compressor, horn |
| Light green | Charge inlet signals |
| Dark green | LIN |
| White | Lighting |
| Orange | Never on 12 V. Reserved for high voltage |

## Power and ground

| Circuit | Colour | Notes |
| --- | --- | --- |
| Permanent 12 V: DC-DC output, 12 V battery + | Red | Fused within 18 in (457 mm) of the source |
| Fused branch of permanent 12 V | Red/White | |
| Switchable 12 V feed (KL30C): contactor coils, DC-DC enable | Red/Light blue | Cut by the crash sensor and the service disconnect |
| Wake / ignition-on (KL15) | Pink | |
| Charge wake | Pink/White | Wakes the BMS (battery management system) and charger when a plug is inserted |
| Accessory (KL15R) | Pink/Black | |
| Chassis ground | Black | Ring terminal to bare metal |
| Sensor ground | Black/White | Returns to the controller's sensor ground, never to chassis |
| Switched ground | Black/Green | Ground-side switching |

## Contactors and HV safety

| Circuit | Colour | Notes |
| --- | --- | --- |
| Main+ contactor coil | Violet/Red | Fed from KL30C |
| Main− contactor coil | Violet/Black | Fed from KL30C |
| Precharge contactor coil | Violet/Green | Fed from KL30C |
| DC fast-charge contactor coil | Violet/White | Fed from KL30C |
| HVIL | Violet/Yellow | One loop through every HV connector and cover |
| Other relay coils | Violet | |

## CAN and LIN

Every bus uses yellow for High and green for Low. The tracer identifies the bus, and every connector is labelled with the bus name.

| Bus | CAN High | CAN Low |
| --- | --- | --- |
| CAN1: powertrain (vehicle control unit or VCU, inverter, BMS) | Yellow | Green |
| CAN2: charging (charger, DC-DC, inlet) | Yellow/Black | Green/Black |
| CAN3: body and diagnostics | Yellow/White | Green/White |
| LIN | Dark green | Single wire |

- **Twist:** at least 33 twists/m (10/ft). Untwisted ends ≤ 2 in (50 mm).
- **Termination:** exactly two 120 Ω resistors per bus. Check for 60 Ω between High and Low with power off.
- **Stubs:** ≤ 1 m.
- **Shield (if used):** grounded at one point only.
- **Routing:** never parallel to HV or motor cables.

## Sensors and inputs

| Circuit | Colour | Notes |
| --- | --- | --- |
| Accelerator pedal, channel 1 | Light blue | Own 5 V supply and ground |
| Accelerator pedal, channel 2 | Light blue/Black | Own 5 V supply and ground |
| Other analog sensors (brake pressure, current sensor) | Light blue with tracer | One tracer per sensor |
| 5 V sensor supply, pedal channel 1 | Grey | |
| 5 V sensor supply, pedal channel 2 | Grey/Black | |
| Brake switch | Tan | |
| Brake switch, redundant | Tan/Black | |
| Shifter and other switch inputs | Tan with tracer | One tracer per input |
| Isolation monitor status | Tan/Red | |
| Motor temperature | Brown, Brown/White | Signal and return |
| Other temperature sensors (inverter, inlet, pack) | Brown with tracer | |
| Motor resolver or encoder | Vendor's shielded cable | Twisted pairs, shield grounded at the inverter end only |

## Loads

| Circuit | Colour |
| --- | --- |
| Horn | Dark blue |
| Coolant pump | Dark blue/White |
| Radiator fan | Dark blue/Red |
| Brake vacuum pump | Dark blue/Yellow |
| E-compressor enable | Dark blue/Green |
| Cabin heater enable | Dark blue/Black |
| Coolant valve | Dark blue/Grey |

## Charge inlet

Inlet pigtail colours vary by maker. Map each pigtail wire to the colours below at the first connector.

| Circuit | Colour | Notes |
| --- | --- | --- |
| Control pilot (CP) | Light green | ±12 V, 1 kHz PWM. To the charger or charge controller |
| Proximity pilot (PP) | Light green/Black | |
| Port lock motor | Light green/Red, Light green/White | Polarity reverses to lock or unlock |
| Port lock position | Light green/Yellow | |
| Charge port LED | Light green/Light blue | |
| Inlet protective earth (PE) | Black | To chassis |
| Inlet temperature sensors | Brown with tracer | |

## Lighting

| Circuit | Colour |
| --- | --- |
| Park, tail and marker lamps | White |
| Brake lamps | White/Red |
| Low beam | White/Yellow |
| High beam | White/Light blue |
| Left turn | White/Green |
| Right turn | White/Brown |
| Reverse lamps | White/Black |
| Dash illumination | White/Grey |

## Reserved colours and harness covering

| Item | Rule | Basis |
| --- | --- | --- |
| HV cable and conduit | Orange only. See [High-Voltage Wiring Guide](High-Voltage-Wiring-Guide.md) | UNECE R100, FMVSS 305 |
| Airbag / SRS circuits | Yellow conduit and yellow connectors | Industry practice |
| 12 V harness covering | Black | |
| Motor bay | Black braided PET sleeve or split loom rated ≥ 125 °C, finished with cloth tape | |
| Cabin | Black fleece or cloth tape | Stops rattles |
| Near motor, inverter or brakes | Heat sleeve over the loom | |

Reading conduit colours on a donor car, which do not always match these rules: [Conduit Colour Reference](../../Projects/Personal-Builds/01-Projects/Aozora/Conduit-Color-Reference.md).

## Tracers, wire spec and gauge

- **Naming:** base colour first, then tracer, e.g. VIO/RED. Abbreviations: BLK, BRN, RED, PNK, YEL, GRN, LT GRN, DK GRN, LT BLU, DK BLU, VIO, GRY, TAN, WHT.
- **Tracers:** use contrasting tracers (no YEL/WHT). Never reuse a colour combination for a different circuit.
- **Wire type:** SAE J1128 TXL by default; GXL where abrasion is a concern. No PVC hookup wire (GPT).
- **Gauge:** voltage drop ≤ 3% on power circuits and < 0.1 V on sensor grounds. No wire smaller than 20 AWG (0.5 mm²), except 22 AWG where a sealed connector requires it. First-pass sizing by current and run length: [Wire Gauge Reference](../../Projects/Personal-Builds/01-Projects/Aozora/Wire-Gauge-Reference.md).
- **Fusing:** fuse rating at or below the wire's ampacity. Colours, families and the fuse-to-wire pairing: [Fuse Reference](../../Projects/Personal-Builds/01-Projects/Aozora/Fuse-Reference.md).

## Labelling and documentation

- **Wire labels:** printed heat-shrink within 3 in (75 mm) of each end, showing wire number and destination, e.g. `W104 → VCU-B12`.
- **Connectors:** reference designator (e.g. C12) and mating half. CAN connectors also carry the bus name.
- **Diagram:** every harness ships with a wiring diagram listing wire number, colour, gauge, from pin, to pin and fuse.
- **Changes:** deviations from this guide are noted on the diagram and approved before build.

## Sources

No SAE, ISO or USCAR standard assigns 12 V colours by function, so this guide defines its own. Practices borrowed:
- [Tesla Model S electrical reference](https://service.tesla.com/docs/ModelS/ElectricalReference2012/s-lhd-sop1/2012_ModelS_LHD_Release.pdf): one colour family per circuit type, and KL30/KL15/KL31 naming
- [VW ID.4 self-study program](https://static.nhtsa.gov/odi/tsbs/2021/MC-10186407-0001.pdf): switchable KL30C feed for the contactor coils and DC-DC
- [AEM VCU harness](https://documents.holley.com/a1c2099313ad6253665fb1757de7c45f116cfaf7.pdf): buses told apart by connector labels
- [SAE J1939 wiring](https://jcom1939.com/sae-j1939-network-wiring-and-connectors/): yellow CAN High, green CAN Low, twist rate
- [Orion BMS 2 wiring manual](https://www.orionbms.com/manuals/pdf/orionbms2_wiring_manual.pdf): CAN termination, stubs and shield grounding
- [Phoenix Contact CCS1 inlet](https://rspsupply.com/images/downloads/Phoenix/1/Phoenix%201360816/Specification%20Sheet.pdf): inlet signals and pigtail colours
