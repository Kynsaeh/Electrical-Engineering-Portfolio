# 01-Dash: Speedometer Drive, Parts List

| | |
|---|---|
| Status | Draft, 2026-11-06. Nothing ordered |
| Scope | Everything needed to spin the original AC speedometer head with our own stepper motor, controlled by the dash board |
| Gate | **Don't order until the coin torque test reads about 20 g or less at 100 mm** (open item in [`../Docs/Original-Gauges.md`](../Docs/Original-Gauges.md)). Above that, the motor choice changes |
| PRD | [`../Docs/PRD.md`](../Docs/PRD.md) v0.3 still specifies an X27 speedometer and drum counters. This list follows the owner's direction to reuse the original head (not final) |

**Price status:** *confirmed* means read on the seller's page on 2026-11-06. *Listing* means seen only in search results, because the seller's page blocked automated reading. *Estimate* means not looked up. Prices are in the seller's currency.

## Summary

| Group | Bought parts | Custom parts |
|---|---|---|
| A. Motor and drive train | €44.30 + CAD 16.09, plus cents for connector parts | Shaft adapter, bracket, boss nut (not costed) |
| B. Driver circuit on the dash board | About $3 for the chip, plus a few dollars of passives | None |
| C. Bench test kit | About $7 for the driver module, plus a capacitor and wires | None |

The bought parts come to under $100. The ESP32, the CAN transceiver and the board's power supply are already in the PRD and aren't counted here (section D).

## A. Motor and drive train

| # | Part | Part number | Maker / seller | Qty | Unit price | Price status | Notes |
|---|---|---|---|---|---|---|---|
| A1 | Stepper motor, NEMA 11 | SC2818M1504-A | Nanotec (EU shop) | 1 | €44.30 | Confirmed | 28 × 28 × 41.5 mm, Ø5 mm shaft about 20 mm long, 1.5 A, 1.45 Ω, 1.25 mH, 135 mNm holding, 0.14 kg. About 52 mNm at 1,650 rpm on 12 V. Rated −20 to 50 °C ambient. US shop price and shipping not checked |
| A2 | Motor cable housing, 6-way | 51065-0600 | Molex | 1 | Under $1 | Estimate | Mates the motor's 53253-0670 connector (Nanotec drawing). The drawing also shows a 300 mm lead; check whether the motor ships with it before ordering A2–A4 |
| A3 | Crimp contacts | 50212-8000 | Molex | 4, plus spares | Cents each | Estimate | Pins used: 1 black (A), 3 green (A\\), 4 red (B), 6 blue (B\\) |
| A4 | Motor wire, 4 conductors, 0.13 mm² | — | Any | Length to suit | — | Not priced | The drawing's lead is 0.13 mm² (UL 1430). Length from the board to the head not known yet |
| A5 | Speedometer cable make-up kit: 3.30 mm core, 3,048 mm long, tip, washer, staking tool | Pioneer CA-4001 (Lord Co. 114CA-4001) | Lord Co. | 1 | CAD 16.09 | Confirmed | Gives the 2.64 mm square tip for the head's socket. The Lord Co. page doesn't state the tip size; a similar Eckler's kit states a 2.64 mm square end |
| A6 | Shaft adapter, 5 mm bore to the 3.30 mm core | Custom | Machined | 1 | — | Not costed | A short core stub between the adapter and the tip takes up misalignment |
| A7 | Motor bracket on the head's input boss | Custom | Machined or printed | 1 | — | Not costed | Must clear the trip-reset knob (28.02 mm out from the can's back face). Should also tie to the can or the enclosure, not hang off the boss alone (inferred, for vibration) |
| A8 | Nut cut to the boss thread | Custom, or taken from a cable end | — | 1 | — | Not costed | Boss thread not measured yet |
| A9 | Screws, M2.5, length = bracket thickness + up to 2.5 mm | ISO 7380 or ISO 4762 | Any | 4 | Cents each | Estimate | Motor holes: 4 × M2.5 on 23 mm centres, at least 2.5 mm deep |

## B. Driver circuit on the dash board

Values follow the standard application circuit in the TMC2209 datasheet (Rev. 1.09, 2023-02-16) unless marked inferred.

| # | Part | Value / part number | Qty | Unit price | Price status | Notes |
|---|---|---|---|---|---|---|
| B1 | Stepper driver IC | Analog Devices TMC2209-LA-T (QFN28, 5 × 5 mm) | 1 | About $2.50–3 | Listing | 4.75–29 V supply, 2 A RMS / 2.8 A peak, UART, internal step generator, StallGuard4 stall detection. The datasheet warns that PCB heat becomes critical at 1.4 A RMS or more |
| B2 | Bulk capacitor, motor supply | At least 100 µF, low ESR, 35 V or more | 1 | — | Estimate | Close to the chip. The voltage rating is inferred |
| B3 | Decoupling, motor supply | 100 nF, 50 V, X7R | 1–2 | Cents | Estimate | At the VS pins |
| B4 | Charge-pump capacitor | 22 nF, 50 V, from CPI to CPO | 1 | Cents | Estimate | |
| B5 | Charge-pump capacitor | 100 nF, from VCP to VS | 1 | Cents | Estimate | 50 V rating inferred |
| B6 | Internal 5 V regulator capacitor | 2.2–4.7 µF ceramic, on 5VOUT | 1 | Cents | Estimate | |
| B7 | Logic supply decoupling | 100 nF, on VCC_IO (3.3 V) | 1 | Cents | Estimate | Inferred, standard practice |
| B8 | Current-sense resistors | 150 mΩ, 1 %, 0.5 W, low-inductance film | 2 | Cents | Estimate | Caps the motor current at 1.35 A RMS in hardware (datasheet table). Run at about 1.0–1.2 A set over UART |
| B9 | UART resistor | 1 kΩ | 1 | Cents | Estimate | Joins the ESP32's TX to the driver's one-wire PDN_UART pin |
| B10 | Enable pull-up | 10 kΩ, ENN to VCC_IO | 1 | Cents | Estimate | Inferred. Keeps the motor off while the ESP32 boots; the datasheet warns that full current flows at power-up until the chip is set |
| B11 | Motor connector on the board | To match the motor cable (A2–A4) | 1 | — | Not chosen | |

**ESP32 pins used:** UART TX, UART RX, enable, plus DIAG (optional, for stall detection). STEP and DIR aren't needed, because the speed is sent over UART; tie them as the datasheet's UART circuit shows.

**Fallback:** the TMC2240 (about $6.60, listing) if the head needs more current than the TMC2209 can give.

## C. Bench test kit (before our board exists)

| # | Part | Part number | Seller | Qty | Unit price | Price status | Notes |
|---|---|---|---|---|---|---|---|
| C1 | ESP32 development board | Not chosen | — | 1 | — | Not priced | Match the dash board's ESP32 once the PRD names one |
| C2 | Stepper driver module | BIGTREETECH TMC2209 V1.3 | BIQU | 1 | About $7 | Listing | |
| C3 | Capacitor across the module's motor supply | 100 µF, 35 V or more | Any | 1 | Cents | Estimate | |
| C4 | Breadboard and jumper wires | — | Any | 1 set | — | Estimate | |
| C5 | CAN transceiver module (only for CAN tests) | SN65HVD230 breakout or similar | Any | 1 | — | Not priced | Optional. Speeds can be typed in over USB at first |
| — | Stepper motor | A1 | — | — | — | — | The same motor, moved to the car later |
| — | Bench supply at 12 V | Owner's | — | — | — | Owned | Expect under 1 A (estimate: about 3.5 W of coil heat at 1.1 A). The supply's current limit is still unknown |

## D. Shared with the rest of the dash board (not counted here)

Already in the PRD: the ESP32, the CAN transceiver, the 12 V input protection, the 12 V to 5 V buck and the 3.3 V regulator.

- **Motor feed:** the driver's 12 V must come from the protected side of the board's input, because the TMC2209's limit is 29 V.
- **Supply sizing:** add up to 1 A at 12 V for the speedometer drive (estimate), for the small-gauge board sizing.

## Open items

- [ ] Coin torque test (the gate above)
- [ ] Boss thread: outside diameter and pitch (A7, A8)
- [ ] Does the motor ship with the 300 mm lead (A2–A4)?
- [ ] Motor temperature rating (−20 to 50 °C) vs a summer car interior and freezing-weather use
- [ ] Confirm the listing prices (B1, C2) and Nanotec's US price and shipping
- [ ] Which ESP32 the dash board uses (C1)

## Sources

- [Nanotec SC2818M1504-A product page](https://www.nanotec.com/eu/en/products/2454-sc2818m1504-a): price, holding torque, torque curve
- [Nanotec SC2818M1504-A drawing (PDF)](https://www.nanotec.com/fileadmin/files/Datenblaetter/Schrittmotoren/SC2818/M/SC2818M1504-A.pdf): dimensions, shaft, connector, pin-out, temperature range
- TMC2209 datasheet, Rev. 1.09 (2023-02-16): supply range, current rating, application circuit, sense resistor table, UART wiring
- [Pioneer CA-4001 kit at Lord Co.](https://lordco.com/Product/Speedometer-Cable-Make-Up-Kit-120-114CA-4001): price and contents
- [Eckler's cable core kit](https://www.ecklers.com/speedometer-cable-core-replacement-kit-70-long-42-49686-1.html): 2.64 mm square end
