# DTM06-12S console connector pinout (gear selector harness, Rev A)

Written 2026-09-25. Same cavity assignment as `BM_Faceplate_ICD_RevA.csv` and the wire list; those CSVs are the source of truth for RapidHarness, so change them too if a cavity moves. The owner's working copy of this table is `OneDrive\01 Designs\DTM06-12S Pinouts.xlsx`.

Wire by the **silkscreen label** on the board. The photo column only says which side of the 40-pin header to look on (`../ESP32-S3-Relay-6CH-header-pinout.png`, USB-C at the top; positions are Pico positions per `../board-header-pinout.md`).

| Cavity | Signal | Board silkscreen | Where in the header photo (USB-C at top) | Pico pos | Faceplate end |
| --- | --- | --- | --- | --- | --- |
| DTM.1 | BTN_P | IO4 | left column, 15th from top | 26 | P button leg 1 |
| DTM.2 | BTN_R | IO5 | left column, 14th | 27 | R button leg 1 |
| DTM.3 | BTN_N | IO6 | left column, 12th | 29 | N button leg 1 |
| DTM.4 | BTN_D | IO7 | left column, 10th | 31 | D button leg 1 |
| DTM.5 | BTN_RTN | GND (between IO6 and IO5) | left column, 13th | 28 | all button leg 2 |
| DTM.6 | spare | | | | cavity plug |
| DTM.7 | LED_P | IO9 | left column, 7th | 34 | P LED anode (red) |
| DTM.8 | LED_R | IO10 | left column, 6th | 35 | R LED anode (yellow) |
| DTM.9 | LED_N | IO11 | right column, 19th | 19 | N LED anode (white) |
| DTM.10 | LED_D | IO12 | right column, 20th (bottom) | 20 | D LED anode (green) |
| DTM.11 | LED_RTN | GND (just above IO11) | right column, 18th | 18 | all LED cathodes |
| DTM.12 | spare | | | | cavity plug |

In the board product photo (`../ESP32-S3-Relay-6CH-board-callouts.png`, header running left to right): every button wire and the P and R LED wires are on the **lower row** (5V at its left end). LED_N, LED_D and LED_RTN are the last three pins at the **right end of the upper row**.

## Which part goes where

| Side | Part | Contacts | Wedge | Why |
| --- | --- | --- | --- | --- |
| Harness from the board | **DTM06-12S plug** (the smaller block, flexible latches on its sides) | size 20 **sockets** | WM-12S | The board end sources the voltage (3.3 V pull-ups, LED drive), so it gets the recessed socket contacts. The plug is the free cable end. |
| Faceplate | **DTM04-12P receptacle** (the bigger open shroud the plug slides into) | size 20 **pins** | WM-12P | Passive side (buttons and LEDs only). The receptacle is the panel part; use the panel-mount version or a short pigtail. |

- Size 20 contacts take 16 to 22 AWG; the wire list says 22 AWG. Confirm contact part numbers against the TE catalogue before buying.
- Cavity numbers are moulded on the wire-entry face of both parts. Read them there when inserting contacts; cavity 1 mates with cavity 1.
- Cavities 6 and 12 get cavity plugs. They keep the two returns from sitting next to each other.

## Rules that do not move

- Nothing on this connector ever sees more than 3.3 V. The relay screw terminals carry the 12 V and are not on this connector.
- `BTN_RTN` (DTM.5) and `LED_RTN` (DTM.11) are both ground at the board but stay two separate wires all the way to the faceplate. A shared return lets LED PWM current bounce the button reference and produce phantom presses.
- The four button leg 2s splice into one `BTN_RTN` and the four LED cathodes splice into one `LED_RTN`, both at the faceplate. Those are the only splices on the console side.
- Inline parts at the board end: 1 kΩ series plus clamp diode on each button line, 47 Ω series on LED_N and LED_D, nothing on LED_P and LED_R (their LEDs carry sealed resistors).
