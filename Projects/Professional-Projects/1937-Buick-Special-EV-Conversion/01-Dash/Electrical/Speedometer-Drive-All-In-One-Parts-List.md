# 01-Dash: Speedometer drive, all-in-one parts list

| | |
|---|---|
| Status | **Chosen speedometer drive** (owner, 2026-11-11). Draft list: nothing ordered |
| Scope | Everything needed to spin the original AC speedometer head with a bought electronic cable drive box (Dakota Digital ECD-200BT-1). The dash board reads speed from CAN and sends the box a speed pulse |
| Sibling list | [`Speedometer-Drive-Parts-List.md`](Speedometer-Drive-Parts-List.md): the make-our-own path (Lin stepper + TMC2209), **superseded** on 2026-11-11 and kept as the rejected alternative. Compared in the section "Compared with making our own" |
| Gate | Same coin torque test as the make-our-own path (open item in [`../Docs/Original-Gauges.md`](../Docs/Original-Gauges.md)). No box maker publishes its output torque, so a box isn't guaranteed to turn a stiff head either |
| Sourcing | The drive box is bought outside DigiKey (owner's exception, 2026-11-11). Every other part is from DigiKey |
| PRD | [`../Docs/PRD.md`](../Docs/PRD.md) v0.4 specifies this drive: FR-1 (the head and the box), FR-33 (the speed pulse, section B here), OQ-20 (where the box sits) and OQ-21 (speedometer conflicts) |

**Price status:** *confirmed* means read on the seller's page, or in a DigiKey quote, on the date given. *Listing* means seen only in search results on 2026-11-11, not on the seller's page. *Estimate* means not looked up. Prices are in US dollars. **DigiKey prices come from the DigiKey quote of 2026-11-11, valid through 2026-12-11,** at the quantities shown, which include spares.

**Spreadsheet:** [`Speedometer-Drive-All-In-One-BOM.xlsx`](Speedometer-Drive-All-In-One-BOM.xlsx) is the issued BOM (Rev A). It has every row with totals, and the DigiKey quote on its own sheet.

## Summary

| Group | Bought parts | Custom parts |
|---|---|---|
| A. Drive box and cable | $361.00 | None if the head's boss takes a 5/8-18 thread-on nut. Otherwise a thread adapter (A2) |
| B. Pulse output on the dash board | $2.44 | None |
| C. Install in the car | $13.50, plus wire and screws | None |
| D. Bench test kit | $2.82, plus wires | None |

The bought parts come to **$379.76**: $361.00 for the box (a listing) and $18.76 from DigiKey (confirmed by quote). Tax, shipping, wire, screws and any thread adapter aren't included. The ESP32, the CAN transceiver and the board's power supply are already in the PRD and aren't counted here (section E).

## A. Drive box and cable

| # | Part | Part number | Maker / seller | Qty | Unit price | Price status | Notes |
|---|---|---|---|---|---|---|---|
| A1 | Electronic cable drive kit, GM thread-on, Bluetooth | ECD-200BT-1 | Dakota Digital / Speedway Motors | 1 | $361 | Listing (Speedway, in stock). $380 confirmed at Firebird Central (DAS-566) and BJ's Offroad on 2026-11-06; $380 listing at Summit Racing and Walmart; $389.61 listing at Lion Parts | Kit: sealed drive unit, about 140 × 89 × 51 mm; 914 mm cable, box end 7/8-18 (22.2 mm), head end 5/8-18 UNF thread-on nut (15.9 mm, 1.41 mm pitch); setup push-button switch. Wires: red 12 V key-on, black ground, brown speed signal, orange setup switch (ground to activate). Reversible rotation direction in its setup menu. Pulse presets 4,000–128,000 pulses per mile (about 2,500–80,000 per km), or AutoCal. Detects a stuck cable. 24-month warranty. Dakota says not to reuse the car's original cable |
| A2 | Thread adapter, boss to 5/8-18 | Not chosen | — | 0 or 1 | — | Not priced | Only if the boss isn't a 5/8-18 male thread. The boss thread isn't measured yet. Isspro says pre-1964 gauges often use 3/4-20 (19.05 mm), which isn't Buick-specific. The head's square socket measured about 2.65 mm, close to the 2.64 mm standard tip, so the cable core should fit (inferred) |

## B. Pulse output on the dash board

The ESP32 makes a square wave whose rate follows CAN speed. A small MOSFET switches the box's speed wire between ground and 12 V. Dakota doesn't publish the brown wire's input levels. Its troubleshooting table only says to look for 1–20 V AC there with a magnetic sensor. A 0/12 V square wave is inside that range, but the stage is **inferred until the bench test (PRD M3) proves it**.

| # | Part | Value / part number | Qty | Unit price | Price status | Notes |
|---|---|---|---|---|---|---|
| B1 | N-channel MOSFET | onsemi 2N7002LT1G (SOT-23, 60 V, 115 mA), DigiKey 2N7002LT1GOSCT-ND | 5 (1 + 4 spare) | $0.26 | Confirmed (DigiKey quote 2026-11-11) | Switches the speed wire to ground. Open drain, so the ESP32 never sees 12 V |
| B2 | Gate resistor | 100 Ω, 1 %, 0805: YAGEO RC0805FR-07100RL, DigiKey 311-100CRCT-ND | 10 (1 + 9 spare) | $0.038 | Confirmed (DigiKey quote 2026-11-11) | ESP32 pin to the gate |
| B3 | Gate pull-down | 100 kΩ, 1 %, 0805: YAGEO RC0805FR-07100KL, DigiKey 311-100KCRCT-ND | 10 (1 + 9 spare) | $0.038 | Confirmed (DigiKey quote 2026-11-11) | Holds the output off while the ESP32 boots |
| B4 | Pull-up to the ignition feed | 4.7 kΩ, 1 %, 0805: YAGEO RC0805FR-074K7L, DigiKey 311-4.70KCRCT-ND | 10 (1 + 9 spare) | $0.038 | Confirmed (DigiKey quote 2026-11-11) | From the drain to the ignition feed through a signal diode, not to the permanent 12 V, so the box, powered only at key-on, gets nothing through it with the key off (owner, 2026-12-03; circuit design, 5.7). About 3 mA when on, and 44 mW at 14.4 V, inside an 0805's 125 mW |
| B5 | Connector pins | Two pins on the harness connector | 2 | — | — | The box sits in the car, so the pulse leaves through the PRD's one harness connector (NFR-5), with a ground return twisted with it, as Dakota advises (J1 pins 9 and 10; owner, 2026-12-03) |

**ESP32 pins used:** one output (LEDC or RMT peripheral). That's fewer than the make-our-own path, which needs UART TX/RX, enable and optional DIAG.

**Pulse rate (inferred):** set the box to the 8,000 pulses per mile preset (about 4,971 per km). At 120 MPH (193 km/h) that's about 267 Hz. Firmware scales the pulse rate to suit the head, so the head's unknown turns per mile is trimmed in code, not with the box's ±25 % adjustment. When CAN goes stale, the firmware ramps the pulses down to zero, which meets FR-28.

## C. Install in the car

| # | Part | Part number | Maker / seller | Qty | Unit price | Price status | Notes |
|---|---|---|---|---|---|---|---|
| C1 | Inline fuse holder, ATO blade | 0FHA0001ZXJ (DigiKey F3347-ND) | Littelfuse / DigiKey | 1 | $11.70 | Confirmed (DigiKey quote 2026-11-11) | For the box's 12 V key-on feed |
| C2 | Fuse, ATO 3 A | 0287003.PXCN (DigiKey F4193-ND) | Littelfuse / DigiKey | 5 (1 + 4 spare) | $0.36 | Confirmed (DigiKey quote 2026-11-11) | Dakota publishes no current draw. 3 A is inferred from the SpeedHut SpeedBox (0.2–1 A draw, 3–5 A fuse) |
| C3 | Wire, 0.5 mm² automotive | Not chosen | DigiKey | Length to suit | — | Not priced | 12 V key-on, ground and pulse. Twist the pulse and ground wires together, as Dakota advises, and keep them away from high-current wires |
| C4 | Box mounting screws | Not chosen | — | 2–4 | — | Not priced | Hole size and spacing not found. Dakota allows under the dash or in the engine bay, never under the car |
| — | Setup switch | Included in A1 | — | — | — | — | Needed for setup only. The Dakota Digital Accessory phone app does the same over Bluetooth |

**Where the box sits:** the 914 mm cable must reach the head without tight bends. Behind the dash or on the cluster itself are both possible. That hasn't been decided (see the comparison).

## D. Bench test kit (before our board exists)

| # | Part | Part number | Qty | Unit price | Price status | Notes |
|---|---|---|---|---|---|---|
| D1 | ESP32 development board | Espressif ESP32-S3-DevKitC-1-N8R8 | — | — | Counted in the sibling list (C1) | Owner's pick (2026-11-11). The same board serves the make-our-own bench kit, so buy it once |
| D2 | N-channel MOSFET, through-hole | onsemi 2N7000 (TO-92), DigiKey 2N7000FS-ND | 2 (1 + 1 spare) | $0.66 | Confirmed (DigiKey quote 2026-11-11) | Breadboard version of B1 |
| D3 | Resistors, through-hole, 0.25 W, 5 % | 100 Ω, 100 kΩ, 4.7 kΩ: Stackpole CF14JT100R, CF14JT100K, CF14JT4K70 (DigiKey CF14JT100RCT-ND, CF14JT100KCT-ND, CF14JT4K70CT-ND) | 5 of each | $0.10 each | Confirmed (DigiKey quote 2026-11-11) | Breadboard versions of B2–B4. Workbook rows D3a–D3c |
| D4 | Breadboard and jumper wires | — | 1 set | — | Estimate | Shared with the make-our-own bench kit |
| — | Bench supply at 12 V | Owner's | — | — | Owned | Powers the box. Its current limit is still unknown |

## E. Shared with the rest of the dash board (not counted here)

Already in the PRD: the ESP32, the CAN transceiver and the 12 V input protection (NFR-1). The board's supply rails aren't chosen yet. **No box reads our CAN frames:** Dakota reads factory OBD-II speed only, and not aftermarket CAN. So the dash board reads CAN on either path.

## Compared with making our own

The owner chose this list on 2026-11-11; the comparison is kept as the record of why. Make-our-own figures are from the sibling list as it stood at 09:00 on 2026-11-11.

| | All-in-one (this list) | Make our own ([sibling list](Speedometer-Drive-Parts-List.md)) |
|---|---|---|
| Bought parts | $379.76, including spares and the bench kit ($361.00 box + $18.76 DigiKey). The bench ESP32 board is counted in the sibling list | About €150 at digikey.lt prices (excluding VAT), plus a CAD 16.09 cable kit and passives. Includes its bench kit and the ESP32 board |
| Lead time | Box listed in stock (Speedway) | Motor on a 16-week DigiKey backorder (estimated in stock 2027-03-03) |
| Custom parts | None, unless the boss needs a thread adapter (A2) | Shaft adapter, motor bracket, boss nut (not costed) |
| On the head | Cable nut on the boss, cable to the box | Motor on a bracket on the boss |
| One-connector rule (NFR-5) | Holds only if the box mounts on the cluster. With the box in the car, the cable or the box must be undone too | Holds: the motor rides on the cluster |
| Direction | Setting in the box's setup menu | Firmware |
| Calibration | Firmware pulse rate, plus the box's ±25 % adjust | Firmware |
| Stiff head | Stuck-cable warning; output torque not published | StallGuard stall detection. Torque roughly known: about 90–95 mNm at 1,650 rpm on 24 V, and about 52 mNm on 12 V (inferred; no 12 V curve published) |
| Unknown behaviour | Maximum rpm, power-up, signal loss and over-range aren't documented | All set by our firmware |
| Firmware | One pulse output | UART stepper control |
| Warranty | 24 months (Dakota) | Our own |
| Sourcing | Box from Speedway or Summit (exception), rest DigiKey | All DigiKey except the Lord Co. cable kit |

**Cold weather (both paths):** Dakota warns that stock heads can get too stiff to turn below freezing, and the car will be driven in freezing weather. The coin torque test needs a cold run either way.

## Other boxes (not chosen)

| Box | Part number | Price | Price status | Notes |
|---|---|---|---|---|
| SpeedHut SpeedBox, no cable | A-299 | $355.49 | Listing (Summit Racing) | Box end 7/8-18 (22.2 mm), so a cable is extra |
| SpeedHut SpeedBox, 5/8-18 thread-on cable | A-368 | About $437 | Listing (JEGS) | The SpeedBox manual lists a GPS antenna, harness and inline fuse in the box. Can run from GPS alone, with no wire from the dash board. The GPS antenna is required for the first pulse calibration. 100–1,650 turns per mile (about 62–1,025 per km; default 1,000, about 621 per km). Pulse input 1–100 V, 500–250,000 pulses per mile (about 311–155,000 per km). 0.2–1 A. Not waterproof. Rotation direction not documented |
| Classic Instruments CI Drive, no cable | SN85-NC | $484 | Listing (Classic Instruments store) | Cable about $100 extra, so about $585. Manual text matches the SpeedBox, so it's probably the same unit (inferred) |
| Abbott Cable-X | — | — | Not priced | Pulse input, DIP switches. Maker pages dated 2015–18, so possibly discontinued |

The Dakota is the recommended box: it's the cheapest one with a cable included, and the only box with a documented direction setting. The head turns forward counter-clockwise seen from the back, and no box documents which way it turns by default.

## Open items

- [ ] Coin torque test (the gate above)
- [ ] Boss thread: outside diameter and pitch (decides A2)
- [ ] Box on the cluster, or in the car (NFR-5; unanswered since 2026-11-06)
- [ ] Dakota's speed input: input type and voltage levels (B1–B4), current draw (C2), maximum output rpm against about 1,650 rpm at 120 MPH (193 km/h), power-up and signal-loss behaviour. Found on the bench (PRD M3)
- [ ] Box mounting holes (C4)
- [ ] Confirm the price on Speedway's page before ordering (A1 is a listing)
- [ ] Re-quote the DigiKey parts if they're ordered after 2026-12-11, when the quote expires
- [ ] Turns per mile, for the firmware pulse scaling (unblocked: the owner repaired the trip meter, 2026-12-04)

## Sources

- Dakota Digital ECD-200BT manual (MAN# 650704A and 650704D): wire colours, setup menu, presets, direction setting, input source limits, stuck-cable warning, cold stiffness, warranty
- [Speedway Motors: ECD-200BT-1](https://www.speedwaymotors.com/Dakota-Digital-ECD-200BT-1-Signal-to-Cable-Drive-Adaptor-Thread,410403.html), [Summit Racing: ECD-200BT-1](https://www.summitracing.com/parts/dak-ecd-200bt-1), [Walmart](https://www.walmart.com/ip/Dakota-Digital-ECD-200BT-1-Signal-to-Cable-Drive-Adaptor-Thread/677301230), [Lion Parts](https://lionparts.com/products/electronic-cable-drive-gm-thread-on-bluetooth): prices
- [Firebird Central (DAS-566)](https://firebirdcentral.com/Electronic_Signal_to_Mechanical_Speedometer_Cable_p/das-566.htm), [BJ's Offroad](https://bjsoffroad.com/electronic-signal-to-mechanical-speedometer-cable-drive-adapter): $380 confirmed 2026-11-06
- SpeedHut SpeedBox instructions (R2-10-16 and R3-6/11): included parts, input range, turns per mile, current draw, fuse
- [Summit Racing: SpeedHut A-299](https://www.summitracing.com/parts/SDU-A-299), [JEGS: SpeedHut A-368](https://www.jegs.com/i/speedhut-036-a-368-a-368-speedbox-with-gm-ford-chrysler-thread-on-cable-5-8-18-gps-vss-to-mechanical-drive-speed-converter), [Classic Instruments: SN85-NC](https://shop.classicinstruments.com/sn85-nc): prices
- DigiKey Quote Worksheet, 2026-11-11, pricing valid through 2026-12-11: every DigiKey price, part number, stock figure and lead time (reproduced on the "DigiKey Quote" sheet of the .xlsx). All transactions with DigiKey are subject to [DigiKey's Terms of Use and Conditions of Order](https://www.digikey.com/en/terms-and-conditions)
