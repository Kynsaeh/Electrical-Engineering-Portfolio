# Brake switch — working notes

## Decision (2026-09-29)

The car keeps its **original Porsche 997 brake-light switch**. We splice into
its wiring rather than fitting a new switch or connector. This is a harness
question, so it is deferred until the harness is built. No RapidHarness Device
yet.

- `Tesla-Brake-Switch-Pinout.xlsx` in this folder is for a Tesla Model S switch
  and **does not apply to this car**. It is kept for reference.
- No pinout for the 997 switch yet. Get it from Porsche's wiring diagram (PIWIS
  / workshop manual), or measure it in the car: back-probe each wire with the
  pedal released and pressed. The wire that goes 0 → 12 V when pressed is the
  brake-light output.

## Modelling plan (from the RapidHarness manual)

- Matings: Loose Wire Ends mate with "other Loose Wire Ends or Terminal Points".
  Splices are not in the mating list.
- So the Device = the switch plus its car wiring up to the tap, with one
  **Loose Wire End per tapped wire**. Signal names like `BRK_SW_LAMP`.
- Harness: our wire ends in a Loose Wire End, mated in the System. The physical
  splice (solder sleeve or butt splice) goes on the harness BOM as a Custom Part.

## Open questions

- [ ] Get the 997 switch pinout (diagram or measurement), with wire colours.
- [ ] The wire schedule sends S-22 (brake NO) and S-23 (brake NC) to the Tesla
      LDU (Q22, unconfirmed). Check the 997 switch gives both states.
- [ ] VCU notes: with the Tesla FDU the brake switch must also go to a VCU
      digital input (DIN-L / DIN-H). Decide whether that is a third tap.
