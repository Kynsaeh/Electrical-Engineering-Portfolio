# Isabellenhuette IVT-S (pack current sensor) — working notes

## Sources

- `Isabellenhuette-IVT-S-Pinout.xlsx`, from the IVT-S datasheet v1.02
  (manufacturer document, pages 11–18).
- Wire schedule Rev AC: L-36 (power), C-06 (CAN2), H-15 / H-16 / H-38 (HV).
- Variant in the schedule: **IVT-S-2K5-U3-I-CAN2-12/24** (2500 A, three voltage
  channels, **no** onboard CAN termination, 12/24 V). Check the unit's label.

## Location: inside the battery box

The IVT-S sits in the battery box. The box will have its own **30-pin
connector** (P/N and pin allocation not chosen yet). So the car harness does
not reach the IVT-S directly: an internal battery-box harness runs X1 to the
30-pin, and the main harness meets the box at that 30-pin. Decide this when
building the harnesses, not in the Device. The wire schedule still routes L-36
and C-06 straight to the sensor.

## Connectors (manufacturer data)

| Connector | On the sensor (Device) | Harness mate | Retainer | Terminal |
|---|---|---|---|---|
| X1, X2 (power + CAN, 4-way) | Molex DuraClik **5600200420** | 5601230400 | 5601250400 | 5601240101 |
| U1, U2, U3 (voltage sense, 2-way) | Molex DuraClik **5600200220** | 5601230200 | 5601250200 | 5601240101 |

The device-side header is known here, so the Device uses the real part.

Pin numbering: the sensor is lettered a–d, the plug numbered 4–1 the other way
(a = 4, d = 1). Cavities in RapidHarness use the **plug numbers 1–4**.

## Pinout (X1) and wire schedule

| Pin | Letter | Signal | Schedule | Signal name (RH) |
|---|---|---|---|---|
| 1 | d | GND | **missing** (no ground wire in the schedule) | `IVT_GND` |
| 2 | c | CAN H | C-06, CAN2, 0.5 mm² TP | `IVT_CAN_H` |
| 3 | b | CAN L | C-06 | `IVT_CAN_L` |
| 4 | a | Vcc | L-36, 0.75 mm², fuse box, 3 A | `IVT_VCC` |

- GND has no short-circuit protection; miswiring can destroy the sensor.
- X2 duplicates X1 inside; only for daisy-chaining a second sensor. Unused.
- U1–U3: voltage sense (1000 V, measured against the ISA-end lug). Not in the
  wire schedule; H-38 says the sense is "integral to the shunt". Decide
  whether U1 (pack voltage) is wired. These are HV sense wires.
- CAN2 variant has no terminator: the CAN2 bus needs its own 120 Ω at each end.

## RapidHarness plan

- Part Number `IVT-S-2K5-U3-I-CAN2-12/24`, Manufacturer `Isabellenhuette`,
  Location `Carrera`.
- Description `Pack current sensor (shunt), CAN2 bus. Pinout from IVT-S
  datasheet v1.02.`
- Connector: Molex `5600200420` (Octopart), cavities `1-4`, designator `X1`.
- Signals: Import ICD with `IVT-ICD.csv` (4 rows).
- Leave X2 and U1–U3 off for now (unused / not in the schedule).

## To do

- [ ] Add the missing GND wire (X1-1) to the harness.
- [ ] Decide on U1 voltage sense.
- [ ] Check the variant on the label (CAN1 vs CAN2 termination).
- [ ] Build the IVT-S Device.
