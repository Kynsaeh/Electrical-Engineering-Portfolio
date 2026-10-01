# Tesla coolant pump — working notes

Notes for building the coolant pumps in RapidHarness and the harnesses that plug
into them. The car has three: pump 1 (LDU loop), pump 2 (FDU loop) and pump 3
(battery loop).

## Sources

- `Tesla-Coolant-Pump-Pinout.xlsx`: **unverified**, from a third-party web
  summary (hawkeyeinnovationsllc.com), not Tesla.
- `Water Pump Connector.png`: a pump drawing ("Pump View") with pin names and
  the mating connector. Who made the drawing is not known.

The two agree on pins 1–3. The sheet calls pin 4 "PWM control (optional)"; the
drawing calls it PWM output.

| Pin | Drawing | Sheet |
|---|---|---|
| 1 | V_BAT | +12 V power |
| 2 | GND | Ground |
| 3 | PWM INPUT | PWM control (optional) |
| 4 | PWM OUTPUT | PWM control (optional) |

## Connector

- Mating (harness side): Sumitomo 91 Sealed series, female **RS04FG-GY
  6189-1105** (grey), or RS04 **6189-0929**. From the drawing.
- Pump-side housing part number: not given anywhere.
- Pump part number: not given anywhere. Check the pump label.

## Wire schedule Rev AC (`Porsche-997-EV-Wire-Schedule_8.xlsx`, OneDrive)

The schedule uses 2 of the 4 pins (on/off, no PWM). Connector Index says
"TBD — measure yours".

| Pump | Loop | Relay | VCU coil drive | Feed | Fuse | Segment |
|---|---|---|---|---|---|---|
| 1 | LDU | K13 | S-19, J3-18 (LS 5) | L-20, 2.5 mm², Red | FB-6, 10 A | SEG-B |
| 2 | FDU | K14 | S-20, J3-20 (LS 6) | L-21, 2.5 mm², Red | FB-7, 10 A | SEG-C |
| 3 | Battery | K15 | S-21, J3-21 (LS 7) | L-22, 2.5 mm², Red | FB-8, 10 A | SEG-A |

The ground wires (pin 2) are not in the schedule. L-20 notes a flyback diode on
the relay coil.

## RapidHarness plan (not built yet)

- **One Device, placed three times in the System.** It is the same pump in
  three loops (LDU, FDU, battery); the loops differ only in the harness (relay,
  fuse, wire numbers).
- Check when building the System: the Devices page says "Signals with the same
  name are treated as a Net when used in Systems", and the Nets and Systems
  pages do not say whether that applies across copies of one Device. Place the
  pump three times and look at Nets. If the three pumps' `CP_VBAT` join into one
  net, Clone Design into three Devices with prefixes `CP1_`, `CP2_`, `CP3_`.
- Values:
  - Part Number: `Tesla coolant pump` until the label is checked.
  - Manufacturer: `Tesla`. Location: `Carrera`.
  - Description: `UNVERIFIED pinout. 12 V coolant pump, 4-pin Sumitomo 91
    Sealed plug. Used 3x (LDU, FDU, battery loops)`.
  - Connector: the Device carries the **pump-side** socket, not 6189-1105
    (that is the harness plug). The socket P/N is unknown, so use Create New
    Connector: Part Number `Tesla pump header TBD`, Manufacturer
    `Sumitomo (assumed)`, Description `Pump-side 4-pin socket, mates with
    Sumitomo 91 Sealed 6189-1105. P/N unknown, check the pump.`, cavities
    `1-4`, designator `CP`.
  - `6189-1105` (Sumitomo Electric, Octopart import) is in the Library under
    Parts with cavities `1-4` added. It goes on the coolant pump harnesses.
  - **Current state:** the Device still uses `6189-1105` (designator `CP`) as a
    stand-in; the swap to `Tesla pump header TBD` has not been done. Signals
    imported from `CP-ICD.csv` (`CP.1`–`CP.4` confirmed on screen).
  - Signals: `CP.1` `CP_VBAT`, `CP.2` `CP_GND`, `CP.3` `CP_PWM_IN`,
    `CP.4` `CP_PWM_OUT`. Or use Import ICD with `CP-ICD.csv`.
  - Note: "Pinout from 'Water Pump Connector.png' (pump view), source
    unconfirmed. Mates with Sumitomo 91 Sealed RS04FG-GY 6189-1105 / 6189-0929.
    Check the pump label."

## To do

- [ ] Read the pump label: part number and maker.
- [ ] Find the pump-side socket P/N and replace `Tesla pump header TBD`.
- [ ] Find who made the drawing, or measure, to verify the pinout.
- [x] Build the coolant pump Device (saved; 6189-1105 as stand-in connector, no drawing Note yet).
- [ ] In the System, check whether the three copies share nets (see above).
- [ ] Harness: add pin-2 ground wires, which the schedule is missing.
