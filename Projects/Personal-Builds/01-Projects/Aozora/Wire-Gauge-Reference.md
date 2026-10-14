# Wire Gauge Reference

Quick lookup for sizing 12 V wire by current and run length. Use it for first-pass harness
design; confirm the final size against the voltage-drop rule in the
[Low-Voltage Wiring Guide](../../../../Library/Design-Guides/Low-Voltage-Wiring-Guide.md)
(3% on power circuits) and the wire's own ampacity rating from SAE J1128.

Original charts: [Wire-Gauge-12V-Table.jpg](Wire-Gauge-12V-Table.jpg) and
[Wire-Gauge-Metric-AWG-Table.jpg](Wire-Gauge-Metric-AWG-Table.jpg). Source of the charts is
not recorded; add it here when known, and note whether "length" means one-way or round trip.

## 12 V recommended wire gauge (AWG) by length in feet

| Amps | 3' | 5' | 7' | 10' | 15' | 20' | 25' |
|-----:|---:|---:|---:|----:|----:|----:|----:|
| 5 | 18 | 18 | 18 | 18 | 18 | 18 | 18 |
| 7 | 18 | 18 | 18 | 18 | 18 | 18 | 16 |
| 10 | 18 | 18 | 18 | 18 | 18 | 16 | 16 |
| 12 | 18 | 18 | 18 | 18 | 16 | 16 | 14 |
| 15 | 18 | 18 | 18 | 18 | 14 | 14 | 12 |
| 18 | 18 | 18 | 16 | 16 | 14 | 14 | 12 |
| 20 | 18 | 18 | 16 | 16 | 14 | 12 | 10 |
| 22 | 18 | 18 | 16 | 16 | 12 | 12 | 10 |
| 24 | 18 | 18 | 16 | 16 | 12 | 12 | 10 |
| 30 | 18 | 16 | 16 | 14 | 10 | 10 | 10 |
| 40 | 18 | 16 | 14 | 12 | 10 | 10 | 8 |
| 50 | 16 | 14 | 12 | 12 | 10 | 10 | 8 |
| 100 | 12 | 12 | 10 | 10 | 6 | 6 | 4 |
| 150 | 10 | 10 | 8 | 8 | 4 | 4 | 2 |
| 200 | 10 | 8 | 8 | 6 | 4 | 4 | 2 |

When mechanical strength is a factor, use the next larger wire gauge.

## Metric cable size to AWG

Automotive cable from European and Japanese suppliers is sold by nominal conductor area in
mm² (ISO 6722 / ISO 19642 sizes). This is the usual cross-reference to the nearest AWG.

| Metric size (mm²) | AWG |
|------------------:|----:|
| 0.5 | 20 |
| 0.8 | 18 |
| 1.0 | 16 |
| 2.0 | 14 |
| 3.0 | 12 |
| 5.0 | 10 |
| 8.0 | 8 |
| 13.0 | 6 |
| 19.0 | 4 |
| 32.0 | 2 |
| 52.0 | 0 |

These are nearest equivalents, not exact conversions. Most metric sizes are a little smaller
than the AWG they map to (16 AWG is 1.31 mm², 4 AWG is 21.2 mm²), so when a metric cable
replaces an AWG one on a circuit near its current limit, check the ampacity from the cable's
own datasheet rather than assuming the AWG figure. The 20 AWG house minimum is 0.5 mm².

## How to use it

1. Find the circuit's continuous current. For motors and pumps use the running current, and
   check that the fuse and wire also tolerate the inrush.
2. Measure the run length along the actual harness route, not the straight-line distance.
3. Read the gauge. If the length falls between columns, use the longer column.
4. Apply the house rules on top: nothing smaller than 20 AWG except where a sealed connector
   requires 22 AWG, and the next size up anywhere the wire is flexed, pulled or unsupported.
5. Record amps, length and gauge on the wire list so the choice can be checked later.

## Why length matters

Wire has resistance, so a long run drops voltage before it reaches the load. Ohm's law
gives the drop as current times the wire's resistance, and the resistance grows with length.
A 12 V system has little headroom, so the chart steps up the gauge as the run gets longer to
keep that drop small. This is the voltage divider from DC Volume 1 applied to a real car.
