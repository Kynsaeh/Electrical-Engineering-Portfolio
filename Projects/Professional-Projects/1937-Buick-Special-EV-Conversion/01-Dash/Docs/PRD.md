# 01-Dash: Product requirements (PRD)

| | |
|---|---|
| Status | **Draft v0.42** (2026-12-05), for review |
| Scope | Electronics and firmware behind the new instrument faceplate |
| Faceplate | [`../Mechanical/Faceplate/faceplate_v10.svg`](../Mechanical/Faceplate/faceplate_v10.svg), plate 250 × 137.5 mm: option 1 with the original look, opening onto the speedometer head's own dial, the gear scale P R N D from the top. Drawn at full size, with the green turn arrows beside Charge and Battery °C, on [`AZR-BUICK-TS-003`](../Mechanical/Faceplate/AZR-BUICK-TS-003_Dash-Face-As-Chosen_A3.pdf) rev B |

**Decided** means agreed with the owner. **Proposed** means it's my default until someone reviews it. Open questions are numbered **OQ-n** and listed in section 9.

## 1. Summary

The 1937 Buick Special is being converted to electric drive, using a Tesla Model 3 motor. The original instrument cluster gets a new faceplate that looks factory 1937, with EV legends. Behind it, a custom board reads the EV system over CAN and drives the following:
- the four small-gauge needles, through gauge steppers: Charge, Motor °C, Battery °C and the gear (P R N D);
- a speed pulse to a bought cable drive box, which turns the original speedometer head: its needle, and its odometer and trip meter, which the owner has repaired (FR-5);
- the BRIGHT LIGHTS lamp, which also flashes to warn the driver (FR-34).

The board also carries two turn-signal arrows in the cluster case and a relay that clicks with them, both run straight from the car's front turn-signal wires rather than by the processor (FR-37, FR-38).

From the driver's seat it should look and behave like an original dash.

## 2. Goals and non-goals

**Goals**
1. Every instrument on the faceplate shows live data from the EV system.
2. With the car off, the dash looks original. The needles rest and no modern parts are visible.
3. Needles move like mechanical gauges: smooth and damped, never jumpy.
4. Faults and stale data are visible to the driver and never shown as a valid reading.
5. Calibration (the speedometer head's turns per mile, gauge scales) can change without new firmware.

**Non-goals**
- Reusing the original small-gauge movements, the senders or the original speedometer cable. They are preserved, not used (decided). The speedometer head is the exception: it is reused for its needle only (decided, 2026-11-11; section 4.1).
- Our own speedometer drive motor. A bought box turns the head instead (decided, 2026-11-11).
- Screens, touch input or a range readout (decided).
- Choosing the EV system. The VCU is the Dynam Labs VCU+, running a Tesla Model 3 rear drive unit (owner, 2026-11-06). The BMS is the Dynam Labs DL-BMS-1, with the VCU+ as pack master (owner, 2026-11-12); Dynam's BMS is in beta. The dash listens only to the VCU+.
- A warning chime or buzzer. The original had none (decided). The turn-signal click (FR-38) is the dash's one sound, and it isn't a warning (owner, 2026-12-03).
- A message ring (removed by the owner, 2026-11-06). Warnings flash the BRIGHT LIGHTS lamp instead (FR-34).
- Faceplate artwork and printing, which are covered by the faceplate drafts.
- The gear selector's electronics. They stay off the dash board (owner, 2026-12-04); the dash only shows the gear the VCU confirms (FR-23). The selector's feel is a wish in [`Ideas.md`](Ideas.md).

## 3. System context

```
 EV system (Dynam Labs VCU+ with its GPS receiver, Model 3 rear drive unit, Dynam DL-BMS-1)
        │ CAN
        ▼
 ┌──────────────── dash board (behind faceplate) ────────────────┐
 │ RL78/D1A MCU + CAN transceiver                                │
 │  ├─ 4 small-gauge steppers: Charge, Motor °C, Battery °C      │
 │  │  and Gear (P R N D, in place of Regen kW)                  │
 │  ├─ BRIGHT LIGHTS lamp LED                                    │
 │  └─ speed pulse output                                        │
 │ 2 turn-arrow LEDs and a clicker relay, run straight from      │
 │ the turn wires, not by the MCU (FR-37, FR-38)                 │
 └────────┬──────────────────────────────────────────────────────┘
          │ speed pulse
          ▼
 cable drive box, bought: Dakota Digital ECD-200BT-1
 (in the car)
          │ new speedometer cable
          ▼
 original speedometer head: speed needle
 (and its odometer and trip meter, FR-5)
```

- **Sourcing:** every part is a Renesas part wherever Renesas makes one, bought from DigiKey (owner's rule, 2026-11-26). Where Renesas makes no such part, or only an obsolete one, it comes from another maker, still from DigiKey. The parts are listed by maker at the end of this section.
- **Qualification:** the processor must be AEC-Q100 qualified (owner's rule, 2026-11-18).
- **Processor:** the Renesas RL78/D1A in an 80-pin LFQFP, R5F10DMJCLFB#12, DigiKey 559-R5F10DMJCLFB#12-ND (decided by the owner, 2026-11-26), soldered straight onto the board. Renesas and DigiKey list it as AEC-Q100 qualified (Renesas automotive RL78 page). From its datasheet (R01DS0463EJ0120, Rev. 1.20, Table 1-1 and section 1.7): a 16-bit RL78 core with 256 KB of flash, 16 KB of RAM and 8 KB of data flash for the calibration values (NFR-7); one aFCAN controller for the VCU+'s classic CAN at 500 kbit/s; a four-channel stepper motor controller/driver with zero-point detection; 68 I/O, 24 timer outputs and a 10-bit ADC; a 2.7 to 5.5 V supply; a 12 × 12 mm package. Its "L" grade runs from −40 to 105 °C, with the CPU at up to 24 MHz across that range (datasheet page 1), which meets NFR-2 with no margin. Fallback: its 100-pin sibling, R5F10DPLLFB#H2G, with two CAN channels and 512 KB of flash (proposed).
  - **Gauge drive:** each X27.569 takes four of the chip's stepper outputs (sine + and −, cosine + and −), so the chip drives both coils itself, with no driver chip; Renesas makes no automotive stepper driver. Each output is 8-bit PWM, pseudo 9-bit with the chip's 1-bit addition feature, at up to 20 kHz, which is above hearing (FR-31). Zero-point detection can sense when a needle reaches its stop without extra pins (User's Manual: Hardware, Rev. 1.20, chapter 15). The motor outputs are powered from the SMVDD0 and SMVDD1 pins, which must sit at the processor's own supply (SMVDD0 = SMVDD1 = VDD, datasheet page 115), and the X27 coils are rated 5 to 9 V (Juken SP-X27-e-C, 7.1), so the processor runs from 5 V (decided, 2026-11-26). An X27.569 coil draws about 22 mA at 5 V across its 230 Ω minimum (calculated); the datasheet gives the stepper outputs at ±32 mA (page 115). The 12 V inputs in 7.2 are divided or clamped to 5 V.
  - **Pre-schematic checks:** all five are settled in the circuit design's section 2 (2026-12-02): the crystal clocks CAN; the 5 V rail stays, the motor outputs dropping about 0.5 V at most; each wake input has its own interrupt pin; the pins are assigned; and homing needs no extra hardware. The motor-output drop is still to confirm on the bench.
  - **Clock:** an 8 MHz crystal on the X1 pins, ECS Inc. ECS-80-12-30Q-DS-TR: AEC-Q200, 12 pF load, ±30 ppm at 25 °C, ±100 ppm from −40 to 125 °C, 5.0 × 3.2 mm (ECS ECX-53Q datasheet) (proposed). The L grade takes a 1.0 to 20.0 MHz crystal and lists 8 MHz into its PLL (datasheet pages 93 and 99). The crystal, not the internal oscillator, clocks CAN (proposed). Renesas publishes no load-capacitor values for its RL78 crystals, so the oscillator is matched on the real board (proposed). The program and the calibration values live in the chip, so there is no external flash.
  - **USB service port:** the chip has no USB, so the service port (7.2) goes through a USB-to-serial bridge on one of the chip's UARTs (accepted by the owner, 2026-11-18; kept 2026-11-26): Microchip MCP2200T-E/SS, 20-SSOP at 0.65 mm pitch (proposed). Renesas makes no bridge chip. The port's connector is USB-C, USB 2.0 only (decided by the owner, 2026-12-03; circuit design, 5.8). The bridge is powered from the USB cable, not from the board, so it draws nothing in the car and runs only with a laptop attached. Its 3.0 to 5.5 V supply sets its UART logic level (Microchip MCP2200 product page), so it runs straight from the cable's 5 V and talks to the processor's 5 V logic (proposed; the circuit design, 5.8, checks the levels with the cable's 5 V sagging to 4.4 V). It needs its own 12 MHz crystal (MCP2200 datasheet DS20002228E, page 1). The USB data lines get an automotive ESD diode, TI TPD2E2U06QDBZRQ1, AEC-Q101, SOT-23 (proposed). To check before ordering: DigiKey lists the -E/SS at −40 to 125 °C, but the datasheet's ordering information shows only −40 to 85 °C. No single-unit USB-to-serial bridge is sold AEC-Q100 qualified, so the bridge is the one chip on the board without it.
  - **CAN transceiver:** TI TCAN1042HGVDRQ1, AEC-Q100 Grade 1, with a standby mode (proposed). Renesas' only automotive CAN transceiver, the HA13721, is obsolete. Its VCC needs 4.5 to 5.5 V (TI TCAN1042-Q1 datasheet SLLSES9D), so VCC and VIO both come from the board's 5 V rail. The board wakes on its hard-wired lines (7.2), not on CAN, so the transceiver's remote wake isn't used (proposed). The bus termination is laid out as footprints only, left empty until the bus layout shows whether the dash sits at an end (decided by the owner, 2026-12-03; circuit design, 5.5). The VCU+ terminates each of its buses itself (Dynam VCU+ Quick Start Guide), so it is one end of the dash's bus. Between the transceiver and the harness connector sit a CAN ESD diode, a footprint for a common-mode choke with 0 Ω straps fitted in its place, and the termination footprints (proposed, circuit design 5.5).
  - **Programming and debugging:** through the chip's single-wire TOOL0 debug pin, with Renesas' E2 emulator Lite, RTE0T0002LKCE00000R (proposed). The board's header J3 is a 14-pin, 2.54 mm 3M N2514-6002-RB, wired as Renesas' notes on connecting RL78 parts show (R20UT1994; circuit design, 5.3) (proposed). The E2 Lite supplies only 3.3 V, so the board runs from its own 12 V while it's programmed. No RL78/D1A starter kit or target board was found at Renesas or DigiKey (2026-11-26).
- **Board power:** one 5 V rail from the 12 V permanent feed, made by a buck that runs all the time (decided by the owner, 2026-11-26). It feeds the processor, its four motor outputs and the CAN transceiver's VCC and VIO. Load: about 280 mA at worst, 175 mA of it the four X27s with every coil on (circuit design, section 9).
  - **Buck:** Renesas ISL78201AVEZ-T7A, DigiKey ISL78201AVEZ-T7ACT-ND, AEC-Q100: 3 to 40 V in (44 V absolute maximum), up to 2.5 A, adjustable output, a light-load PFM mode that draws about 300 µA with no load, −40 to 105 °C, 20-lead HTSSOP at 0.65 mm pitch (Renesas ISL78201 datasheet FN8615, Rev. 2.00) (proposed). It needs an external low-side MOSFET or a Schottky diode: the circuit design (5.2) proposes the Diodes DMTH6016LFDFWQ-7R MOSFET, with the Bourns SRP4020TA-100M as its 10 µH inductor. Its enable pin floats on, through an internal pull-up of about 1.2 µA, and takes no more than 5.5 V, so it must never be tied to 12 V. The circuit design (5.2) holds it on with 100 kΩ to the chip's own VCC, and lets the processor pick forced PWM while awake and PFM while asleep through the MODE pin (decided by the owner, 2026-12-03). Runner-up: the pin-compatible, buck-only ISL78206AVEZ-T7A. RECOM's all-in-one modules were checked in its place and left off for their current at rest (owner, 2026-12-04): the automotive RPX-0.5Q and RPX-1.5Q (AEC-Q100) never stop switching, and at 12 V in and 5 V out with no load the RPX-0.5Q draws about 12 mA, twelve times FR-29's whole 1 mA (RECOM datasheets, REV. 0/2022); the R-78HE5.0-0.3 draws 1.5 to 3 mA (RECOM datasheet, REV. 1/2023).
  - **Asleep:** the processor is never unpowered. It sleeps in a stop mode on the 5 V rail and wakes on the hard-wired inputs (FR-26). The sleep current, mostly the buck's no-load draw, adds up to about 0.23 mA typical and 0.47 mA worst against FR-29's 1 mA (circuit design, section 9), to measure on the bench at M3.
- **Board sensors:** the board measures its own conditions, so the temperature margin of NFR-2 is measured in the car rather than assumed (owner, 2026-12-04; circuit design, 5.9). A thermistor next to the processor reads the board's temperature: Vishay NTCS0603E3103FLT, 10 kΩ ±1 %, AEC-Q200, −55 to +150 °C (Vishay datasheet 29056) (proposed). A humidity sensor reads the air in the cluster, its humidity and temperature (owner, 2026-12-04): TI HDC3021QDEHRQ1, AEC-Q100 Grade 1, −40 to +125 °C, I2C, running straight from the 5 V rail (TI datasheet SNAS817E). Renesas' humidity sensors (HS300x, HS40xx, HS41xx) are all obsolete (Renesas end-of-life notice PLC250010, 2025-04-15), so under the sourcing rule it comes from TI (owner, 2026-12-04). Both are read awake and, every few minutes, while asleep, since a car parked in the sun is likely when the dash is hottest; together they add about 13 µA to the worst-case sleep current. The highest readings go in the diagnostics log (NFR-8).
- **12 V input protection:** a Renesas P-channel MOSFET in the 12 V feed blocks reverse polarity (NFR-1): NP36P04SDG-E1-AY, DigiKey 559-NP36P04SDG-E1-AYCT-ND: −40 V, −36 A, 17 mΩ at 10 V gate drive, gate rated ±20 V so it needs a Zener clamp, 175 °C junction, AEC-Q101, TO-252 (DPAK) (Renesas part page) (proposed). The circuit design (5.1) proposes a 600 W, 24 V bidirectional TVS at the input, the Bourns SMBJ24CA-Q (AEC-Q101, clamps at 38.9 V), and a 15 V Zener as the gate clamp, the TI BZX84C15VDBZRQ1 (AEC-Q101) (circuit design v0.9). Whether that covers the car's load dump depends on the DC-DC, not yet chosen.
- **Gauge steppers:** Juken X27.569 steppers (front contacts, internal stop) for the four small gauges. The internal end stop is used for homing (decided, 2026-11-12).
- **Speedometer drive:** the Dakota Digital ECD-200BT-1 cable drive box, bought outside DigiKey (decided, 2026-11-11). Parts and costs are in [`../Electrical/Speedometer-Drive-All-In-One-Parts-List.md`](../Electrical/Speedometer-Drive-All-In-One-Parts-List.md).
- **Harness:** one sealed connector on the back of the board (NFR-5); its wires are listed in 7.2. The harness leaves enough slack to pull the cluster out with the connector still plugged in, so the dash stays powered and on the bus while it's read over its USB port (proposed, 2026-12-04).
- **Diagnosing the rest of the car (suggestion kept by the owner, 2026-12-04; not decided):** the dash isn't the car's diagnostic tool. It hears only the one CAN bus it's wired to, and the VCU+ has two, CAN1 and CAN2 (Dynam VCU+ Quick Start Guide). The suggestion is a CAN diagnostic plug on a short branch of each bus under the dash, read with an off-the-shelf USB-to-CAN adapter and a laptop that decodes Dynam's DBC file; and the VCU+'s Ethernet calibration port, for Dynam's Bolt app, wired to a panel connector, as Dynam's guide recommends. Both are car-harness work, with no change to the dash board, and the dash's USB port stays for the dash's own settings (NFR-7) and log (NFR-8). Running the bus through the dash, with two more CAN pins, was considered (2026-12-04); this doesn't need it, so the 12-pin connector (NFR-5) stands.
- **Firmware:** C, written, built and debugged in VS Code with Renesas' VS Code extensions, which cover the RL78 family and the E2 Lite (owner, 2026-12-04). The compiler is CC-RL (optimization limited after a 60-day trial) or LLVM for RL78, to be chosen (OQ-22); there is no Zephyr or Arduino support. Renesas' RL78 Smart Configurator, which writes the start-up code for a chip's peripherals, doesn't list the D1A (release note V1.18.0), so that code comes from somewhere else (OQ-22). The bench firmware (Arduino-ESP32, about 1,500 lines) is rewritten rather than ported, and the needles move through the D1A's stepper controller. The needle, CAN-decoding and warning logic is written apart from the chip's own drivers, so it can be tested on its own (proposed).

**Parts by maker.** The board's active parts and where each comes from. Stock was read on 2026-11-26 unless another date is given; "Renesas table" means the DigiKey count on the part's Renesas page.

| Job | Part | Maker | DigiKey stock | Why not Renesas |
|---|---|---|---|---|
| Processor and gauge drive | R5F10DMJCLFB#12 (RL78/D1A) | Renesas | 952 | |
| 5 V buck | ISL78201AVEZ-T7A | Renesas | 250 | |
| Buck low-side MOSFET | DMTH6016LFDFWQ-7R | Diodes Inc. | on DigiKey, count not read (2026-12-04) | Renesas' logic-level 60 V automotive MOSFET, the NP16N06YLL, is obsolete |
| Buck inductor | SRP4020TA-100M | Bourns | on DigiKey, active, count not read (2026-12-04) | Renesas makes no inductors |
| Reverse-polarity MOSFET | NP36P04SDG-E1-AY | Renesas | 5,130 | |
| 12 V input TVS diode | SMBJ24CA-Q (proposed) | Bourns | about 9,500 (search snippets, 2026-12-04) | No Renesas TVS diode found (one search, 2026-12-04) |
| Reverse-polarity FET's gate clamp, 15 V Zener | BZX84C15VDBZRQ1 (proposed) | TI | unclear: 0 to about 2,990 by region (search snippets, 2026-12-04) | Renesas' HZ Zeners are supported only for customers who already use them (HZ2A1 product page), and no AEC-Q101 one was found |
| Debugger (tool, not on the board) | E2 emulator Lite, RTE0T0002LKCE00000R | Renesas | 638 (2026-11-18) | |
| Emulator header J3 | N2514-6002-RB (proposed) | 3M | about 11,600 (search snippet, 2026-12-05) | Renesas makes no connectors; its RL78 connection notes (R20UT1994) recommend 3M's 2514-6002 |
| Status LED, red | CSL0901VT1C (proposed) | Rohm | unclear (search snippets, 2026-12-05) | Renesas makes no indicator LEDs. AEC-Q102, rated to 110 °C |
| CAN transceiver | TCAN1042HGVDRQ1 | TI | about 4,570 to 5,790 (search snippets, 2026-12-05) | Renesas' only automotive one, the HA13721, is obsolete |
| CAN ESD diode | ESD2CAN24DBZRQ1 (proposed) | TI | about 59,000 to 132,000 (search snippets, 2026-12-05) | As for the USB ESD diode below: Renesas' ESD diodes are obsolete or Marketplace-only |
| CAN common-mode choke (footprint only, not fitted) | ACT45B-510-2P-TL003 (proposed) | TDK | about 60,000 to 82,000 (search snippets, 2026-12-05) | Renesas makes no inductors |
| USB-to-serial bridge | MCP2200T-E/SS | Microchip | 862 (2026-11-18) | Renesas makes no bridge chip |
| USB ESD diode | TPD2E2U06QDBZRQ1 | TI | not re-read | Renesas' ESD diodes are obsolete or Marketplace-only |
| Processor crystal, 8 MHz | ECS-80-12-30Q-DS-TR | ECS Inc. | about 4,674 (search snippet) | Renesas sells no crystals |
| Bridge crystal, 12 MHz | not chosen | | | Renesas sells no crystals |
| Speed-pulse MOSFET | 2N7002LT1G (speed-drive list, item B1) | onsemi | 728,698 (quote, 2026-11-11) | Renesas' small-signal MOSFETs are obsolete; its RJF0608JSP-00#J0 (AEC-Q101) has no single-unit DigiKey listing. onsemi's AEC-Q101 version of B1 is the 2V7002LT1G |
| Gauge steppers | X27.569 | Juken (DigiKey Marketplace) | | Renesas makes no motors |
| Harness connector | ATM15-12PA-BM01 | Amphenol | | Renesas makes no connectors |
| Board-temperature thermistor | NTCS0603E3103FLT | Vishay | about 89,800 (search snippet, 2026-12-04) | Renesas makes no thermistors |
| Humidity and air-temperature sensor | HDC3021QDEHRQ1 | TI | about 3,324 (search snippet, 2026-12-04) | Renesas' humidity sensors (HS300x, HS40xx, HS41xx) are obsolete (end-of-life notice PLC250010); TI's part accepted by the owner (2026-12-04) |

Not chosen yet: the other TVS diodes, and the passives of sheets 6 to 9. Those of sheets 1 to 3 and 5 are in circuit design 5.1 to 5.3 and 5.5. The other parts the circuit design adds are listed in its section 7.

## 4. Instruments: functional requirements

Requirement numbers stay fixed. FR-6 to FR-8 and FR-14 to FR-22 were retired with features the owner dropped.

### 4.1 Speedometer

| ID | Requirement |
|---|---|
| FR-1 | Shows road speed on the original AC speedometer head, on its own 0–120 MPH (0–193 km/h) dial (decided, 2026-11-11). A bought electronic cable drive box, the Dakota Digital ECD-200BT-1, turns the head through a new speedometer cable (decided, 2026-11-11). The board sends the box a speed pulse (FR-33). The legend stays MPH (decided). |
| FR-2 | Speed is the GPS ground speed from the VCU+'s own GPS receiver, sent on CAN in message 400 (7.1) (decided by the owner, 2026-12-03). It's true speed over the ground, so tyre size, wear and pressure, wheelspin and locked wheels don't affect it. While there is no GPS fix, the motor speed (message 200) is the backup, until the fix returns (decided by the owner, 2026-12-04; [feature idea 1](Feature-Ideas/01-GPS-Speed-Fallback.md)). Motor speed reads high with wheelspin and low with locked wheels, so it only covers the minutes without a fix. To turn motor rpm into road speed, the firmware learns the ratio from GPS: while the fix is good and the car runs steadily, it compares the two and keeps a running ratio in data flash, so there is still no tyre or ratio value to enter, and the ratio follows tyre wear (proposed). Until a ratio is learned, it starts from the drive unit's gear ratio and the tyre's rolling circumference, a calibration value (NFR-7; to set). Motor speed also tells the board whether the car is standing still (FR-36). No wheel-speed sensor is added (decided). |
| FR-3 | Never reads below true speed. Target accuracy is 0 to +2 MPH (0 to +3.2 km/h) from 0 to 120 MPH (0 to 193 km/h; proposed). The reading also depends on the original head's own movement, which hasn't been checked against a known input yet. The same cable turns the odometer and trip meter (FR-5), so the pulse rate can't correct the needle without moving the odometer by the same amount: the firmware sets the pulse rate from the head's measured turns per mile, and a needle error left over at that rate is OQ-25 (proposed). |
| FR-4 | Above 120 MPH (193 km/h) the needle holds at 120. It never wraps or hits the stop hard. Holding it means capping the pulse rate. |
| FR-33 | The board makes the speed pulse on one timer output of the processor, at a rate proportional to road speed (FR-2). The box stays on one fixed pulses-per-mile preset. The firmware scales the pulse rate by the head's turns per mile, a calibration value (NFR-7), so the head is trimmed in firmware rather than with the box's own adjustment (proposed). The output stage is in the circuit design (5.7). Its pull-up comes from the ignition feed, not the permanent 12 V, so the box, powered only at key-on, draws nothing through it with the key off (decided by the owner, 2026-12-03). The rates are in [`../Electrical/Speedometer-Drive-All-In-One-Parts-List.md`](../Electrical/Speedometer-Drive-All-In-One-Parts-List.md), section B. Both are inferred; the bench test at M3 proves them. |
| FR-36 | Handling the GPS speed (proposed). **Valid:** ground-speed values in message 400 keep arriving and the VCU+ has a fix. The speed counts as stale after 1 s, longer than FR-28's 500 ms, because message 400 takes turns between four values. Dynam doesn't document how message 400 takes turns, or what it sends without a fix: to check with Dynam or on a VCU+. If the message carries no sign of the fix, a VCU+ plugin can send one, from `GPSFixAcquired()` (Plugin Reference Manual, VCU+ firmware v1.1.7 or later). **No fix:** after key-on until the receiver finds satellites, and in garages and tunnels, the speed comes from motor speed (FR-2). When the fix returns, the needle eases from the motor-speed reading to the GPS reading rather than jumping (proposed). Only if motor speed is stale too does the speed pulse ease to zero (FR-28). **Standing still:** while the motor reads 0 rpm (message 200), the needle shows 0, so GPS drift doesn't move the needle of a parked car. **Reverse:** while the confirmed gear is R (message 102, already read for the gear gauge), the speed pulse stays at zero and the needle shows 0 (decided by the owner, 2026-12-03). GPS ground speed has no direction, and a cable turning backwards held the original needle against its zero stop (inferred). **Warning:** losing the GPS speed while the motor is turning flashes the lamp after 5 s (FR-35); losing it at a standstill doesn't. With the motor-speed backup in place, whether that warning stays is OQ-26. **Known limits:** without a fix, the reading is only as good as the learned ratio, and wheelspin shows as speed (FR-2). With a fix, it lags the car: the receiver's update rate and time to first fix aren't documented, and message 400 may carry ground speed only every 400 ms (inferred). Both are measured at M5. |

### 4.2 Odometer and trip

| ID | Requirement |
|---|---|
| FR-5 | The original head's odometer (5 drums) and trip meter (4 drums, the last one tenths) work: both were broken when the car came in, and the owner repaired them (2026-12-04; [`Original-Gauges.md`](Original-Gauges.md)). The cable from the drive box turns them with the needle, so they count whatever the box turns, as on the original; the dash board doesn't count, show or store distance (owner, 2026-12-04). The odometer reads right only if the pulse rate matches the head's turns per mile (FR-33), now measurable on the bench with the trip meter. |

### 4.3 Charge (was Gas)

| ID | Requirement |
|---|---|
| FR-9 | Shows battery state of charge on the E / ½ / F scale, using the BMS's usable SOC: E is 0 % usable and F is 100 % usable (decided). As with a fuel gauge, E means stop soon; the pack still holds its bottom buffer. |

### 4.4 Motor °C (was Water)

| ID | Requirement |
|---|---|
| FR-10 | Shows motor temperature on the 0 / 60 / 120 °C scale (decided). The 0–60 and 60–120 halves of the original dial are unequal in length, so each half is mapped on its own. |
| FR-11 | The source is the stator temperature the inverter reports (decided). Check the 120 °C top end against the drive unit's derate threshold. |

### 4.5 Battery °C (was Oil)

| ID | Requirement |
|---|---|
| FR-12 | Shows battery temperature on the −20 / 20 / 60 °C scale (decided). The car will be driven and parked outdoors in freezing weather, so the full cold range stays on the dial. Readings beyond the scale hold at the end of the scale. |
| FR-13 | The source is the hottest cell temperature from the BMS (decided). |

### 4.6 Gear (replaces Regen kW, was Battery ammeter)

| ID | Requirement |
|---|---|
| FR-23 | Shows the gear the VCU confirms with a needle on a small gauge, pointing at P, R, N or D on that gauge's scale (decided by the customer, 2026-11-11: option 1 on the gear-indicator options sheet). The gear gauge takes Regen kW's place, bottom right, and looks as drawn on that sheet, [`gear-indicator-options.svg`](gear-indicator-options.svg), option 1 and detail A, with the legend "Gear". P is at the top of the scale, where the needle rests against the motor's stop (FR-24), and D at the bottom (decided by the owner, 2026-12-04). That turns over the order decided on 2026-11-26, which had P at the bottom and D at the top. From the top, the scale reads P, R, N, D, as a car's shift lever does (decided by the owner, 2026-12-04). Faceplate v10 and drawing `AZR-BUICK-TS-003` rev B draw this order, and the bench firmware (Dash Brain) runs it (2026-12-04). |
| FR-24 | The gear needle rests on P whenever it isn't showing a live gear: with the key off, including while charging, and when the gear is unknown or stale (decided by the owner, 2026-11-11). With the key off the car is parked or charging: the VCU+ sleeps when ignition is removed and wakes only on ignition or a charging plug (Quick Start Guide, "Sleep Mode"), and it blocks gear engagement while a charging plug is detected (Quick Start Guide, "EVSE"). The board knows the key is off from its own ignition input (7.2), or from the VCU's going-to-sleep message (7.1) (proposed). P sits at the motor's stop end, so homing at power-up (FR-27) leaves the needle on P (proposed). With P at the top (FR-23), the gear motor is fitted with its stop at the top end of the scale; which way the X27 turns off its stop on this gauge is checked on the bench (to check). With the key on, a gear the VCU reports as unknown, or no gear message at all, is a fault: the needle shows P (decided) and the BRIGHT LIGHTS lamp flashes (FR-34, FR-35), so the driver can tell a fault from a real P (goal 4). |

### 4.7 BRIGHT LIGHTS lamp

| ID | Requirement |
|---|---|
| FR-25 | Lights steady when high beam is on, from a hard-wired 12 V high-beam input, as on the original. That includes with the key off: the high-beam input wakes the board (FR-26), which lights the lamp and goes back to sleep when the high beam goes off (decided by the owner, 2026-12-03). Woken this way, the board only lights the lamp: the needles stay at rest, the speed pulse stays off, and the lamp doesn't flash, because warnings apply only with the key on (FR-34) (proposed). |
| FR-34 | The same lamp warns the driver: with the key on, it flashes while any warning in FR-35 is active (decided by the owner, 2026-11-17). Flashing takes priority over high beam, and the lamp goes back to steady or off when the warning clears (decided). The flash pattern tells the driver what kind of warning it is (decided by the owner, 2026-12-04; [feature idea 3](Feature-Ideas/03-Warning-Flash-Patterns.md)): a fast flash, about twice a second, equal on and off, for a fault that means stop soon, which is every warning in FR-35 today; and a slow pulse, about once every two seconds, for take care (rates proposed). When two are active, the more urgent pattern wins (proposed). The patterns are tried on the bench lamp behind the real lens, because a fault has to read as a fault at a glance (proposed). Which warnings take the slow pulse is OQ-26 and OQ-27. The exact warning goes in the diagnostics log (NFR-8), read over the board's USB port (7.2). There is no other warning light, and READY, CHARGING and POWER LIMITED have no lights of their own (owner, 2026-11-17). |
| FR-35 | The warnings that flash the lamp (decided by the owner, 2026-11-17): **(1) VCU fault:** the latest Dynam message 500 `VCU_errorMatrix` has any bit set (7.1). Dynam's DBC gives no send rate for message 500, so the lamp follows the latest one received. **(2) Lost data:** any CAN message the dash uses is stale (FR-28), except in the first 2 s after key-on, while the VCU starts (FR-27) (proposed). Message 400 (GPS) counts only while the motor is turning, and only after 5 s: no fix at a standstill, in a garage or just after key-on, doesn't flash the lamp (FR-36) (proposed). Whether a GPS loss still flashes the lamp, now that motor speed is the backup (FR-2), is OQ-26. **(3) Gear fault:** the VCU reports the gear as invalid (FR-24). **(4) 12 V not charging:** while message 300 reports pre-charge done (`BMS_precharge` = 2), so the traction pack is switched in, the board's own reading of its 12 V supply stays below 13.0 V for more than 30 s (threshold and time proposed, calibration values, NFR-7). That means the DC-DC isn't charging the 12 V battery (NFR-1). Set the threshold once the 12 V battery and the DC-DC are chosen. |

### 4.8 Night lighting

| ID | Requirement |
|---|---|
| FR-32 | Panel lighting comes on with the parking/headlamp switch, as on the original (decided). There are three panel lamps (owner, 2026-12-04). They use warm-white LEDs, chosen to look like incandescent bulbs (proposed). The panel LEDs run straight from the panel-lighting feed, not through the processor, so they light even while the board sleeps (proposed). There is one night level and no dimmer knob (decided). |

### 4.9 Turn signals

| ID | Requirement |
|---|---|
| FR-37 | Two arrows, left and right, light while the car's matching front turn signal is on, and both flash with the hazards (owner, 2026-12-03). The 1937 car had no turn signals. The owner plans them as arrows cut through the cluster case, each backlit through a diffuser insert from its own sealed light cell, so the light stays on the arrow (2026-12-03). They sit in the upper corners of the face, beside Charge and Battery °C, as option A of the arrow mock-up (owner, 2026-12-03), and are drawn there on `AZR-BUICK-TS-003`. That spot is inside the faceplate's outline, so whether each arrow is cut through the plate or the case there is still open, as are the case material and the mounting. Each arrow's LED is wired straight from its front turn-signal wire, through the harness connector (7.2), not through the processor: the arrows follow the car's flasher, work with the key off and while the board sleeps, and don't depend on the firmware (proposed). They take the front turn wires, not the rear lamps, which may share the brake light, and not the parking-lamp filament. They draw nothing while off, so they add nothing to the sleep current (FR-29). The arrows light green (decided by the owner, 2026-12-03). Brightness, including whether they dim at night, is set on a lighting mock-up (proposed). The circuit is in [`../Electrical/Dash-Board-Circuit-Design.md`](../Electrical/Dash-Board-Circuit-Design.md), 5.7. The hazard switch is in the car, not on the dash board: a separate push button, push on and push off, that looks like it belongs in the original car (owner, 2026-12-04; OQ-24). |
| FR-38 | While either front turn signal is on, a relay on the board clicks with each flash, the sound a flasher relay makes, so the driver hears that a signal is on (owner, 2026-12-03). In a quiet EV, and with a turn-signal switch that may not cancel itself, the click is the reminder. Like the arrows, it runs from the two turn-signal inputs, each through its own diode, not through the processor: it clicks for the hazards with the key off, and with any flasher, including a silent LED one (decided by the owner, 2026-12-03). Its contacts aren't used. Near the 9 V supply minimum it may not pull in; the arrows still light (proposed). The relay is chosen on the bench for its volume inside the closed case, its pull-in voltage when hot, its mechanical life and the 105 °C rating (NFR-2). Circuit: circuit design, 5.7. |

## 5. Power, start-up and shut-down

| ID | Requirement |
|---|---|
| FR-26 | The board is fed from permanent 12 V. It wakes on ignition/run, or on a hard-wired charge-wake signal (decided). It also wakes on the high-beam input, only to light the BRIGHT LIGHTS lamp (FR-25; owner, 2026-12-03). The charge wake is one spare VCU+ high-side output (HS1–HS8, 1.5 A each, Quick Start Guide, J3), which a VCU+ plugin holds on whenever the VCU+ is awake: at key-on and while charging. The plugin sets it with `setOut` in `onTick()` and clears it with `clearOut` in `onSleep()` (Plugin Reference Manual) (decided by the owner, 2026-11-18). The VCU+'s high-side supply pins, J3-6 and J3-7, must be fed from permanent 12 V, or the output is dead while charging. Dynam doesn't state whether plugins run while charging; confirm that with Dynam or on a VCU+ before the harness is built. When both are off, the board parks every small-gauge needle at rest, stops the speed pulse, turns off the BRIGHT LIGHTS lamp once the high beam is off too, and then sleeps. The panel LEDs, the turn arrows and the clicker don't depend on it (FR-32, FR-37, FR-38). Rest is the bottom of each scale (decided by the owner, 2026-11-06), except the gear gauge, which rests on P (FR-24). |
| FR-27 | At power-up it homes every small-gauge stepper against its stop. There is no needle sweep (decided): after homing, the needles rise to their readings as on an original dash. Live readings show within 2 s of ignition on (proposed). |
| FR-28 | If a signal is stale for more than 500 ms (proposed), its needle eases back to rest. A needle never freezes on its last value. For the speedometer, a lost GPS speed falls back to motor speed (FR-2, FR-36), and the speed pulse ramps down to zero only when neither is valid. With the key on, stale data also flashes the BRIGHT LIGHTS lamp (FR-35). |
| FR-29 | Sleep current is low enough not to drain the 12 V battery over weeks parked. The target is ≤ 1 mA (proposed). |

## 6. Needle behaviour

| ID | Requirement |
|---|---|
| FR-30 | Each small-gauge needle is updated at least 50 times a second, with damping set per gauge (proposed). The gear needle responds quickly (proposed); the temperature needles move slowly, like the originals. The speed needle moves with the head's own damping. |
| FR-31 | No audible stepper noise or visible stepping at normal speeds (proposed: microstepping). |

## 7. Interfaces

### 7.1 CAN signals needed

The source is the Dynam Labs VCU+; its manuals and its DBC file, [`dynam-VCU+.dbc`](Vendor-Docs/dynam-VCU+.dbc), are in [`Vendor-Docs/`](Vendor-Docs/). Message IDs below are decimal, as in the DBC. The DBC gives no bit rate; Dynam says it "is usually 500 kbps" (Dynam Pulse getting-started page). For any signal the VCU+'s standard messages lack, a VCU+ plugin can send a custom CAN message on CAN2 or CAN3 (Plugin Reference Manual, `sendCAN`).

| Signal | Unit | Used by | Notes |
|---|---|---|---|
| GPS ground speed | km/h | Speed pulse (speed needle) | FR-2, FR-36. Dynam message 400 `VCU_gps`, which is multiplexed: when byte 0 (`VCU_gpsIndex`) is 2, "GroundSpeed", bytes 1–2 are `VCU_gpsVelocity`, unsigned, 0.01 km/h per bit, Intel byte order (DBC). The DBC gives the message a 100 ms cycle but doesn't say how its four values (latitude, longitude, ground speed, heading) take turns, so ground speed may come only every 400 ms (inferred). Needs the GPS antenna on the VCU+'s J4, an RP-SMA connector (Quick Start Guide). The antenna came with the VCU+ (owner, 2026-12-03): a flat patch that sticks on with 3M tape. Not fitted yet. It needs a view of the sky, through glass or plastic rather than metal |
| Motor speed | rpm | The speed while there is no GPS fix, the standing-still check and the lost-GPS warning | FR-2 (decided by the owner, 2026-12-04), FR-36, FR-35. Dynam message 200 `DI_state`, signal `DI_rpm`: signed, 1 rpm per bit, every 100 ms (DBC) |
| State of charge, usable | % | Charge | FR-9. Our message 310, byte 0 (below). The DBC has no SOC |
| Stator temperature | °C | Motor °C | FR-11. Dynam message 202 `DI_temperature`, signal `DI_statorTemp` (DBC) |
| Hottest cell temperature | °C | Battery °C | FR-13. Our message 310, byte 1 (below). The DBC has no cell temperature |
| Confirmed gear | P/R/N/D, or invalid | Gear gauge | FR-23, FR-24. Dynam message 102 `VCU_state`, signal `VCU_gearActual`: 1 P, 2 R, 3 N, 4 D, 0 invalid (DBC). No plugin needed |
| VCU going to sleep | flag | Gear gauge | FR-24. Sent once from the plugin's `onSleep()` callback, which the VCU+ runs, and waits for, just before it sleeps (Plugin Reference Manual) (proposed) |
| VCU fault bits | 32-bit field | BRIGHT LIGHTS lamp (flashing) | FR-35 (1). Dynam message 500 `VCU_errorMatrix`. The DBC names bits 0 to 19 (for example `bmsCommError`, `bmsCellOverVoltageError`) and gives no send rate. Reading its value table as bit numbers is our inference from the "ErrorBits" unit |
| Pre-charge state | status | 12 V check | FR-35 (4). Dynam message 300 `BMS_precharge`: 0 unknown, 1 waiting, 2 done, 3 fail (DBC) |

**Our message 310 `Buick_battery`** (layout decided by the owner, 2026-11-12): 2 bytes, every 100 ms, Intel byte order. A VCU+ plugin reads the battery signals with `getSignal` and sends them with `sendCAN`. The bench Fake VCU sends the same layout ([`../Firmware/Fake-VCU/`](../Firmware/Fake-VCU/)).
- Byte 0: usable charge, 0.5 % per bit (raw 0–200 = 0–100 %).
- Byte 1: hottest cell temperature, 1 °C per bit, offset −40 °C.

### 7.2 Discrete I/O

Every input below, and CAN, comes in through the one harness connector (NFR-5): 12 wires, the speed pulse and its return included, which fill it. The outputs stay inside the cluster, except the speed pulse, which goes out through the same connector to the box in the car. The USB service port is on the board, not on the harness connector.

| Signal | Direction | Notes |
|---|---|---|
| 12 V permanent | in | Supply. The board also measures it, through a resistor divider into an analog input of the processor, for the 12 V check (FR-35) |
| Ground | in | Supply return |
| Ignition / run | in | Wake |
| Charge wake | in | Wake while charging. From a VCU+ high-side output that a plugin holds on while the VCU+ is awake, at key-on and while charging (FR-26) |
| High beam | in | BRIGHT LIGHTS. Also wakes the board, so the lamp lights with the key off (FR-25, FR-26) |
| Panel lighting | in | From the parking/headlamp switch; feeds the panel LEDs (FR-32). The processor also reads it, to know it's night, for example to dim the BRIGHT LIGHTS LED (decided by the owner, 2026-12-03; circuit design, 5.6) |
| Left front turn signal | in | Lights the left arrow and clicks the relay directly (FR-37, FR-38); the processor doesn't read it |
| Right front turn signal | in | Lights the right arrow and clicks the relay directly (FR-37, FR-38); the processor doesn't read it |
| Speed pulse | out | To the cable drive box in the car (FR-33), through the harness connector |
| Speed-pulse return | ground | A ground wire twisted with the speed pulse to the box, as Dakota advises (decided by the owner, 2026-12-03) |
| 4 small-gauge steppers, lamp LED, 2 turn-arrow LEDs, clicker relay | out | Inside the cluster; not on the harness connector |
| USB service port | both | On the board, reached only with the cluster out. Carries configuration (NFR-7), diagnostics (NFR-8) and which warning the lamp is flashing for (FR-34). No Bluetooth, Wi-Fi or CAN service path (decided by the owner, 2026-11-17) |

The wake wires stay hard-wired (decided by the owner, 2026-11-18). With its own ignition wire, the board wakes at key-on even when the VCU+ is dead or the bus is broken, so the lost-data warning can flash (FR-35, goal 4), and no other node on the bus can wake it and drain the 12 V battery. High beam and panel lighting stay hard-wired too, because nothing on the bus reads the light switch. The turn signals are hard-wired for the same reason, and so that the arrows don't depend on the board (FR-37).

## 8. Non-functional requirements

| ID | Requirement |
|---|---|
| NFR-1 | **Supply:** 12 V nominal, working from 9 to 16 V, with reverse-polarity protection and automotive transient protection (proposed). The 12 V comes from a DC-DC on the traction pack that charges a small 12 V battery (decided). The battery keeps the permanent feed alive while the pack contactors are open. |
| NFR-2 | **Temperature:** works from −40 to +105 °C ambient behind the dash (proposed). Sun-soaked dashboards in Arizona measured about 70 °C (ASU News, news.asu.edu/node/78070), the closed cluster housing adds heat on top, and every automotive temperature grade starts at −40 °C. Every part behind the dash is rated to at least 105 °C (proposed). The board measures its own temperature beside the processor, and the air temperature and humidity in the cluster, awake and asleep, and keeps the highest readings, so the margin is measured in the car (owner, 2026-12-04; section 3, Board sensors). |
| NFR-3 | **Look:** nothing modern is visible from the driver's seat. Everything sits behind the faceplate and inside the cluster housing. The turn arrows cut into the case (FR-37) are the one addition the owner chose to show. |
| NFR-4 | **Fit:** the board and mechanisms fit the cluster housing depth (to be measured). The cable drive box sits in the car, so it doesn't have to fit. |
| NFR-5 | **Connector:** the cluster has exactly one cable to the car. Its single harness connector is mounted on the back of the PCB, so the cluster unplugs in one step (decided). CAN, power, ground, every discrete input in 7.2 and the speed pulse go through it, and nothing else is wired between the cluster and the car. It is a sealed automotive connector (proposed): a vertical 12-pin pair in the Deutsch DTM size from Amphenol's ATM series, so the plug goes straight in from behind the cluster (decided by the owner, 2026-11-18). Header on the board: Amphenol ATM15-12PA-BM01 (DigiKey 889-3336-ND), gold contacts, 30.20 mm tall above the board. Plug on the harness: Amphenol ATM06-12SA (DigiKey 889-1482-ND) or TE Deutsch DTM06-12SA, keyed A like the header. The plug's wedge lock, sockets and crimp tool are still to pick, once the wire sizes are known. The 12 wires in 7.2, the speed-pulse return included (owner, 2026-12-03), take all 12 pins. The ATM range stops at 12 pins, so any further wire needs a second connector, against this requirement. The harness is clamped to the car near the cluster, so the board doesn't carry the harness's weight (proposed). **Exception:** the cable drive box sits in the car, so its cable to the head is a second link between the car and the cluster. The cable unscrews from the head's input, so the cluster still comes out (proposed). |
| NFR-6 | **Units:** SI inside firmware and documentation. Converted for display only where the faceplate legend requires it (MPH). |
| NFR-7 | **Configuration:** calibration values (the head's turns per mile, the starting motor-to-road-speed ratio (FR-2), gauge maps, CAN IDs and scaling) live in non-volatile memory and can be changed without reflashing (proposed), over the board's USB port, with the cluster out (decided, 2026-11-17). |
| NFR-8 | **Diagnostics:** a log of received signals, states and faults (proposed), read over the board's USB port, with the cluster out (decided, 2026-11-17). It keeps the highest board temperature, air temperature and humidity ever read, each with whether the key was on and the key-on count at the time, and how many times the air has reached 90 %RH (proposed; circuit design, 5.9). |
| NFR-9 | **Build class:** IPC Class 3, high-reliability (decided by the owner, 2026-11-24: "we will be creating a Class 3 product"). The bare board is made to IPC-6012 Class 3, the assembly is built and inspected to IPC-A-610 and J-STD-001 Class 3, and the harness side of the connector (NFR-5) is crimped to IPC/WHMA-A-620 Class 3 (proposed). The board house and the assembler are told the class when the board is ordered, and the Altium design rules, such as the annular ring with no via breakout, are set to match (proposed). Parts whose solder joints can be inspected after soldering are preferred, such as the leaded LFQFP and HTSSOP packages in section 3 over leadless QFN packages (proposed). Class 3 covers how the board is made; part qualification is separate, AEC-Q100 for the processor (section 3). |

## 9. Open questions

| # | Question | Options | Where |
|---|---|---|---|
| OQ-22 | Compiler for the RL78/D1A, and checks on the VS Code setup | The editor is VS Code with Renesas' extensions (owner, 2026-12-04). Compiler: Renesas' CC-RL (optimization limited after a 60-day trial) or LLVM for RL78; the extensions build with either. To check: that the extensions' RL78 device support and debugger include the D1A, since Renesas' guide names the RL78 family and not each group; where the peripheral start-up code comes from, since the RL78 Smart Configurator doesn't list the D1A (written from the D1A's hardware manual, or another Renesas code generator if one covers it); and, if the owner's ARM64 Surface is used, that the E2 Lite's USB driver runs on it, or use another PC. | Section 3 (Firmware), M2 |
| OQ-24 | Where the hazard button goes, and the switch behind it | Decided (owner, 2026-12-04): the hazards get a separate button, not one built into the turn-signal switch, and it should look like the car's other original controls if it can. In the photos ([`../Media/original-dash-in-car.jpg`](../Media/original-dash-in-car.jpg), [`../Media/reference-restored-dash-angled.png`](../Media/reference-restored-dash-angled.png)) those are round cream knobs on chrome shafts: two left of the cluster and one right of it, which look like pull knobs. The button isn't part of the dash board: through a hazard flasher it only has to feed both front turn-signal wires, so both arrows flash (FR-37). **Where and what (owner, 2026-12-04):** a push button that looks like it belongs in the original car. Earlier the same day the owner chose a chrome toggle under the dash lip, then a plain chrome push button, and turned down a stainless push button (Carling AV1-1B211N-N00) because it doesn't look original. A 1937 car had no hazard lights, so there is no original hazard button to copy. The car's original knobs and controls all stay in use, so none is free for the hazards (owner, 2026-12-04). Proposed: a reproduction of the car's 1937 knob becomes the button, such as Bob's Automobilia DK-37 (headlight or throttle knob, all 1937 models; its colour isn't stated, so it is checked against the car's cream knobs before buying). It sits on a small bracket under the dash lip, so the dash face gets no new hole. Behind it, its shaft presses a momentary switch, and a step relay turns the hazards on with one push and off with the next, so they stay on by themselves, as hazards must (proposed). The relay's contact carries the lamp current, so the switch behind the knob only carries the relay coil's current, and bulbs or LEDs both work. Relay (proposed): Finder 20.21.9.012.0000, a step relay with a 12 V DC coil and a 16 A contact (DigiKey 2066-20.21.9.012.0000-ND, from a search snippet); it is a DIN-rail part, not an automotive one, so its mounting and vibration are still to check. It needs no light of its own: both arrows flash and the clicker clicks (FR-37, FR-38). The other options considered were a period under-dash hazard switch with a red warning-triangle button (Hella 001579011) and a spare original knob, such as the choke, which the owner ruled out. Wiring (proposed): always-on 12 V, a fuse, the relay's contact, an LED-compatible electronic hazard flasher, then one diode to each side's turn lamps, so the hazards work with the key off and the left and right sides are never joined while the switch is off. Still open: the knob and its colour match, the switch and bracket behind it, the relay, and which turn-signal switch and flasher the car gets. | FR-37 |
| OQ-25 | If the needle still reads off once the pulse rate matches the head's turns per mile | Correct the needle in the pulse rate, so the odometer reads off by the same percentage; or keep the odometer right and accept the needle's error; or repair the head's movement. Known once the turns per mile is measured on the bench and the needle checked against a known input rpm ([`Original-Gauges.md`](Original-Gauges.md), open items). | FR-3, FR-5 |
| OQ-26 | Does losing GPS still flash the lamp, now that motor speed is the backup? | Keep it as a fault, the fast flash after 5 s with the motor turning (FR-35 (2) today); move it to the slow pulse, since the needle still reads; flash only after a long loss, which points at the antenna or the receiver; or drop it. Proposed: the slow pulse, after a long loss. | FR-2, FR-34, FR-35, FR-36 |
| OQ-27 | Which new warnings join the lamp, from [feature idea 3](Feature-Ideas/03-Warning-Flash-Patterns.md) | **Low charge:** usable charge below a threshold, such as 10 % (NFR-7), as a slow pulse. **Power limited:** the drive unit cutting power, as a slow pulse; Dynam's DBC has no derate signal, so a VCU+ plugin would have to send one. **Lights left on:** a short double blink every few seconds while the panel lighting is on with the key off; against FR-34's key-on-only rule, and the board would have to wake on the panel-lighting feed. Any, all or none. | FR-34, FR-35 |
## 10. Milestones (proposed)

| # | Milestone | Done when |
|---|---|---|
| M0 | PRD agreed | Open questions answered or deferred with an owner |
| M1 | Bench needle | A microcontroller + CAN transceiver + one X27.569 follows a simulated CAN signal smoothly. Done on the bench with a classic-ESP32 dev board (Dash Brain step 2, 2026-11-17) |
| M2 | Bench dash | All four small-gauge needles (the gear gauge included), the lamp and the speed pulse run from replayed CAN data, on the RL78/D1A with the rewritten firmware (proposed) |
| M3 | Speedometer and power | The board's speed pulse turns the original head through the cable drive box, and the needle follows the simulated speed. Key-off parking and sleep work, and the high beam wakes the board to light the lamp with the key off (FR-25, FR-26, FR-29) |
| M4 | PCB rev A | A board that fits the cluster housing passes the M2–M3 tests. The turn arrows and the clicker work from a 12 V flasher, the hazards included (FR-37, FR-38) |
| M5 | In car | Works against the real VCU. The speed is checked on the road against a separate GPS, such as a phone app, and the lag, the time to first fix after key-on and the dropouts are measured (FR-36). The motor-speed backup is checked against GPS, and the hand-over between them watched on the needle (FR-2) |

## Revision history

Each revision's full text is in the git history of this file.

| Rev | Date | Change |
|---|---|---|
| 0.1 | 2026-10-29 | First draft from the faceplate decisions (drafts v1–v8) |
| 0.2 | 2026-10-29 | Owner review: most open questions answered. Charge wake, night lighting and the single harness connector added |
| 0.3 | 2026-11-06 | Message ring removed by the owner |
| 0.4 | 2026-11-11 | Hybrid speedometer: the Dakota box turns the original head. The customer's gear gauge (option 1) replaces Regen kW |
| 0.5 | 2026-11-17 | The BRIGHT LIGHTS lamp flashes for warnings (FR-34, FR-35) |
| 0.6 | 2026-11-17 | Dynam BMS, USB service port, cable drive box in the car, head's odometer and trip meter not used |
| 0.7 | 2026-11-18 | Wake wires stay hard-wired; the charge wake is a VCU+ high-side output |
| 0.8 | 2026-11-18 | Harness connector: vertical 12-pin Amphenol ATM pair (NFR-5) |
| 0.9 | 2026-11-18 | Processor: ESP32-WROOM-32E-H4 module |
| 0.10 | 2026-11-18 | Processor: bare ESP32-S3 chip |
| 0.11 | 2026-11-18 | AEC-Q100 rule for the processor; TI MSPM0G3519-Q1; USB-to-serial bridge and CAN transceiver named; NFR-2 widened to −40 to +105 °C |
| 0.12 | 2026-11-23 | Two processor candidates: Renesas RL78/F24 and TI MSPM0G3519-Q1 |
| 0.13 | 2026-11-24 | NFR-9: IPC Class 3 build class |
| 0.14 | 2026-11-24 | TI MSPM0G3519-Q1 chosen, with two TI DRV8908-Q1 gauge drivers and 3.3 V and 5 V rails |
| 0.15 | 2026-11-26 | Processor: Renesas RL78/F15 |
| 0.16 | 2026-11-26 | Renesas-first sourcing rule. Processor: Renesas RL78/D1A, which drives the four X27s itself; one 5 V rail |
| 0.17 | 2026-11-26 | The buck runs all the time; the LDO is set aside |
| 0.18 | 2026-11-26 | Rewritten to the current design. Set-aside processors and parts, superseded options, answered open questions and per-revision notes are removed; the MCU review and its research notes are removed from the repository. FR-23: the gear scale reads P, N, R, D from the rest end, D at the top (owner, 2026-11-26). Other requirements unchanged, except: M3 drops "hold-up power" (the buck now runs all the time), FR-11 no longer waits for a controller choice, and the R5F10DPLLFB#H2G fallback moves into the processor line |
| 0.19 | 2026-12-03 | Speed source: GPS ground speed from the VCU+ (message 400), decided by the owner over motor speed (message 200). FR-2 rewritten; FR-36 added for no fix, standing still and the lost-GPS warning; FR-28, FR-35, 7.1, goal 5, NFR-7 and M5 updated; OQ-23 (speed in reverse) added |
| 0.20 | 2026-12-03 | OQ-23 answered by the owner: the speed needle shows 0 while the gear is R (FR-36), and the question is removed. 7.1: the GPS antenna came with the VCU+, a patch that mounts with 3M tape, not yet fitted. FR-33: Dakota emailed, no reply yet |
| 0.21 | 2026-12-03 | Turn-signal arrows in the cluster case (owner): FR-37 and section 4.9 added, lit straight from the front turn-signal wires, not by the processor. 7.2: two turn-signal inputs; NFR-5: 11 wires, 1 pin spare. Summary, system context, harness line and NFR-3 updated. OQ-24 added: where the hazard switch goes |
| 0.22 | 2026-12-03 | Turn-signal click (owner): FR-38, a relay on the board run from the turn-signal inputs; the no-chime non-goal, 7.2, FR-26 and M4 updated. Clean-up: notes the circuit design draft (v0.3) has settled now say so: the pre-schematic checks, buck enable and mode, load and sleep current, USB levels, input protection, the speed-pulse stage. The rejected bench regulator, the duplicate harness wire list and the duplicate gear-order note are removed |
| 0.23 | 2026-12-03 | Owner's review of the circuit design draft (section 8): the speed-pulse return wire is kept, so the harness has 12 wires and no spare pin (7.2, NFR-5). The high-beam input wakes the board, so the BRIGHT LIGHTS lamp lights with the key off (FR-25, FR-26, M3). Also decided: the speed-pulse pull-up from the ignition feed (FR-33), the processor reading the panel-lighting feed (7.2), the processor setting the buck's mode, a USB-C service port, and CAN termination as empty footprints (section 3) |
| 0.24 | 2026-12-03 | Turn arrows light green and sit in the upper corners, beside Charge and Battery °C (owner; FR-37). Faceplate row points at faceplate v9 and drawing `AZR-BUICK-TS-003`, the dash face as chosen; FR-23 notes that v9 draws the current gear order |
| 0.25 | 2026-12-04 | The owner repaired the head's odometer and trip meter, and both work; the drive box's cable turns them with the needle (FR-5, summary, system context). FR-3: the pulse rate no longer corrects the needle freely, since it moves the odometer too. OQ-25 added |
| 0.26 | 2026-12-04 | OQ-24 narrowed (owner): the hazards get a separate button, made to match the car's original cream knobs. Where it goes and the switch behind it stay open (FR-37, OQ-24) |
| 0.27 | 2026-12-04 | Owner's decisions on feature ideas 1 and 3. FR-2: motor speed is the backup while there is no GPS fix, with the ratio learned from GPS; FR-36, FR-28, 7.1, NFR-7 and M5 follow. FR-34: the lamp's flash pattern tells the kind of warning, a fast flash for a fault and a slow pulse for take care. OQ-26 (does losing GPS still flash the lamp) and OQ-27 (which new warnings join the lamp) added |
| 0.28 | 2026-12-04 | Gear scale turned over (owner): P at the top, where the needle rests, and D at the bottom (FR-23, FR-24). OQ-28 added: the order of N and R. Faceplate v9, `AZR-BUICK-TS-003` and the bench firmware still draw P at the bottom |
| 0.29 | 2026-12-04 | OQ-28 answered by the owner: the gear scale reads P, R, N, D from the top, as a shift lever does (FR-23), and the question is removed |
| 0.30 | 2026-12-04 | Faceplate row points at faceplate v10 and `AZR-BUICK-TS-003` rev B, which draw the gear scale P R N D from the top; FR-23 notes that they and the bench firmware now follow it |
| 0.31 | 2026-12-04 | Owner's answers before the schematic: three panel lamps (FR-32); the gear selector's electronics stay off the dash board (non-goals). FR-33: the box's speed input is proved on the bench at M3 |
| 0.32 | 2026-12-04 | RECOM buck modules checked against the ISL78201 and left off (owner): their current at rest breaks FR-29 (section 3, Buck) |
| 0.33 | 2026-12-04 | The buck's low-side MOSFET (Diodes DMTH6016LFDFWQ-7R) and inductor (Bourns SRP4020TA-100M), proposed in circuit design v0.7; the inductor is one DigiKey stocks, as the owner requires. Parts by maker updated |
| 0.34 | 2026-12-04 | Firmware is written, built and debugged in VS Code with Renesas' extensions, not e² studio (owner). OQ-22 narrows to the compiler and three checks: D1A support in the extensions, the peripheral start-up code (the RL78 Smart Configurator doesn't list the D1A), and the E2 Lite driver on ARM64 |
| 0.35 | 2026-12-04 | Board sensors (owner): a thermistor beside the processor (Vishay NTCS0603E3103FLT) and a humidity and air-temperature sensor (TI HDC3021QDEHRQ1; Renesas' humidity sensors are all obsolete), read awake and asleep, highest readings logged (section 3, NFR-2, NFR-8; circuit design v0.8, 5.9). Worst-case sleep current 0.47 mA. Parts by maker updated |
| 0.36 | 2026-12-04 | The owner accepted TI's HDC3021QDEHRQ1 as the humidity sensor, in place of a Renesas part, since Renesas' are all obsolete (section 3, Board sensors; parts by maker). The thermistor part, the sensor pins and the firmware stay proposed |
| 0.37 | 2026-12-04 | The 12 V input TVS (Bourns SMBJ24CA-Q) and the reverse-polarity FET's 15 V gate clamp (TI BZX84C15VDBZRQ1), proposed with the rest of sheet 1's parts in circuit design v0.9 (5.1). Parts by maker updated |
| 0.38 | 2026-12-04 | Section 3: harness slack so the dash can be read over USB still plugged in (proposed); the owner's kept suggestion for diagnosing the rest of the car, a CAN diagnostic plug per bus and the VCU+'s Ethernet port on a panel connector, not the dash (not decided); the VCU+ terminates its own buses. The power circuit, sheets 1 and 2, is drafted in full in circuit design v0.10, whose check of the buck's compensation corrects R3 to 2.0 kΩ |
| 0.39 | 2026-12-04 | OQ-24 narrowed (owner): the hazard switch is a chrome toggle under the dash lip, beside the car's existing under-dash toggles, like a period accessory, with no hole in the dash face. Proposed wiring through a separate LED-compatible hazard flasher on the always-on 12 V and a diode to each side. Still open: the toggle's part and rating, and the turn-signal switch and flasher (OQ-24, FR-37) |
| 0.40 | 2026-12-04 | OQ-24 changed (owner): the hazard switch is a push button that looks like it belongs in the original car, in place of v0.39's chrome toggle; a plain stainless push button was turned down as not original-looking. The car's own knobs all stay in use (owner). Proposed: a reproduction 1937 Buick knob (Bob's Automobilia DK-37) under the dash lip on a momentary switch, with a hidden step relay so one push turns the hazards on and the next turns them off. Still open: the knob's colour match, and the switch and relay behind it (OQ-24, FR-37) |
| 0.41 | 2026-12-05 | Programming: the board's E2 Lite header J3 (3M N2514-6002-RB) and its wiring from Renesas' RL78 connection notes, R20UT1994; the E2 Lite supplies only 3.3 V, so the board is powered from its own 12 V while it's programmed. The status LED (Rohm CSL0901VT1C) and J3 added to the parts by maker. Proposed with the rest of sheet 3's parts, the processor, in circuit design v0.11 (5.3) |
| 0.42 | 2026-12-05 | CAN bus side (section 3): TI's ESD2CAN24DBZRQ1 ESD diode and a footprint for TDK's ACT45B-510-2P-TL003 choke, fitted with 0 Ω straps until EMC testing asks for the choke, added to the parts by maker; the transceiver's DigiKey stock read from search snippets. Proposed with the rest of sheet 5's parts, CAN, in circuit design v0.12 (5.5): the split termination in 1206 for bus faults, still not fitted, and a 10 kΩ pull-up holding the transceiver in standby |
