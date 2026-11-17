# X27 SPI Test

Bench-only PlatformIO program: an ESP32 drives the DRV8908-Q1EVM straight over SPI, through
the EVM's J8 header, and steps one X27 gauge stepper on OUT1–OUT4. It replaces the PC → COM7
→ MSP430 route, which tops out at about 64 °/s because of its 9600-baud link.

It isn't M1 firmware. It exists to prove the SPI link and run the X27 up to Juken's 600 °/s.

## Hardware

- **ESP32:** Dash Brain's board (classic ESP32, CP2102, MAC `58:2a:bd:d3:b9:e8`, COM8).
- **EVM:** DRV8908-Q1EVM, VM = 5 V on J7. **The EVM's MSP430 must be held in reset:** jumper
  from J12 pin 2 (RESET) to J12 pin 1 (GND). The STATUS LED stops blinking. The MSP430 sits
  on the same SPI lines through 0 Ω links (R10–R15), so it has to let go of them.
- **Motor:** uxcell "X27.168" clone on the EVM's terminals: pin 1 → OUT1, pin 2 → OUT2,
  pin 4 → OUT3, pin 3 → OUT4.

| J8 pin | Signal | ESP32 |
|---|---|---|
| 1 | GND | GND |
| 2 | 3.3 V (EVM LDO) | not connected |
| 3 | nSCS | GPIO5 |
| 4 | SCLK | GPIO18 |
| 5 | SDI | GPIO23 |
| 6 | SDO | GPIO19 |
| 7 | nSLEEP | GPIO27 |
| 8 | nFAULT | GPIO26 (open drain, 10 kΩ pull-up R16 on the EVM) |

J8 pin numbers come from TI's EVM design files (MD020B PcbDoc pad names).

**Power-up order:** reset jumper fitted, then VM on J7, then the ESP32's USB.

## SPI

Mode 1 (CPOL 0, CPHA 1) at 1 MHz, MSB first, one 16-bit frame per nSCS low (TI SLVSEC9C
section 8.5). Write = `(addr << 8) | data`. Read = `0x4000 | (addr << 8)`. The top byte of
every reply is a status byte, `1 1 OT OLD OCP UVLO OVP NPOR`, so its top two bits must read
`11`. For a write, the bottom byte is the register's old value. During a move the program
checks both on every step, so each SPI write is confirmed.

## What it does

On boot it wakes the chip (nSLEEP high, 1 ms) and reads IC_STAT, CONFIG_CTRL, OP_CTRL_1 and
OLD_CTRL_1. It prints PASS when the frames are valid and CONFIG_CTRL's IC_ID reads 2
(DRV8908-Q1). **Nothing moves on boot.**

Then it waits for commands typed in the serial monitor:

| Command | Does |
|---|---|
| `r` | Read the four registers and nFAULT again |
| `h` | CLR_FLT, OLD_CTRL_1 = 0x0F (open-load detection off on HB1–HB4), hold state 0x66 |
| `o` | Outputs off (OP_CTRL_1 = 0x00) |
| `z [speed]` | Zero: 320° counter-clockwise into the stop (default 100 °/s, capped at Juken's 150), then back off 5° |
| `s [deg] [speed] [count] [accel]` | Sweep clockwise and back. Defaults 270°, 250 °/s, 3 times, 3000 °/s² |
| `x` | Outputs off and nSLEEP low |

- **Step table** (OP_CTRL_1): 0x66 → 0x56 → 0x95 → 0x99 → 0x59 → 0x65 turns the shaft
  counter-clockwise (observed on the bench); reversed turns it clockwise. Each state is 1/3°.
- **Sweep profile:** starts and stops at 200 °/s (under Juken's 250 °/s start-stop speed),
  ramps to the peak speed. Peak is capped at 600 °/s (Juken SP-X27-e-C, p. 10).
- **Travel limit:** a sweep never goes past 300° from the counter-clockwise stop. On
  2026-11-17 a 300° sweep that started 6° off the stop buzzed at the far end, so this
  clone travels less than about 306° (Juken's figure is 315°).
- Every move and zero ends with outputs off. Any key stops a move at once; the position is
  then lost, so zero again.
- **Missed steps:** mark where the flag sits after `z`. After each sweep it should land on
  the mark again. Off the mark, or buzzing at a stop, means steps were missed.

## Build and flash

From PowerShell in this folder. This board's auto-reset works, so no button press is needed:

1. Run `pio run -t upload`.
2. Run `pio device monitor` (115200 baud).

Close the monitor before the next upload. Both bench boards come up as COM8 when plugged in
alone, so check that esptool printed this board's MAC. Reflash
[Dash Brain](../Dash-Brain/README.md) onto the board before the CAN tests.
