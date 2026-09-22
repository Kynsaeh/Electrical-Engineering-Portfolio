# ESP32-S3-Relay-6CH — 40-pin header pinout

Decoded from the Waveshare schematic netlist (`ESP32-S3-Relay-6CH-schematic.pdf` in this folder, copied from the NAS at `Company Documents\Diagrams, pinouts, spec sheets\`). Header connectors H1 and H2 on the schematic; the board silkscreen labels each position with its GPIO name. **Wire by the silkscreen label.** The position column is only there to tell you which side of the socket to look on.

The socket is a Raspberry Pi Pico HAT footprint: two rows of 20. H2 is Pico positions 1–20 (the side with TXD0 at the end), H1 is Pico positions 21–40 (the side with 5V at the end, across from TXD0). Eight GND pins, in the Pico positions (3, 8, 13, 18, 23, 28, 33, 38).

## Official header diagram

`ESP32-S3-Relay-6CH-header-pinout.png` is Waveshare's own header diagram (USB-C at the top). Checked against the schematic decode below on 2026-09-22: every position agrees. In that diagram the **right column, top to bottom, is Side A positions 1–20** (TXD, RXD, GND, IO13, IO14, IO15, IO16, GND, IO47, IO48, IO17, IO18, GND, IO35, IO36, IO37, IO38, GND, IO11, IO12) and the **left column, top to bottom, is Side B positions 40 down to 21** (5V, VSYS, GND, 3V3, 3V3, IO10, IO9, GND, IO8, IO7, 3V3, IO6, GND, IO5, IO4, IO40, IO39, GND, IO3, IO21). It also confirms the relay control pins CH1–6 = GPIO 1, 2, 41, 42, 45, 46, buzzer GPIO 21, RGB GPIO 38, RS485 on GPIO 17/18.

## Board photo and callouts

`ESP32-S3-Relay-6CH-board-callouts.png` (Waveshare product photo, numbered) and `ESP32-S3-Relay-6CH-board-legend.png` (the matching legend) are in this folder. Legend, so it is searchable:

| # | Item | # | Item |
| --- | --- | --- | --- |
| 1 | ESP32-S3-WROOM-1U module | 11 | DC power screw terminal, 7–36 V |
| 2 | Six relays, ≤10 A 250 V AC or ≤10 A 30 V DC per contact | 12 | PWR / RXD / TXD indicators (RXD, TXD are RS485) |
| 3 | Optocoupler isolation (relay drive) | 13 | WS2812 RGB LED, GPIO 38 |
| 4 | Digital isolation | 14 | USB-C: power, flashing, serial |
| 5 | Isolated power supply | 15 | Passive buzzer, GPIO 21 |
| 6 | TVS diode | 16 | RESET button |
| 7 | Ceramic gas discharge tube | 17 | BOOT button (GPIO 0) |
| 8 | Relay screw terminals, COM / NO / NC per channel | 18 | SMA antenna connector (IPEX pigtail from the 1U module) |
| 9 | 40-pin Pico HAT header, silkscreen carries GPIO names | 19 | RS485 120 Ω termination jumper |
| 10 | RS485 terminal A+ / B− / G | 20 | Relay control pin silkscreen: CH1–6 = IO 1, 2, 41, 42, 45, 46 |

Orientation in the photo: relays and the 18-way relay terminal along the top edge, USB-C / BOOT / RESET / DC terminal along the bottom edge, module and SMA at bottom left. The 40-pin header runs horizontally through the middle of the board. In that view the **upper row** reads TXD RXD GND IO13 IO14 IO15 IO16 GND … IO12 left to right (Side A below) and the **lower row** reads 5V VSYS GND 3V3 IO10 IO9 GND IO8 IO7 GND … (Side B, position 40 at the left end). The six red relay LEDs sit just below the relays (callout 3) and must stay dark through stages 0–2.

## Side A (H2, Pico positions 1–20)

| Pos | Signal | Shifter use |
| --- | --- | --- |
| 1 | TXD0 (GPIO 43) | serial log, do not use |
| 2 | RXD0 (GPIO 44) | serial log, do not use |
| 3 | GND | |
| 4 | GPIO 13 | spare (was the fault LED; the faceplate has four LEDs) |
| 5 | GPIO 14 | spare |
| 6 | GPIO 15 | CAN TX to SN65HVD230 D (stage 2+) |
| 7 | GPIO 16 | CAN RX from SN65HVD230 R (stage 2+) |
| 8 | GND | |
| 9 | GPIO 47 | spare |
| 10 | GPIO 48 | spare |
| 11 | GPIO 17 | RS485 TXD1, do not use |
| 12 | GPIO 18 | RS485 RXD1, do not use |
| 13 | GND | |
| 14 | GPIO 35 | spare (module is N8, no octal PSRAM, so these are free) |
| 15 | GPIO 36 | spare |
| 16 | GPIO 37 | spare |
| 17 | GPIO 38 | onboard RGB data, do not use |
| 18 | GND | **LED cathode common return** |
| 19 | GPIO 11 | **N LED anode** |
| 20 | GPIO 12 | **D LED anode** |

## Side B (H1, Pico positions 21–40)

| Pos | Signal | Shifter use |
| --- | --- | --- |
| 21 | GPIO 21 | onboard buzzer drive, do not use |
| 22 | GPIO 3 | strapping, do not use |
| 23 | GND | |
| 24 | GPIO 39 | spare |
| 25 | GPIO 40 | spare |
| 26 | GPIO 4 | **P button** |
| 27 | GPIO 5 | **R button** |
| 28 | GND | **button common return** |
| 29 | GPIO 6 | **N button** |
| 30 | 3V3 | (Pico RUN position, tied to 3V3) |
| 31 | GPIO 7 | **D button** |
| 32 | GPIO 8 | spare |
| 33 | GND | |
| 34 | GPIO 9 | **P LED anode** |
| 35 | GPIO 10 | **R LED anode** |
| 36 | 3V3 | LDO output, CAN transceiver VCC (stage 2+) |
| 37 | 3V3 | |
| 38 | GND | |
| 39 | VSYS | = 5 V rail through a 0 Ω link. Do not feed |
| 40 | 5V | 5 V rail (USB or buck output). Do not feed while on USB |

## Not on the header

GPIO 0 (BOOT key), 1, 2, 41, 42, 45, 46 (relay CH1–CH6 through 4.7 kΩ into PC817 optos, active-high), 19/20 (USB D−/D+), 26–32 (flash).

## Board facts from the schematic

- Module is **ESP32-S3-WROOM-1U** (external antenna via the IPEX connector J3, no PSRAM). WiFi/OTA in stage 3 needs the antenna fitted.
- Power: USB-C 5 V through a Schottky, or 7–36 V terminal into an XL1509 buck. Both land on the 5 V rail. An SGM2212 LDO makes 3V3. The relay coils run from an isolated B0505S 5 V module, so relay coil current never flows through the logic ground.
- Every GPIO in the shifter pin map (4–7, 9–13, 15, 16) goes only to the module and the header. Nothing else on the board loads them.
- Relay drive: GPIO, 4.7 kΩ, PC817 LED. At reset the GPIO is high-impedance, no opto current, relay open.
