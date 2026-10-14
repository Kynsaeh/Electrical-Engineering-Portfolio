# Conduit Color Reference

What the color of convoluted conduit (split loom) means on a vehicle, and how that maps to
what Aozora builds. Two different questions: Section 1 is for reading a donor car's harness,
Section 2 is for covering a harness we make. The house rules are in the
[Low-Voltage Wiring Guide](../../../../Library/Design-Guides/Low-Voltage-Wiring-Guide.md) and
[High-Voltage Wiring Guide](../../../../Library/Design-Guides/High-Voltage-Wiring-Guide.md).

Original: [Conduit-Colors.jpg](Source-Charts/Conduit-Colors.jpg). The page appears to come from
an automotive electrical textbook chapter (figures 11-25 and 11-26 are cited); record the title
and edition when known. The text is cut off after the orange entry.

## 1. OEM conduit colors on a donor car

| Conduit | Meaning | What to do |
|---------|---------|------------|
| Black with a green or blue stripe | High-temperature conduit, used under the hood and near hot engine parts | Repair or re-cover only with high-temperature conduit. Plain black conduit without a stripe is a low-temperature grade and must not replace it |
| Blue or yellow | 12 to 42 V circuits, usually electric power steering | Not a shock hazard, but 42 V sustains an arc when a live circuit is opened. Switch off before disconnecting |
| Orange | High voltage, above 60 V, in hybrid and electric vehicles | Treat as live HV. Follow the High-Voltage Wiring Guide and NFPA 70E practice before touching |
| Yellow (connectors and conduit, cabin) | Airbag and SRS circuits on most makes | Disconnect the battery and wait the maker's discharge time before unplugging |

Colors are not fully standardized across makers. Yellow in particular means 42 V on some
vehicles and airbag on others, and the High-Voltage Wiring Guide notes that some early hybrids
used blue or yellow for HV. Confirm from the vehicle's service information before trusting a
color on an unfamiliar car.

## 2. Aozora harness covering

| Circuit | Covering | Basis |
|---------|----------|-------|
| High voltage, above 60 V DC or 30 V AC | Orange conduit or jacket, nothing else is ever orange | UNECE R100, FMVSS 305, house rule |
| Airbag and SRS | Yellow conduit and connectors | Industry practice |
| 12 V, motor bay | Black braided PET sleeve or split loom rated 125 °C or higher, cloth tape finish | House rule |
| 12 V, cabin | Black fleece or cloth tape | Stops rattles |
| Near motor, inverter or brakes | Heat sleeve over the loom | House rule |

**Temperature grade.** The striped high-temperature conduit in Section 1 is the OEM way of
marking what the house rule states as a rating: anything in the motor bay is 125 °C or higher.
When buying loom, check the rating on the spool, not the color.

**Blue and yellow.** Aozora does not use blue conduit, and uses yellow only for airbag circuits.
A 12 to 42 V circuit we build gets black covering like any other low-voltage circuit; the
voltage is on the label and the wire list, not the conduit.
