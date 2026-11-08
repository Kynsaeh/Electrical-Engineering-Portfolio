# PanelStrip

The main EV page: the original panel's five windows as one strip, letterboxed at y 160–320 on the 800 × 480 screen.

**Provide:** speed, gear, motor power (kW, negative for regen), state of charge, HV ready, charging state, and the MODE channel value.

- Background: `void` with the static print at the README's geometry.
- Lit layers: `SpeedReadout` (with PRND), `PowerBar`, `ChargeReadout` (with HV READY), `ModeReadout`.
- Above and below the strip stays `void`.
