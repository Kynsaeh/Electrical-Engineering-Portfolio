# ThunderStruck GFM v2 insulation monitor — working notes

## Sources

- `ThunderStruck-GFMv2-Pinout.xlsx`, from the ThunderStruck GFM V2 Manual
  v1.0 (1 February 2024). Not measured.

## What it is

An insulation (ground fault) monitor: it watches the isolation between the
HV pack and the chassis. It is **not** the current sensor; that is the
Isabellenhuette IVT-S.

## Location: inside the battery box (deferred)

The manual says to install it "inside an HV-safe enclosure, such as the
battery box or the contactor box", with short, protected wires to pack HV+
and HV−. Like the IVT-S, it goes in the battery box, and its LV wires leave
through the box's 30-pin connector. **Deferred to the battery-box stage**
(user, 2026-09-30).

## Connections from the repo

- LV plug (Harting 14310613101000, 6-way): GND, +12 V, CAN L, CAN H,
  OUT1 (default −IsoFaultLatch), OUT2 (default IsoWarn).
- HV plug (Molex 43645-0600, 6-way): HV+, HV−, HVIL pair (HV-3/HV-4 joined
  inside), HV-2 and HV-5 empty.
- VCU+ pinout: on CAN2 with the IVT-S. Spare input held for OUT1: J1-18
  (DINL1) if it switches to ground, J1-26 (DINH5) if it switches to 12 V.
  Supply via fuse-box relay K18 (BMS + IMD).
- CAN is 250 kbit/s by default (250 or 500 selectable); the charger's CAN is
  500 kbit/s. Set the GFM to 500 if they share CAN2.

## To do

- [ ] Build the Device at the battery-box stage.
