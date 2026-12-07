# LED and buzzer behaviour

Solid means confirmed, and nothing else ever looks solid. The faceplate has **four LEDs and no separate fault LED** (changed 2026-09-22 on the bench; the handoff documents still describe a fifth LED on GPIO 13). A fault is all four flashing together like hazards. A driver glancing sideways can tell one solid LED from one blinking LED from all four moving, and a hard flash from a dim pulse, but cannot reliably tell 2 Hz from 4 Hz, so no two patterns differ only by rate.

| Indicator | Pattern | Meaning |
| --- | --- | --- |
| P / R / N / D | One LED solid | VCU confirms this gear |
| P / R / N / D | One LED fast blink (150 ms), **the confirmed gear's LED dark meanwhile** | Button held (armed, not yet sent) or requested and not yet confirmed (up to 1.5 s grace). The chirp marks the moment it is sent. The old gear comes back solid if the press is cancelled or refused. See `Shared/Decisions/2026-09-23-confirmed-led-dark-while-requesting.md` |
| P / R / N / D | **All four flashing hard together (150 ms), for 2 s** | **Fault (hazards): last request refused or expired, or D/R pressed while not shift-ready, or any press while truth is stale** |
| P / R / N / D | All four pulsing together (600 ms, dim) | Truth stale or unknown: no VCU frame for 3 s |
| All | Dark | Unpowered. Never used to mean "unknown" |
| Buzzer | One chirp | Request sent |
| Buzzer | Two chirps | Request refused or not ready |
| Onboard RGB | Green / amber / red | Node health: truth fresh / fresh but not shift-ready (`Start_Safe` = 0) / stale. Stage 1 shows magenta instead of green |

Not shift-ready has no standing indication on the faceplate. It shows on the RGB, the dash shows the reason as text, and a D or R press while not ready gets the hazard flash and two chirps.

## Timing constants

| Name | Value | Where |
| --- | --- | --- |
| Debounce | 40 ms | buttons |
| Press hold | 150 ms (`PRESS_HOLD_MS`) | every gear: held alone this long before the request is sent; LED blinks from the press |
| Reverse hold | 150 ms (`REVERSE_HOLD_MS`), same as press hold | was 600 ms; see `Shared/Decisions/2026-09-22-reverse-hold-same-as-other-gears.md` |
| Grace | 1500 ms | request to confirmation |
| Stale | 3000 ms | no `0x2F0A000` |
| Fast blink | 150 ms | requested (one LED), hazards (all four) |
| Slow pulse | 600 ms | unknown |
| Hazard hold | 2000 ms (`HAZARD_MS`) | how long all four flash after a refusal |

## Rules

- **Boot to unknown.** The panel pulses at power-on until the VCU is heard from. It never assumes a gear.
- **Blink timing runs from a FreeRTOS task, never `loop()`.** A frozen blink looks solid, and solid means confirmed.
- Every press arms its gear and blinks at once, and the confirmed gear's LED goes dark until the request settles (v0.7 onward, owner decision 2026-09-23). During a normal shift exactly one LED is lit. The request is sent only when that button has been held alone for the press hold. A second button joining cancels the press; releasing early sends nothing. That is how simultaneous presses are ignored (v0.4 onward; v0.3 fired on the press edge and could not reject a human two-finger press).
- LEDs stay on LEDC channels so PWM is available as the only brightness control if the prewired LEDs glare at night.
