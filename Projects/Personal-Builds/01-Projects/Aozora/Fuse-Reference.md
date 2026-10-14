# Fuse Reference

Blade fuse colors and the fuse-to-wire pairing used on Aozora harnesses. The house rule is in
the [Low-Voltage Wiring Guide](../../../../Library/Design-Guides/Low-Voltage-Wiring-Guide.md):
the fuse protects the wire, so its rating sits at or below the wire's ampacity.

Blade fuse colors are standardized (ISO 8820-3), so the same color means the same rating from
every maker. Originals in [`Source-Charts/`](Source-Charts): the charts appear to come from an
automotive electrical textbook chapter; record the title and edition here when known.

## 1. Fuse color by rating

| Amps | Standard blade (ATO / ATC) | Mini (ATM / APM) | Maxi (APX) |
|-----:|---------------------------|------------------|------------|
| 1 | Dark green | | |
| 2 | Gray | | |
| 2.5 | Purple | | |
| 3 | Violet | | |
| 4 | Pink | | |
| 5 | Tan | Tan | |
| 6 | Gold | | |
| 7.5 | Brown | Brown | |
| 9 | Orange | | |
| 10 | Red | Red | |
| 14 | Black | | |
| 15 | Blue | Blue | |
| 20 | Yellow | Yellow | Yellow |
| 25 | White (natural) | Natural | |
| 30 | Green | Green | Green |
| 40 | | | Amber |
| 50 | | | Red |
| 60 | | | Blue |
| 70 | | | Brown |
| 80 | | | Natural |

Red, blue, brown and yellow each appear in two families at different ratings. Read the
rating off the fuse body, never the color alone, when a mini and a maxi are both on the bench.

## 2. Fuse to minimum wire gauge

The smallest wire allowed behind each fuse, so a fault current up to the fuse rating never
exceeds the wire's ampacity. Gauges come from the ampacity floor in the
[Wire Gauge Reference](Wire-Gauge-Reference.md); if that floor changes, regenerate this table.

| Fuse (A) | Minimum wire | Floor it clears (A) |
|---------:|-------------:|--------------------:|
| 5 | 20 AWG (0.5 mm²) | 9 |
| 7.5 | 20 AWG (0.5 mm²) | 9 |
| 10 | 18 AWG (0.8 mm²) | 12 |
| 15 | 16 AWG (1.0 mm²) | 15 |
| 20 | 14 AWG (2.0 mm²) | 21 |
| 25 | 12 AWG (3.0 mm²) | 27 |
| 30 | 10 AWG (5.0 mm²) | 36 |
| 40 | 8 AWG (8.0 mm²) | 48 |
| 50 | 6 AWG (13 mm²) | 72 |
| 60 | 6 AWG (13 mm²) | 72 |
| 70 | 6 AWG (13 mm²) | 72 |
| 80 | 4 AWG (19 mm²) | 96 |

This is the minimum for protection. Voltage drop over the run usually asks for a larger
wire; take whichever is bigger.

## 3. Picking the fuse

1. Find the circuit's continuous current, including every load on the circuit at once.
2. Pick the smallest standard rating at or above 125% of that current, so the fuse does not
   age and nuisance-trip at full load. Motors and pumps also need headroom for inrush; check
   the fuse's time-current curve rather than oversizing.
3. Check the wire: the fuse rating must be at or below the wire's ampacity, and at or above the
   minimum gauge in Section 2. If it is not, change the wire, not the fuse.
4. Choose the family by current and space: standard and mini blades to 30 A, maxi from 20 A to
   80 A. Above that, use a bolt-down fuse such as MIDI or MEGA, outside this table's scope.
5. Record fuse rating and family on the wire list beside the gauge.
