# 01-Dash: Speedometer drive, parts list

> **Superseded (owner, 2026-11-11). Don't order from this list.** The owner chose a hybrid: a bought cable drive box (Dakota Digital ECD-200BT-1) turns the original speedometer head, and our own board drives the four small-gauge steppers. The chosen speedometer drive is in [`Speedometer-Drive-All-In-One-Parts-List.md`](Speedometer-Drive-All-In-One-Parts-List.md), and the requirements are in [`../Docs/PRD.md`](../Docs/PRD.md) v0.4. This list and [`Speedometer-Drive-DigiKey-BOM.xlsx`](Speedometer-Drive-DigiKey-BOM.xlsx) are kept as the rejected alternative and aren't maintained.
>
> **One row still applies:** C1, the ESP32-S3-DevKitC-1-N8R8 bench board. The all-in-one list's bench kit (row D1) points here for it.

| | |
|---|---|
| Status | **Superseded**, 2026-11-11 (see above). Last updated as a draft on 2026-11-11. Nothing ordered |
| Scope | Everything needed to spin the original AC speedometer head with our own stepper motor, controlled by the dash board |
| Gate | **Don't order until the coin torque test reads about 20 g or less at 100 mm** (open item in [`../Docs/Original-Gauges.md`](../Docs/Original-Gauges.md)). Above that, the motor choice changes |
| PRD | [`../Docs/PRD.md`](../Docs/PRD.md) v0.3 still specifies an X27 speedometer and drum counters. This list follows the owner's direction to reuse the original head (not final) |
| Sourcing | DigiKey only. Every bought part has a DigiKey part number unless it's flagged **Not on DigiKey**. None of the DigiKey listings checked on 2026-11-11 showed a Marketplace (third-party) seller |

**Price status:** *confirmed* means read on the seller's page on the date given. *Listing* means seen only in search results, or the page didn't make the price break clear. *Estimate* means not looked up. Prices are in the seller's currency. DigiKey prices dated 2026-11-11 were read on digikey.lt, in euros excluding VAT, because digikey.com blocks automated reading. US prices in dollars will come from uploading the CSV to DigiKey BOM Manager.

## Summary

| Group | Bought parts | Custom parts |
|---|---|---|
| A. Motor and drive train | €76.91 motor, €26.92 screws (minimum 50), under €1 of connector parts, plus CAD 16.09 for the cable kit (not on DigiKey) | Shaft adapter, bracket, boss nut (not costed) |
| B. Driver circuit on the dash board | €5.19 for the chip, €0.25 for the motor header, plus a few euros of passives | None |
| C. Bench test kit | €27.05 driver board and €13.32 ESP32 board, plus a capacitor and the optional CAN board | None |

The bought parts come to about €150 at digikey.lt prices, plus the cable kit and the passives. The dash board's own ESP32, CAN transceiver and power supply are already in the PRD and aren't counted here (section D).

## A. Motor and drive train

The 2026-11-06 draft used the Nanotec SC2818M1504-A, which DigiKey doesn't sell. On 2026-11-11 the owner chose a DigiKey motor instead, the Lin WO-211-20-02-RO. Its mounting and shaft match the Nanotec's, so the bracket design doesn't change.

| # | Part | Part number | Maker / DigiKey P/N | Qty | Unit price | Price status | Notes |
|---|---|---|---|---|---|---|---|
| A1 | Stepper motor, NEMA 11 | WO-211-20-02-RO | Lin Engineering / 2090-WO-211-20-02-RO-ND | 1 | €76.91 | Confirmed 2026-11-11 | 28.2 mm square, body 51.1 mm, Ø5 mm round shaft 20.1 mm long, Ø22 mm pilot, 0.20 kg. 1.3 A per phase (the datasheet doesn't say RMS or peak), 1.9 Ω, 117 mNm holding. No inductance given. The only torque curve is at 24 V (1.3 A, half step): about 90–95 mNm at 1,650 rpm and 75–80 mNm at 2,000 rpm, read off the graph. No 12 V curve is published. It has the same torque per amp as the Nanotec (90 mNm/A), so on 12 V it should come close to the Nanotec's 52 mNm at 1,650 rpm (inferred). Four flying leads, 622 mm long: red A+, blue A−, green B+, black B−. Ambient −20 to 50 °C, case 60 °C max. **Out of stock: 16-week backorder, and DigiKey estimates 32 in stock by 2027-03-03** |
| A2 | Motor lead housing, 4-way | 51065-0400 | Molex / WM19011-ND | 1 | €0.10 | Confirmed 2026-11-11 | Micro-Latch, 2.00 mm pitch. Crimped onto the motor's leads; mates B11 |
| A3 | Crimp contacts | 50212-8000 | Molex / WM4561CT-ND | 4, plus spares | About €0.02 | Listing | For 24–30 AWG (0.05–0.2 mm²) wire. Sold on cut tape; the lowest price break DigiKey showed was 100. The Lin datasheet doesn't give the lead wire size |
| A4 | Extra motor wire | — | — | — | — | Not needed (inferred) | The 622 mm leads should reach the board behind the cluster. Only if they don't: 4 conductors, the same size as the leads |
| A5 | Speedometer cable make-up kit: 3.30 mm core, 3,048 mm long, tip, washer, staking tool | Pioneer CA-4001 (Lord Co. 114CA-4001) | Lord Co. / **Not on DigiKey** | 1 | CAD 16.09 | Confirmed 2026-11-06 | Gives the 2.64 mm square tip for the head's socket. The Lord Co. page doesn't state the tip size; a similar Eckler's kit states a 2.64 mm square end. An auto-parts store item, so it needs the owner's OK as an exception |
| A6 | Shaft adapter, 5 mm bore to the 3.30 mm core | Custom | Machined | 1 | — | Not costed | A short core stub between the adapter and the tip takes up misalignment |
| A7 | Motor bracket on the head's input boss | Custom | Machined or printed | 1 | — | Not costed | Must clear the trip-reset knob (28.02 mm out from the can's back face). The motor body is 51.1 mm long. Should also tie to the can or the enclosure, not hang off the boss alone (inferred, for vibration) |
| A8 | Nut cut to the boss thread | Custom, or taken from a cable end | — | 1 | — | Not costed | Boss thread not measured yet |
| A9 | Screws, M2.5 × 6 mm, pan head, stainless | RM2.5X6MM 2701 | APM Hexseal / 335-RM2.5X6MM2701-ND | 4 (minimum order 50) | €26.92 per 50 | Confirmed 2026-11-11 | Motor holes: 4 × M2.5 on 23.1 mm centres, at least 3.0 mm deep. Length = bracket thickness plus up to 3.0 mm, so 6 mm suits a 3 mm bracket; the bracket isn't designed yet. The only M2.5 × 6 mm stainless screw found on DigiKey. Not stocked: 10-week lead time |

## B. Driver circuit on the dash board

Values follow the standard application circuit in the TMC2209 datasheet (Rev. 1.09, 2023-02-16) unless marked inferred. The passives are 0805 (owner, 2026-11-11); their part numbers are in the CSV.

| # | Part | Value / part number | Qty | Unit price | Price status | Notes |
|---|---|---|---|---|---|---|
| B1 | Stepper driver IC | Analog Devices TMC2209-LA-T (QFN28, 5 × 5 mm), DigiKey 175-TMC2209-LA-TCT-ND (cut tape) | 1 | €5.19 | Confirmed 2026-11-11 | 4.75–29 V supply, 2 A RMS / 2.8 A peak, UART, internal step generator, StallGuard4 stall detection. The datasheet warns that PCB heat becomes critical at 1.4 A RMS or more |
| B2 | Bulk capacitor, motor supply | At least 100 µF, low ESR, 35 V or more | 1 | — | Estimate | Close to the chip. The voltage rating is inferred |
| B3 | Decoupling, motor supply | 100 nF, 50 V, X7R | 1–2 | Cents | Estimate | At the VS pins |
| B4 | Charge-pump capacitor | 22 nF, 50 V, from CPI to CPO | 1 | Cents | Estimate | |
| B5 | Charge-pump capacitor | 100 nF, from VCP to VS | 1 | Cents | Estimate | 50 V rating inferred |
| B6 | Internal 5 V regulator capacitor | 2.2–4.7 µF ceramic, on 5VOUT | 1 | Cents | Estimate | |
| B7 | Logic supply decoupling | 100 nF, on VCC_IO (3.3 V) | 1 | Cents | Estimate | Inferred, standard practice |
| B8 | Current-sense resistors | 150 mΩ, 1 %, 0.5 W, low-inductance film | 2 | Cents | Estimate | Caps the motor current at 1.35 A RMS in hardware (datasheet table). Run at about 1.0–1.2 A set over UART, which stays under the motor's 1.3 A rating |
| B9 | UART resistor | 1 kΩ | 1 | Cents | Estimate | Joins the ESP32's TX to the driver's one-wire PDN_UART pin |
| B10 | Enable pull-up | 10 kΩ, ENN to VCC_IO | 1 | Cents | Estimate | Inferred. Keeps the motor off while the ESP32 boots; the datasheet warns that full current flows at power-up until the chip is set |
| B11 | Motor connector on the board | Molex 53253-0470, Micro-Latch 4-way vertical header, DigiKey WM19006-ND | 1 | €0.25 | Confirmed 2026-11-11 | Mates A2. The right-angle version is 53254-0470 (WM19001-ND, €0.25, 93 in stock). Pick one when the board is laid out |

**ESP32 pins used:** UART TX, UART RX, enable, plus DIAG (optional, for stall detection). STEP and DIR aren't needed, because the speed is sent over UART; tie them as the datasheet's UART circuit shows.

**Fallback:** the TMC2240 (about $6.60, listing) if the head needs more current than the TMC2209 can give.

### Schematic of the driver circuit (draft, 2026-11-11)

A text draft of the section B circuit for review before it's drawn in a CAD tool. Pin numbers and pin ties come from the TMC2209 datasheet, Rev. 1.08: pinout (Figure 2.1, section 2.2), standard application circuit (Figure 3.1), configuration pins (section 3.4) and single-wire UART (Figure 4.1). Labels such as B4 are the rows in the table above. Ties marked *inferred* aren't stated in the datasheet. Nets with the same name are connected. ESP32-S3 GPIO numbers get picked at board layout.

**The board around it.** Only the speedometer drive is drawn in detail. The other blocks are in the PRD (section D).

```text
Car 12 V --> [12 V input protection] --+--> +12V_MOT --> U1 VS (motor supply)
                                       |
                                       +--> [12 V to 5 V buck] --> [3.3 V regulator] --> +3V3 --> ESP32-S3, U1 VCC_IO

CAN bus <--> [CAN transceiver] <--> ESP32-S3 (built-in TWAI controller)
ESP32-S3 --> small-gauge driver and X27 gauges (small-gauge work, not drawn here)
```

**Driver IC**

```text
                     U1  TMC2209-LA-T (B1), QFN28 5 x 5 mm
                +------------------------------------+
+12V_MOT  ------| 22 VS                       OA1 24 |------  MOT_A+   J1 pin 1, red
+12V_MOT  ------| 28 VS                       OA2 21 |------  MOT_A-   J1 pin 2, blue
VCP       ------|  6 VCP                      OB1 26 |------  MOT_B+   J1 pin 3, green
CP_IN     ------|  5 CPI                      OB2  1 |------  MOT_B-   J1 pin 4, black
CP_OUT    ------|  4 CPO                      BRA 23 |------  SENSE_A
+5V_TMC   ------|  8 5VOUT                    BRB 27 |------  SENSE_B
+3V3      ------| 15 VCC_IO                  VREF 17 |--x     open (current set over UART)
TMC_UART  ------| 14 PDN_UART                STEP 16 |------  GND (inferred: no internal pull-down)
TMC_ENN   ------|  2 ENN                      DIR 19 |------  GND
TMC_DIAG  ------| 11 DIAG                 MS1_AD0  9 |------  GND (UART address 0)
TMC_INDEX ------| 12 INDEX                MS2_AD1 10 |------  GND (UART address 0)
                |                          SPREAD  7 |------  GND (StealthChop)
                |                             CLK 13 |------  GND (internal clock)
                |                           STDBY 20 |------  GND (standby not used)
                |                               - 25 |------  GND (unused pin)
                |                          GND 3, 18 |------  GND
                |                            die pad |------  GND (vias to the GND plane)
                +------------------------------------+
```

**Supply, charge pump and sense parts.** Place each one close to its pin (datasheet 3.1).

```text
+12V_MOT --+--------------+--------------+          CP_IN   --[ B4 22 nF 50 V ]---- CP_OUT
           |              |              |
       (+) B2          B3 100 nF      B5 100 nF     +5V_TMC --[ B6 4.7 µF ]-------- GND
       100 µF 35 V     50 V X7R       50 V X7R      +3V3    --[ B7 100 nF ]-------- GND
           |              |              |
          GND            GND            VCP         SENSE_A --[ B8 150 mΩ 1 % ]---- GND
                                                    SENSE_B --[ B8 150 mΩ 1 % ]---- GND
```

**ESP32-S3 to the driver**

```text
ESP32-S3 UART TX ---[ B9 1 kΩ ]---+
                                  +------------- TMC_UART   (U1 pin 14, PDN_UART)
ESP32-S3 UART RX -----------------+

                        +3V3
                          |
                    [ B10 10 kΩ ]
                          |
ESP32-S3 GPIO, enable ----+--------------------- TMC_ENN    (U1 pin 2: high = motor off)
ESP32-S3 GPIO, optional ------------------------ TMC_DIAG   (U1 pin 11: high on a stall or driver error)
ESP32-S3 GPIO, optional ------------------------ TMC_INDEX  (U1 pin 12: step pulses, to check the speed)
```

**Motor connector**

```text
J1  Molex 53253-0470 (B11)             Motor plug: A2 housing + A3 contacts on the motor's leads
pin 1  MOT_A+  (U1 OA1)  -------------  red    A+
pin 2  MOT_A-  (U1 OA2)  -------------  blue   A-
pin 3  MOT_B+  (U1 OB1)  -------------  green  B+
pin 4  MOT_B-  (U1 OB2)  -------------  black  B-
```

**Notes**

- J1's pin order is our choice. The lead colours are from the Lin datasheet. A different stepper uses the same circuit, but check its lead colours.
- Pins are tied this way because the firmware sets these registers over UART (datasheet GCONF, IHOLD_IRUN and VACTUAL):
  - `pdn_disable = 1`: PDN_UART works as the UART.
  - `I_scale_analog = 0`: internal current reference, so VREF is left open.
  - `mstep_reg_select = 1`: microsteps come from the register, not MS1/MS2.
  - Run current goes in `IHOLD_IRUN`.
  - Speed goes in `VACTUAL`. STEP is ignored while VACTUAL isn't 0.
  - The `shaft` bit sets direction. The head turns counter-clockwise seen from the back.
- The B10 pull-up keeps the motor off until those registers are set. The datasheet (section 8, "Attention") warns that with ENN enabled at power-up, the default full current (IRUN = 31) flows for a short moment until a lower setting is sent.
- INDEX is optional. With `index_step = 1` it toggles on every step from the internal step generator, so the ESP32 can count it to check the speed.
- Datasheet warnings (3.1):
  - Keep the VS voltage slope below 1 V/µs.
  - The motor can feed energy back into +12V_MOT when it slows down quickly or the driver is switched off, so +12V_MOT needs the board's overvoltage protection.
  - Connect the 5VOUT capacitor straight to the die pad, and put as many vias under the pad as possible.

## C. Bench test kit (before our board exists)

| # | Part | Part number | Maker / DigiKey P/N | Qty | Unit price | Price status | Notes |
|---|---|---|---|---|---|---|---|
| C1 | ESP32 development board | ESP32-S3-DevKitC-1-N8R8 | Espressif / 1965-ESP32-S3-DEVKITC-1-N8R8-ND | 1 | €13.32 | Confirmed 2026-11-11 | Owner's pick, 2026-11-11 (DigiKey lists the N8 version as obsolete). 8 MB flash and 8 MB PSRAM. The PSRAM takes GPIO35–37, and the bench needs only 3–4 pins. 0 in stock on digikey.lt; stock varies by region. The dash board uses the same chip (ESP32-S3) |
| C2 | Stepper driver board | TMC2209-BOB | Analog Devices / 505-TMC2209-BOB-ND | 1 | €27.05 | Confirmed 2026-11-11 | DigiKey files it as an evaluation board. 181 in stock. Replaces the BIGTREETECH module in the 2026-11-06 draft, which isn't on DigiKey |
| C3 | Capacitor across the board's motor supply | Panasonic EEU-FR1V101 (100 µF, 35 V, radial) | Panasonic / not checked | 1 | Cents | Estimate | |
| C4 | Breadboard and jumper wires | Not picked | — | 1 set | — | Not priced | Not in the CSV. Add DigiKey parts if wanted |
| C5 | CAN transceiver board (only for CAN tests) | Adafruit 5708 CAN Pal (TJA1051T/3, 3.3 V logic) | Adafruit / not checked | 1 | — | Not priced | Optional. Works with the ESP32-S3's built-in CAN (TWAI) controller. Speeds can be typed in over USB at first |
| — | Stepper motor | A1 | — | — | — | — | The same motor, moved to the car later |
| — | Bench supply at 12 V | Owner's | — | — | — | Owned | Expect under 1 A (estimate: about 4.6 W of coil heat at 1.1 A). The supply's current limit is still unknown |

## D. Shared with the rest of the dash board (not counted here)

Already in the PRD: the ESP32, the CAN transceiver, the 12 V input protection, the 12 V to 5 V buck and the 3.3 V regulator.

- **Motor feed:** the driver's 12 V must come from the protected side of the board's input, because the TMC2209's limit is 29 V.
- **Supply sizing:** add up to 1 A at 12 V for the speedometer drive (estimate), for the small-gauge board sizing.

## Open items

- [ ] Coin torque test (the gate above)
- [ ] Lin motor torque on 12 V at 1,650–2,000 rpm (A1): no 12 V curve is published, so measure it on the bench
- [ ] Lin motor stock (A1): backorder, DigiKey estimates 2027-03-03
- [ ] Lin rated current (A1): 1.3 A, but RMS or peak isn't stated. Keep the TMC2209 run current at or below 1.3 A until it's known
- [ ] Lin lead wire size: must suit the 24–30 AWG (0.05–0.2 mm²) contacts (A3)
- [ ] Do the 622 mm leads reach the board (A4)?
- [ ] Boss thread: outside diameter and pitch (A7, A8)
- [ ] Bracket thickness, which sets the screw length (A9)
- [ ] Motor temperature rating (−20 to 50 °C ambient, 60 °C case) vs a summer car interior and freezing-weather use
- [ ] Cable kit (A5) isn't on DigiKey: owner's exception needed
- [ ] Board header, vertical or right-angle (B11): decide at board layout
- [ ] US prices in dollars: upload the CSV to DigiKey BOM Manager
- [x] Nanotec motor not on DigiKey (A1): replaced by the Lin WO-211-20-02-RO (owner, 2026-11-11)
- [x] Which ESP32 for the bench (C1): ESP32-S3-DevKitC-1-N8R8 (owner, 2026-11-11)

## Sources

- [Lin Engineering WO-211-20-02 datasheet (PDF)](https://lin-docs.s3-us-west-2.amazonaws.com/datasheets/digi-key/hybrid-steppers/WO-211-20-02.pdf): dimensions, ratings, wiring, temperature, 24 V torque curve
- DigiKey listings read on digikey.lt, 2026-11-11: [WO-211-20-02-RO](https://www.digikey.lt/en/products/detail/lin-engineering/WO-211-20-02-RO/11564491), [ESP32-S3-DevKitC-1-N8R8](https://www.digikey.lt/en/products/detail/espressif-systems/ESP32-S3-DEVKITC-1-N8R8/15295894), and keyword searches for 51065-0400, 0502128000, 53253-0470, 53254-0470, TMC2209-LA-T, TMC2209-BOB and RM2.5X6MM
- [Nanotec SC2818M1504-A product page](https://www.nanotec.com/eu/en/products/2454-sc2818m1504-a): the motor in the first draft. Its 12 V torque curve is the comparison used for A1
- TMC2209 datasheet, Rev. 1.09 (2023-02-16): supply range, current rating, application circuit, sense resistor table, UART wiring
- [TMC2209 datasheet, Rev. 1.08 (2022-05-25), DigiKey copy (PDF)](https://media.digikey.com/pdf/Data%20Sheets/Trinamic%20Motion%20Control%20PDFs/TMC2209_Rev.1.08.pdf): pin numbers, Figure 3.1, configuration pins, Figure 4.1 and the GCONF, IHOLD_IRUN and VACTUAL registers for the schematic. analog.com timed out on 2026-11-11, so Rev. 1.09 wasn't re-read
- [Pioneer CA-4001 kit at Lord Co.](https://lordco.com/Product/Speedometer-Cable-Make-Up-Kit-120-114CA-4001): price and contents
- [Eckler's cable core kit](https://www.ecklers.com/speedometer-cable-core-replacement-kit-70-long-42-49686-1.html): 2.64 mm square end
