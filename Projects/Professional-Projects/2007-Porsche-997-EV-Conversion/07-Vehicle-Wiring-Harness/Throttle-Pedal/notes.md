# Throttle (accelerator) pedal — working notes

Notes for building the accelerator pedal in RapidHarness and the harness that
plugs into it.

## Which pedal

- The car keeps the **OEM Porsche 997 accelerator pedal** (wire schedule Rev AC,
  Connector Index: "Accelerator pedal | OEM 997 | 6 circuits | Dual channel,
  confirmed by Dynam | no drawing on file").
- Porsche part number seen on RennTech: `997 423 021 03` (latest version). Not
  checked against the car's pedal.
- Porsche wiring diagrams call the pedal connector K190 (web search summary,
  not verified).

## Sources

- `Throttle-Pedal-Pinout.xlsx`: **unverified**, from the Dynam Labs VCU+ Quick
  Start Guide diagrams (pages 11 and 13). Six pedal pins: 2× +5 V, 2× sensor
  signal, 2× signal GND. **No pin numbers.**
- RennTech thread "Searching for 997 accelerator pedal pin out / wiring diagram":
  someone else converting a 997 to EV asked the same question; no pinout was
  given.
- No connector part number or drawing anywhere.

## Wire schedule Rev AC (`Porsche-997-EV-Wire-Schedule_8.xlsx`, OneDrive)

| Wire | Pedal pin | VCU+ pin | Gauge | Zone |
|---|---|---|---|---|
| S-40 | Track 1 | J2-18 (Analog Input 1) | 0.5 mm² | Z2 |
| S-41 | Track 2 | J2-19 (Analog Input 2) | 0.5 mm² | Z2 |
| S-42 | Supply | J1-28 (+5 V A) | 0.5 mm² | Z2 |
| S-43 | Return | J2-28 (analog GND) | 0.5 mm² | Z2 |

The schedule has **4 wires but the pedal has 6 pins**: Dynam ties the two +5 V
pins together and the two GND pins together. Where that join happens (at the
pedal plug or with a splice) is not in the schedule. Harness to-do.

## Decision (2026-09-29)

The pedal and its connector stay in the car. We **splice into the car's pedal
wiring** rather than fitting a new plug, the same approach as the brake switch
(`Porsche-Brake-Switch/notes.md`). Deferred with the brake switch until the
pedal wires are identified. No RapidHarness Device yet.

- The DME (engine computer) must no longer be on those wires, or its 5 V
  supply fights the VCU+ 5 V. Cut them back to the tap, not just add to them.

## Modelling plan (same as the brake switch)

- Device = the pedal plus its car wiring up to the tap, with one **Loose Wire
  End per tapped wire** (Matings: Loose Wire Ends mate with other Loose Wire
  Ends or Terminal Points).
- Signals keep each wire separate so the harness can join them:
  `APP_5V_1`, `APP_5V_2`, `APP_SIG_1`, `APP_SIG_2`, `APP_GND_1`, `APP_GND_2`.
- Harness: our wires end in Loose Wire Ends mated in the System; the splices
  go on the harness BOM as Custom Parts.

## To do

- [ ] Read the pedal label; confirm part number.
- [ ] Identify the six pedal wires in the car (colours) from the Porsche wiring
      diagram or by back-probing with the key on: two ~5 V supplies, two
      grounds, two signals that move with the pedal.
- [ ] Build the pedal Device (Loose Wire Ends).
- [ ] Harness: decide where the two +5 V and two GND pins join.
