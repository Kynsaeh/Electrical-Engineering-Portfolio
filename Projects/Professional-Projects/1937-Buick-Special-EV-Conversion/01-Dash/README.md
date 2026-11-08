# Dash

The original 1937 dash stays in the car, with our own electronics behind it so it
works as it did from the factory.

**Status:** design. Nothing is built yet.

- `Mechanical/Faceplate/` holds the faceplate drafts v1–v8, as SVGs for a 250 × 137.5 mm plate. Every draft is kept. It also holds `gen_faceplate.py`, which builds the newest draft.
- `Docs/PRD.md` is the requirements draft (v0.2) for the electronics behind the faceplate.
- `Docs/Vendor-Docs/` holds the Dynam Labs VCU+ Quick Start Guide and Plugin Reference Manual. The car uses this VCU, and the dash reads its CAN data.
- **Next:** characterise the original gauges: the speedometer and odometer head, Gas, Water, Oil and the ammeter. The results decide between driving them and the new stepper cluster in the PRD.
