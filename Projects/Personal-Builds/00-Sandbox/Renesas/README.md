# Renesas

Renesas RA practice in VS Code with the Renesas extensions and FSP 6.6.0.
`MyFirstProject/` blinks LED1 (P104) once a second on a BGK-RA6E2 board
(R7FA6E2BB3CFM, Cortex-M33): a bare-metal FSP project built with CMake and
the LLVM toolchain, and flashed through the board's on-board J-Link.

`ToggleLedWithButton/` (in progress) toggles the LEDs each time user switch S1
(P304) is pressed, using the External IRQ driver (r_icu) on IRQ9 instead of
polling. It started as a copy of `MyFirstProject/` with the blink code removed.

`PwmLedBrightness/` (in progress) sets LED brightness with PWM from the General
PWM Timer (r_gpt): LED1 (P104) on GPT1 output GTIOC1B and LED2 (P112) on GPT3
output GTIOC3B. It also started as a copy of `MyFirstProject/`.
