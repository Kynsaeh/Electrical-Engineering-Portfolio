# ChargeReadout

State of charge in the CHARGE window, plus the HV READY lamp in the small box beside it.

**Provide:** SOC %, charging (plugged in and charging), and HV ready (contactors closed, drive enabled).

- 10 segments of 10% each, x 226–353, y 276–296. Lit `amber`; under 20% `red`; while charging `cyan`.
- Percent in `readout-sm`, right-aligned at x 428, baseline 304, over a `888` ghost; `%` in `unit`.
- `READY` in `status`, centred x 513, baseline 303: `cyan` with `glow-cyan` when HV is ready, `amber-ghost` when not.
- Printed `CHARGE` and `HV` legends in `legend-red`.

**Don't** show READY in amber or red — cyan only, so it never reads as a warning.
