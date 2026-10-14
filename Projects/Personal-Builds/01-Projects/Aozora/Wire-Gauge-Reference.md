# Wire Gauge Reference

Wire sizing for 12 V circuits. Section 1 is the Aozora table and the one to design from.
Section 2 keeps the supplier charts it was checked against. The house rules it implements are in
the [Low-Voltage Wiring Guide](../../../../Library/Design-Guides/Low-Voltage-Wiring-Guide.md).

## 1. Aozora recommended wire size, 12 V

Each cell is **AWG (nominal mm²)**. Length is the **total wire length in the circuit**: feed
plus return when both are wires, feed only when the return is the chassis.

| Amps | 3 ft | 5 ft | 7 ft | 10 ft | 15 ft | 20 ft | 25 ft | 30 ft |
|-----:|---:|---:|---:|---:|---:|---:|---:|---:|
| 5 | 20 (0.5) | 20 (0.5) | 20 (0.5) | 18 (0.8) | 16 (1) | 14 (2) | 14 (2) | 12 (3) |
| 7.5 | 20 (0.5) | 18 (0.8) | 18 (0.8) | 16 (1) | 14 (2) | 12 (3) | 12 (3) | 12 (3) |
| 10 | 18 (0.8) | 18 (0.8) | 16 (1) | 14 (2) | 12 (3) | 12 (3) | 10 (5) | 10 (5) |
| 15 | 16 (1) | 16 (1) | 14 (2) | 12 (3) | 12 (3) | 10 (5) | 8 (8) | 8 (8) |
| 20 | 14 (2) | 14 (2) | 14 (2) | 12 (3) | 10 (5) | 8 (8) | 8 (8) | 6 (13) |
| 25 | 12 (3) | 12 (3) | 12 (3) | 10 (5) | 8 (8) | 8 (8) | 6 (13) | 6 (13) |
| 30 | 10 (5) | 10 (5) | 10 (5) | 10 (5) | 8 (8) | 6 (13) | 6 (13) | 6 (13) |
| 40 | 8 (8) | 8 (8) | 8 (8) | 8 (8) | 6 (13) | 6 (13) | 4 (19) | 4 (19) |
| 50 | 6 (13) | 6 (13) | 6 (13) | 6 (13) | 6 (13) | 4 (19) | 4 (19) | 2 (32) |
| 60 | 6 (13) | 6 (13) | 6 (13) | 6 (13) | 6 (13) | 4 (19) | 2 (32) | 2 (32) |
| 80 | 4 (19) | 4 (19) | 4 (19) | 4 (19) | 4 (19) | 2 (32) | 2 (32) | 1/0 (52) |
| 100 | 2 (32) | 2 (32) | 2 (32) | 2 (32) | 2 (32) | 2 (32) | 1/0 (52) | 1/0 (52) |
| 150 | 1/0 (52) | 1/0 (52) | 1/0 (52) | 1/0 (52) | 1/0 (52) | 1/0 (52) | 2/0 (70) | 2/0 (70) |
| 200 | 3/0 (85) | 3/0 (85) | 3/0 (85) | 3/0 (85) | 3/0 (85) | 3/0 (85) | 3/0 (85) | 4/0 (107) |

**How the table was built**

- Voltage drop at or below 3% of 12 V (0.36 V), per the house rule: current × wire resistance
  per foot × length. Resistance is annealed copper at 20 °C; the step rounding in the table
  covers the extra resistance of a hot wire.
- An ampacity floor, so a short run can never be sized below what the wire can carry
  thermally. The floor is ABYC 105 °C free-air ratings derated by 40% for bundling and
  underhood heat. Replace these with the cable datasheet's bundled ratings when sizing a real
  harness; they are deliberately conservative.
- Even AWG sizes only, matching what is stocked. Metric sizes are the nominal automotive
  sizes from Section 2.
- A cell reading "larger" means the next size beyond 4/0, which is outside this table's scope.

| AWG | mm² | Ampacity floor (A) |
|----:|----:|---:|
| 20 | 0.5 | 9 |
| 18 | 0.8 | 12 |
| 16 | 1 | 15 |
| 14 | 2 | 21 |
| 12 | 3 | 27 |
| 10 | 5 | 36 |
| 8 | 8 | 48 |
| 6 | 13 | 72 |
| 4 | 19 | 96 |
| 2 | 32 | 126 |
| 1/0 | 52 | 171 |
| 2/0 | 70 | 198 |
| 3/0 | 85 | 228 |
| 4/0 | 107 | 276 |

**Rules that sit on top of the table**

- Nothing smaller than 20 AWG (0.5 mm²), except 22 AWG where a sealed connector requires it.
- Next size up where the wire is flexed, pulled, unsupported, or carries a motor's inrush.
- Sensor grounds: under 0.1 V drop, not 3%. Size those by calculation, not from this table.
- Fuse at or below the wire's ampacity, never above.
- Record amps, length and gauge on the wire list so the choice can be checked later.

## 2. Supplier charts (reference only)

Source of these charts is not recorded; add it here when known. Originals:
[Wire-Gauge-12V-Table.jpg](Source-Charts/Wire-Gauge-12V-Table.jpg) and
[Wire-Gauge-Metric-AWG-Table.jpg](Source-Charts/Wire-Gauge-Metric-AWG-Table.jpg).

### 12 V recommended wire gauge (AWG) by length in feet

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

**Why this chart is reference only.** It is a voltage-drop chart with no thermal limit: it
allows 18 AWG at 40 A over 3 ft, which is far beyond any ampacity rating for 18 AWG. Its
allowed drop is also looser than the house 3% rule (it works out near 10%), and it does not
say whether length is one-way or round trip. Use it only to sanity-check Section 1.

### Metric cable size to AWG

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
own datasheet rather than assuming the AWG figure.

## 3. How to use it

1. Find the circuit's continuous current. For motors and pumps use the running current, and
   check that the fuse and wire also tolerate the inrush.
2. Measure the wire length along the actual harness route, not the straight-line distance.
   Add the return wire if there is one.
3. Read the gauge from Section 1. If the length falls between columns, use the longer column.
4. Apply the rules listed under the table.
5. Record amps, length and gauge on the wire list.

## 4. Why length matters

Wire has resistance, so a long run drops voltage before it reaches the load. Ohm's law gives
the drop as current times the wire's resistance, and the resistance grows with length. A 12 V
system has little headroom, so the gauge steps up as the run gets longer to keep that drop
small. This is the voltage divider from DC Volume 1 applied to a real car.
