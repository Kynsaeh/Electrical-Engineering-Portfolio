# Renesas

Renesas RA practice in VS Code with the Renesas extensions and FSP 6.6.0.
`MyFirstProject/` blinks LED1 (P104) once a second on a BGK-RA6E2 board
(R7FA6E2BB3CFM, Cortex-M33): a bare-metal FSP project built with CMake and
the LLVM toolchain, and flashed through the board's on-board J-Link.

`ToggleLedWithButton/` (in progress) toggles the LEDs each time user switch S1
(P304) is pressed, using the External IRQ driver (r_icu) on IRQ9 instead of
polling. It started as a copy of `MyFirstProject/` with the blink code removed.

`PwmLedBrightness/` sets the brightness of LED1 (P104) with 1 kHz PWM from the
General PWM Timer (r_gpt), on GPT1 output GTIOC1B. Each press of user switch S1
(P304) steps LED1 to the next of four levels (25%, 50%, 75% and 100%), and the
press after 100% turns it off. S1 is polled. Verified on the board. It also
started as a copy of `MyFirstProject/`.
