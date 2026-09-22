# LED and buzzer behavior

Solid means confirmed, and nothing else ever looks solid. Three temporal states on the gear LEDs, on purpose: a driver glancing sideways can tell blinking from solid but cannot reliably tell 2 Hz from 4 Hz.

| Indicator | Pattern | Meaning |
| --- | --- | --- |
| P / R / N / D | Solid | VCU confirms this gear |
| P / R / N / D | Fast blink (150 ms), one LED | Requested, not yet confirmed (up to 1.5 s grace) |
| P / R / N / D | All four pulsing together (600 ms, dim) | Truth stale or unknown: no VCU frame for 3 s |
| All | Dark | Unpowered. Never used to mean "unknown" |
| Fault | Off | Normal |
| Fault | Slow blink | Not shift-ready (`Start_Safe` = 0) |
| Fault | Solid | Truth stale, no VCU |
| Fault | Fast blink | Last request refused or expired |
| Buzzer | One chirp | Request sent |
| Buzzer | Two chirps | Request refused or not ready |
| Onboard RGB | Green / red | Node health: truth fresh / stale |

## Timing constants

| Name | Value | Where |
| --- | --- | --- |
| Debounce | 40 ms | buttons |
| Reverse hold | 600 ms (`REVERSE_HOLD_MS`) | tune by feel on the faceplate |
| Grace | 1500 ms | request to confirmation |
| Stale | 3000 ms | no `0x2F0A000` |
| Fast blink | 150 ms | requested, refused |
| Slow pulse | 600 ms | unknown |

## Rules

- **Boot to unknown.** The panel pulses at power-on until the VCU is heard from. It never assumes a gear.
- **Blink timing runs from a FreeRTOS task, never `loop()`.** A frozen blink looks solid, and solid means confirmed.
- Simultaneous presses are ignored.
- LEDs stay on LEDC channels so PWM is available as the only brightness control if the prewired LEDs glare at night.
