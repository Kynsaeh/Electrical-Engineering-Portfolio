# Pin map and wiring

Source: engineering handoff, 2026-09-22. Physical header positions for every GPIO below are in `board-header-pinout.md` (decoded from the Waveshare schematic, `ESP32-S3-Relay-6CH-schematic.pdf`). Three separate circuits. **Buttons and LEDs never exceed 3.3 V. Only relay contacts carry 12 V, and a relay contact has no electrical path back to the ESP32.** 12 V on any GPIO destroys it.

## ESP32 pin allocation

| GPIO | Function | Notes |
| --- | --- | --- |
| 4, 5, 6, 7 | Buttons P, R, N, D | `INPUT_PULLUP`, active-low. 4–6 proven on this board by Build A's EAS node |
| 9, 10, 11, 12 | LEDs P, R, N, D | LEDC channels |
| 13 | spare | was the fault LED; the faceplate has four LEDs (2026-09-22) |
| 15, 16 | CAN TX, RX | to SN65HVD230 D and R pins. Transceiver VCC is 3V3 |
| 1, 2, 41, 42 | Relay CH1–4 (P, R, N, D) | board-fixed, active-high through PC817 optos. **Verified on bench 2026-09-23** with the relay exerciser: HIGH closes the contact, click heard, pin read-back matches, terminals empty (bench test 7) |
| 45 | Relay CH5 (park brake) | board-fixed, strapping pin, output only |
| 46 | Relay CH6 (spare) | board-fixed, strapping pin |
| 21 | Buzzer | board-fixed |
| 38 | Onboard RGB (node health) | board-fixed, WS2812B |

**Do not use:** GPIO 0 and 3 (strapping), 17/18 (RS485 transceiver), 19/20 (USB), 26–32 (flash), 43/44 (UART0 log). **Spare:** 8, 14, 39, 40, 47, 48, probably 35–37.

**Board facts.** Every GPIO is high-impedance at reset, so every relay stays open during boot (seen 2026-09-23: exerciser boots with CH1-4 LOW, no click, bench test 7). Each channel exposes COM, NO, NC on screw terminals, 10 A at 30 VDC. Power 7–36 VDC or USB-C. The onboard buck is 36 V max, so a fuse and TVS go upstream.

## Faceplate harness, 10 conductors

| Wire | Board end | Faceplate end |
| --- | --- | --- |
| 1 | GPIO 4 | P button, leg 1 |
| 2 | GPIO 5 | R button, leg 1 |
| 3 | GPIO 6 | N button, leg 1 |
| 4 | GPIO 7 | D button, leg 1 |
| 5 | GND pin | all four button leg 2, commoned at faceplate |
| 6 | GPIO 9 | P LED anode |
| 7 | GPIO 10 | R LED anode |
| 8 | GPIO 11 | N LED anode |
| 9 | GPIO 12 | D LED anode |
| 10 | a different GND pin | all four LED cathodes, commoned at faceplate |

- Keep the two grounds separate all the way back, joined only at the board. A shared return lets LED PWM current bounce the button reference and produce phantom presses.
- Series resistor, if bench test 5 says one is needed, goes at the board end. Bench test 5 (2026-09-22): 12.75 mA, none needed.
- Small series resistor plus clamp on the button lines at the board.
- Red or amber LEDs only at 3.3 V. Green, blue and white will be dim and inconsistent.

## Relay screw terminals, 12 V side

| Channel | COM | Contact used | Goes to |
| --- | --- | --- | --- |
| CH1 | switched +12 V | NO | VCU `PrkSw` input |
| CH2 | switched +12 V | NO | VCU `RevSw` input |
| CH3 | switched +12 V | NO | VCU `NtrlSw` input |
| CH4 | switched +12 V | NO | VCU `DrvSw` input |
| CH5 | park brake feed **?** | **NC** | park brake, de-energized = locked |
| CH6 | — | — | spare |

- Gear relays use NO so a dead node asserts no gear. Park brake uses NC so a dead node leaves it locked.
- Relay commons come from a **fused, ignition-switched** 12 V, never permanent battery.
- VCU pins for `PrkSw` / `RevSw` / `NtrlSw` / `DrvSw` are set by the calibration lead in AEMCal via `*_InputSelect`: **? (calibration lead)**. The VCU275 manual defaults (read 2026-09-24) are DrvSw B-19 and RevSw A-38, both digital 12 V = on, but NtrlSw B-43 and PrkSw B-45 are **analog** pins that take 5 V sensor power or sensor ground, never 12 V. The "switched +12 V" column above is only right for the two digital pins until the calibration lead reassigns the other two. Full table and the car harness in `Harness/README.md`.

## CAN termination

CAN3 is terminated at the VCU. Remove the 120 Ω from the SN65HVD230 breakout. The Pi dash HAT's termination DIP stays OFF. Extra terminators cause intermittent, temperature-dependent errors that look like firmware bugs.
