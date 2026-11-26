# 01-Dash: Product Requirements (PRD)

| | |
|---|---|
| Status | **Draft v0.17** (2026-11-26), for review |
| Scope | Electronics and firmware behind the new instrument faceplate |
| Faceplate | [`../Mechanical/Faceplate/faceplate_v8.svg`](../Mechanical/Faceplate/faceplate_v8.svg), plate 250 × 137.5 mm. v8 predates v0.4: it still draws the P R N D letters and Regen kW. The gear gauge that replaces Regen kW is drawn on the options sheet, [`gear-indicator-options.svg`](gear-indicator-options.svg), option 1 and detail A |

**Decided** means agreed with the owner. **Proposed** means it's my default until someone reviews it. Open questions are numbered **OQ-n** and collected in section 9.

## 1. Summary

The 1937 Buick Special is being converted to electric drive, using a Tesla Model 3 motor. The original instrument cluster gets a new faceplate that looks factory 1937, with EV legends. Behind it, a custom board reads the EV system over CAN and drives the following:
- the four small-gauge needles, through gauge steppers: Charge, Motor °C, Battery °C and the gear (P R N D);
- a speed pulse to a bought cable drive box, which turns the original speedometer head's needle (its odometer and trip meter aren't used);
- the BRIGHT LIGHTS lamp, which also flashes to warn the driver (FR-34).

From the driver's seat it should look and behave like an original dash.

## 2. Goals and non-goals

**Goals**
1. Every instrument on the faceplate shows live data from the EV system.
2. With the car off, the dash looks original. The needles rest and no modern parts are visible.
3. Needles move like mechanical gauges: smooth and damped, never jumpy.
4. Faults and stale data are visible to the driver and never shown as a valid reading.
5. Calibration (tyre size, ratio, scales) can change without new firmware.

**Non-goals**
- Reusing the original small-gauge movements, the senders or the original speedometer cable. These originals are preserved, not used (decided). The speedometer head is the exception: it is reused (decided, 2026-11-11; section 4.1), for its needle only. Its odometer and trip meter aren't used (FR-5).
- Our own speedometer drive motor. A bought box turns the head instead (decided, 2026-11-11). The make-our-own parts list is kept, marked superseded.
- Screens, touch input or a range readout. Range was considered and not taken (decided).
- Choosing the EV system. The VCU is the Dynam Labs VCU+, running a Tesla Model 3 rear drive unit (decided by the owner, 2026-11-06). The BMS is the Dynam Labs DL-BMS-1, with the VCU+ as pack master (owner, 2026-11-12). The dash listens only to the VCU+. See OQ-1.
- A warning chime or buzzer. The original had none (decided, OQ-15).
- A message ring behind the SAFETY FIRST spot (removed by the owner, 2026-11-06). Faceplate drafts v3–v8 still cut its window. Warnings flash the BRIGHT LIGHTS lamp instead (FR-34, OQ-18).
- Faceplate artwork and printing, which are covered by the faceplate drafts.

## 3. System context

```
 EV system (Dynam Labs VCU+, Model 3 rear drive unit, Dynam DL-BMS-1)
        │ CAN
        ▼
 ┌──────────────── dash board (behind faceplate) ────────────────┐
 │ RL78/D1A MCU + CAN transceiver                                │
 │  ├─ 4 small-gauge steppers: Charge, Motor °C, Battery °C      │
 │  │  and Gear (P R N D, in place of Regen kW)                  │
 │  ├─ BRIGHT LIGHTS lamp LED                                    │
 │  └─ speed pulse output                                        │
 └────────┬──────────────────────────────────────────────────────┘
          │ speed pulse
          ▼
 cable drive box, bought: Dakota Digital ECD-200BT-1
 (in the car, OQ-20)
          │ new speedometer cable
          ▼
 original speedometer head: speed needle
 (odometer and trip meter not used, FR-5)
```

- **Sourcing:** every component is a Renesas part wherever Renesas makes one, bought from DigiKey (owner's rule, 2026-11-26). Where Renesas makes no such part, or only an obsolete one, the part comes from another maker, still from DigiKey. The parts are listed by maker at the end of this section.
- **Processor:** the Renesas RL78/D1A in an 80-pin LFQFP, orderable R5F10DMJCLFB#12, DigiKey 559-R5F10DMJCLFB#12-ND (decided by the owner, 2026-11-26, OQ-24). It replaces v0.15's RL78/F15 and v0.14's two TI DRV8908-Q1 gauge drivers, because it drives the four X27s from its own pins (below). From its datasheet (R01DS0463EJ0120, Rev. 1.20, 31 March 2026, Table 1-1 and section 1.7): a 16-bit RL78 core with 256 KB of flash, 16 KB of RAM and 8 KB of data flash for the calibration values (NFR-7); one aFCAN controller for the VCU+'s classic CAN at 500 kbit/s; a four-channel stepper motor controller/driver with zero-point detection; 68 I/O, 24 timer outputs and a 10-bit ADC with 6 + 2 channels; a 2.7 to 5.5 V supply; a 12 × 12 mm fine-pitch LFQFP. Its "L" grade runs from −40 to 105 °C, with the CPU at up to 24 MHz across that range (datasheet page 1). Renesas lists the RL78/D1A as AEC-Q100 qualified (Renesas automotive RL78 page), and so does DigiKey's listing. DigiKey had 952 in stock, at HKD 85.04 for one (DigiKey Hong Kong page and the Renesas distributor table, 2026-11-26); the US price wasn't read. It is soldered straight onto the board.
  - The owner's rule, set 2026-11-18: the processor must be AEC-Q100 qualified. That rules out every Espressif chip and every Renesas RA chip, neither of which carries the qualification. The RL78/D1A meets it (above).
  - **Gauge drive:** each X27.569 takes four of the chip's stepper outputs (sine + and −, cosine + and −), so both its coils are driven straight from the chip, with no driver chip; the 80-pin parts run four motors (datasheet Table 1-1). Each output is 8-bit PWM, pseudo 9-bit with the chip's 1-bit addition feature, at up to 20 kHz, which is above hearing (FR-31), and zero-point detection can sense when a needle reaches its stop without extra pins (User's Manual: Hardware, Rev. 1.20, chapter 15). The motor outputs are powered from the SMVDD0 and SMVDD1 pins, which must sit at the processor's own supply voltage (SMVDD0 = SMVDD1 = VDD, datasheet page 115). The coils are rated 5 to 9 V (Juken SP-X27-e-C, 7.1), so the processor runs from 5 V (OQ-25, answered in v0.16). An X27.569 coil draws about 22 mA at 5 V across its 230 Ω minimum (calculated); the datasheet gives the stepper outputs' characteristics at ±32 mA (page 115).
  - Its 105 °C top end meets NFR-2 with no margin. Running at 5 V eases the 12 V input stages; the 12 V inputs in 7.2 still need dividing or clamping to 5 V.
  - To check before the schematic depends on the chip (proposed): (a) how the aFCAN clock is taken from the crystal (hardware manual); (b) the motor outputs' voltage drop at about 22 mA, against the X27's 5 V minimum; (c) the stop-mode current and wake from the hard-wired inputs, for FR-26 and FR-29; (d) the pin assignment: four motors, CAN, the UART to the USB bridge, the speed pulse (FR-33), the lamp (FR-34) and the inputs in 7.2; (e) homing against the X27's internal stop (FR-27), with zero-point detection or a fixed overdrive.
  - **Clock:** an 8 MHz crystal on the X1 pins, ECS Inc. ECS-80-12-30Q-DS-TR: AEC-Q200, 12 pF load, ±30 ppm at 25 °C, ±100 ppm from −40 to 125 °C, 5.0 × 3.2 mm (ECS ECX-53Q datasheet); about 4,674 in stock at about $0.89 for one (DigiKey search snippet, 2026-11-26; the DigiKey part number wasn't read) (proposed). The L grade takes a 1.0 to 20.0 MHz crystal and lists 8 MHz into its PLL (datasheet pages 93 and 99). A crystal, not the internal oscillator, clocks CAN (proposed). Renesas sells no quartz crystals; its timing products, now sold to SiTime, have no part in this range in stock (Renesas XA family pages, 2026-11-26). Renesas publishes no load-capacitor values for its RL78 crystals, so the oscillator is matched on the real board (proposed). v0.14's 40 MHz Abracon crystal goes. The program and the calibration values live in the chip, so there is no external flash.
  - The chip has no USB, so the USB service port (OQ-17) goes through a USB-to-serial bridge on one of the chip's UARTs (accepted by the owner, 2026-11-18; kept by the owner, 2026-11-26): Microchip MCP2200T-E/SS, 20-SSOP at 0.65 mm pitch, listed by DigiKey at −40 to 125 °C ($2.61, 862 in stock, 2026-11-18) (proposed). Renesas makes no fixed-function USB-to-serial chip; its RL78/G1C microcontroller could act as one with Renesas' sample code, but it needs its own crystal and firmware, and the owner didn't take it (2026-11-26). The bridge is powered from the USB cable, not from the board. Its supply sets its UART logic level and can be 3.0 to 5.5 V (Microchip MCP2200 product page), so it runs straight from the cable's 5 V and talks to the processor's 5 V logic without a regulator (proposed; to check: the cable's 5 V can sit a little below the board's). It draws nothing in the car and only runs with a laptop attached (proposed). It needs its own 12 MHz crystal (MCP2200 datasheet DS20002228E, page 1). The USB data lines get an automotive ESD diode, TI TPD2E2U06QDBZRQ1, AEC-Q101, SOT-23 (DigiKey US, $0.74, 2026-11-18) (proposed); Renesas' ESD diodes are obsolete or sold only through DigiKey Marketplace. One check before ordering: the MCP2200 datasheet revision lists only the −40 to 85 °C industrial grade in its ordering information, so the 125 °C rating of the -E/SS rests on DigiKey's data until Microchip's page confirms it. The datasheet says the chip passes AEC-Q100 reliability testing, but Microchip's only automotive orderable (MCP2200T-E/MQVAO, VQFN) is sold in 3,300-piece reels, and no single-channel USB-to-serial bridge from any maker is sold AEC-Q100 qualified in single units, so the bridge is the one chip on the board without the qualification.
  - The chip's CAN controller works through an external transceiver: TI TCAN1042HGVDRQ1, AEC-Q100 Grade 1, with a standby mode and remote wake (DigiKey US, $2.23, 2026-11-18) (proposed). Renesas' only automotive CAN transceiver, the HA13721, is obsolete. The transceiver replaces the bench TJA1050, which has no standby. Its main supply, VCC, needs 4.5 to 5.5 V (TI TCAN1042-Q1 datasheet SLLSES9D); with the processor at 5 V, VCC and its logic supply VIO both come from the board's 5 V rail (Board power, below). The board wakes on its hard-wired lines (7.2), not on CAN, so the transceiver's remote wake isn't needed (proposed).
  - Programming and debugging go through the chip's single-wire TOOL0 debug pin, driven by Renesas' E2 emulator Lite, RTE0T0002LKCE00000R ($66.25, 638 in stock, DigiKey US, 2026-11-18) (proposed). The header on the board follows the E2 Lite user's manual (to check). Renesas lists its IDE, e² studio, for 64-bit Windows 10 and 11; whether it and the E2 Lite's USB driver run on the owner's ARM64 Surface is to check (OQ-22). No RL78/D1A starter kit or target board was found at Renesas or DigiKey (2026-11-26).
  - **Set aside on 2026-11-26, the same day it was chosen: the Renesas RL78/F15** (48-pin LFQFP, R5F113GKCLFB#15, DigiKey 559-R5F113GKCLFB#15-ND), v0.15's processor. Under the owner's Renesas rule the RL78/D1A replaced it, because Renesas makes no gauge driver chip and the D1A drives the motors itself. The F15 had more RAM (26 KB against 16 KB), a faster CPU at 105 °C (32 MHz against 24 MHz) and a smaller package (48 pins on 7 × 7 mm against 80 pins on 12 × 12 mm). Its description is in v0.15 of this file.
  - **Set aside on 2026-11-26: the TI MSPM0G3519-Q1** (48-pin LQFP, M0G3519QPTRQ1, DigiKey 296-M0G3519QPTRQ1CT-ND), chosen in v0.11 and again in v0.14. It had 128 KB of RAM, a 125 °C rating, a 12-bit ADC, an $8.24 LaunchPad probe and Zephyr support. Its full description, with its CAN, SPI, timer and standby figures, is in v0.14 of this file.
  - **Set aside on 2026-11-24: the Renesas RL78/F24** (48-pin LQFP, R7F124FGJ3AFB-C or R7F124FGJ4AFB-C), the owner's most likely pick in v0.12. Its pins take 5 V, which would have eased the 12 V input stages. Against it: on 2026-11-18 DigiKey US sold it only in lots of 250 or 2,000, with none in stock; it is a 16-bit core with 24 KB of RAM; and it needs Renesas' own tools, the CC-RL compiler (optimization limited after 60 days) or LLVM for RL78 and a $66.25 E2 Lite probe, with no Zephyr or Arduino support. The TI chip came out easier to buy and to work with in the comparison of 2026-11-24 (in stock one at a time, an $8.24 probe, VS Code through Zephyr, a 32-bit core). Its full description is in v0.12 of this file and in [`MCU-Selection-Notes/renesas.md`](MCU-Selection-Notes/renesas.md). With one chip chosen, one board takes it, and OQ-23 closes.
  - Reviewed and set aside (MCU review, 2026-11-18, in [`MCU-Selection.md`](MCU-Selection.md), research notes in [`MCU-Selection-Notes/`](MCU-Selection-Notes/)): the bare ESP32-S3 and the Renesas RA6E2 fail the AEC-Q100 rule. The Microchip ATSAME51J19A-AFT, the review's AEC-Q100 alternative with USB built in, fell when Microchip's own datasheet turned out to decode its F suffix as extended temperature, with a separate Z suffix for AEC-Q100, and because its standby current can reach 3.3 mA at 105 °C against the 1 mA target. The Renesas RH850/F1KM-S1 is qualified but has no USB and needs Renesas' own toolchain at three times the price. The RL78/F24, set aside here in v0.11 because it couldn't be bought in single units, came back in v0.12 and was set aside again in v0.14 (above). v0.14's fallback, the TI chip's 64-pin LQFP, went with the TI chip. A possible fallback for the RL78/D1A is its 100-pin sibling with two CAN channels and 512 KB of flash, R5F10DPLLFB#H2G (720 in the Renesas distributor table, 2026-11-26) (proposed).
- **Board power:** one 5 V rail from the 12 V permanent feed (proposed, v0.16), made by the buck alone, which runs all the time (decided by the owner, OQ-26, 2026-11-26). It feeds the processor, its four motor outputs (which must sit at the processor's own supply, above) and the CAN transceiver's VCC and VIO. Load: about 175 mA for the four X27s at worst (every coil on, at the 230 Ω minimum), up to about 70 mA for the transceiver, plus the processor (estimate). There is no 3.3 V rail any more: v0.14's TI TPS7A1633-Q1 LDO and its unchosen switched buck go. The bench R-78E5.0-0.5 does not go on the board: it is rated only to 85 °C, draws about 1.5 mA at no load, which alone exceeds the sleep target (FR-29), and its 28 V input limit is inside the transient envelope of NFR-1 (RECOM R-78E datasheet).
  - **Buck:** Renesas ISL78201AVEZ-T7A, AEC-Q100: 3 to 40 V in (44 V absolute maximum), up to 2.5 A, adjustable output, a light-load PFM mode that draws about 300 µA with no load, 2.8 µA typical and 4.5 µA maximum when shut down at 12 V, −40 to 105 °C, 20-lead HTSSOP at 0.65 mm pitch (Renesas ISL78201 datasheet FN8615, Rev. 2.00). DigiKey ISL78201AVEZ-T7ACT-ND, 250 in stock, CA$11.40 for one (DigiKey Canada and the Renesas distributor table, 2026-11-26) (proposed). It needs an external low-side MOSFET or a Schottky diode (not chosen). Its enable pin floats on, through an internal pull-up of about 1.2 µA, and takes no more than 5.5 V, so it must never be tied to 12 V. With the buck always on (OQ-26), nothing on the board turns it off; how the enable pin is held on is not chosen, and how the light-load PFM mode is selected isn't checked in the datasheet yet. The runner-up is the pin-compatible, buck-only ISL78206AVEZ-T7A (DigiKey 163, 2026-11-26).
  - **LDO, set aside (OQ-26, v0.17):** Renesas ISL78301, AEC-Q100: 6 to 40 V in (3 V in cold crank), 150 mA, 22 µA typical and 28 µA maximum quiescent at 14 V with no load, 2 µA shut down, −40 to 125 °C, 14-lead HTSSOP at 0.65 mm pitch (Renesas ISL78301 datasheet FN6705, Rev. 2.00). The 5 V version is ISL78301FVEBZ-T7A, DigiKey ISL78301FVEBZ-T7ACT-ND: 28 in stock in the Renesas table and 18 on DigiKey Canada, CA$4.89 (2026-11-26) (proposed). Renesas has no automotive LDO with single-digit-µA quiescent current; v0.14's TI part drew 5 µA. At 150 mA it can't carry the motors, and it would turn about 1.35 W into heat at 14 V in, so it could only have held the processor up while the board sleeps. With the buck always on, that job goes away.
  - **Awake and asleep (OQ-26, decided by the owner, 2026-11-26):** the buck runs all the time from the permanent feed and drops into PFM at light load. The processor is never unpowered: it sleeps in a stop mode and wakes on the hard-wired inputs (FR-26). The sleep current is the buck's no-load draw, about 0.3 mA, plus the processor's stop-mode current (check (c) above) and the CAN transceiver's standby current. Those haven't been added up yet against FR-29's target of 1 mA or less.
- **12 V input protection:** a Renesas P-channel MOSFET in the 12 V feed blocks reverse polarity (NFR-1): NP36P04SDG-E1-AY, −40 V, −36 A, 17 mΩ at 10 V gate drive, gate rated ±20 V so it needs a Zener clamp, 175 °C junction, AEC-Q101, TO-252 (DPAK) (Renesas part page); DigiKey 559-NP36P04SDG-E1-AYCT-ND, 5,130 in stock, CA$4.26 (Renesas distributor table and DigiKey Canada, 2026-11-26) (proposed). Renesas makes no automotive ideal-diode controller. The load-dump and transient protection isn't chosen.
- **Gauge steppers:** Juken X27.569 steppers (front contacts, internal stop) for the four small gauges. The internal end stop is used for homing, and the steps are fine (decided, 2026-11-12; chosen over hobby servos).
- **Gauge drivers:** none. The processor drives the four X27s itself (Processor, above), so v0.14's two TI DRV8908-Q1 go (v0.16). Renesas makes no automotive multi-half-bridge or stepper driver chip (Renesas motor-driver and automotive driver selectors, 2026-11-26).
- **Speedometer drive:** the Dakota Digital ECD-200BT-1 cable drive box, bought outside DigiKey (decided, 2026-11-11). Parts and costs are in [`../Electrical/Speedometer-Drive-All-In-One-Parts-List.md`](../Electrical/Speedometer-Drive-All-In-One-Parts-List.md). The make-our-own drive, [`../Electrical/Speedometer-Drive-Parts-List.md`](../Electrical/Speedometer-Drive-Parts-List.md), is superseded.
- **Harness:** one connector on the back of the board (NFR-5) carries CAN, 12 V permanent, ground, ignition/run, charge wake, high beam and panel lighting, plus the speed pulse to the box in the car (OQ-20).
- **Firmware:** C on Renesas' toolchain for the RL78, either the CC-RL compiler (optimization limited after a 60-day trial) or LLVM for RL78, which covers every RL78 device and which e² studio finds by itself (LLVM for Renesas RL78 17.0.1.202606 release notes); there is no Zephyr or Arduino support (MCU review, 2026-11-18, [`MCU-Selection-Notes/renesas.md`](MCU-Selection-Notes/renesas.md)); to be chosen (OQ-22). The bench firmware (Arduino-ESP32, about 1,500 lines) is rewritten rather than ported; the review's estimate, made for the TI chip, was 7 to 12 days (proposed). The needles are now moved through the D1A's stepper controller rather than over SPI to driver chips. The needle, CAN-decoding and warning logic is written apart from the chip's own drivers, so it can be tested on its own (proposed).

**Parts by maker (v0.17).** The board's active parts and where each comes from. Stock was read on 2026-11-26 unless another date is given; "Renesas table" means the DigiKey count on the part's Renesas page. Prices and full figures are in the lines above.

| Job | Part | Maker | DigiKey stock | Why not Renesas |
|---|---|---|---|---|
| Processor and gauge drive | R5F10DMJCLFB#12 (RL78/D1A) | Renesas | 952 | |
| 5 V buck | ISL78201AVEZ-T7A | Renesas | 250 | |
| Reverse-polarity MOSFET | NP36P04SDG-E1-AY | Renesas | 5,130 | |
| Debugger (tool, not on the board) | E2 emulator Lite, RTE0T0002LKCE00000R | Renesas | 638 (2026-11-18) | |
| CAN transceiver | TCAN1042HGVDRQ1 | TI | not re-read | Renesas' only automotive one, the HA13721, is obsolete |
| USB-to-serial bridge | MCP2200T-E/SS | Microchip | 862 (2026-11-18) | Renesas makes no bridge chip; the RL78/G1C option wasn't taken (owner) |
| USB ESD diode | TPD2E2U06QDBZRQ1 | TI | not re-read | Renesas' ESD diodes are obsolete or Marketplace-only |
| Processor crystal, 8 MHz | ECS-80-12-30Q-DS-TR | ECS Inc. | about 4,674 (search snippet) | Renesas sells no crystals |
| Bridge crystal, 12 MHz | not chosen | | | Renesas sells no crystals |
| Speed-pulse MOSFET | 2N7002LT1G (speed-drive list, item B1) | onsemi | 728,698 (quote, 2026-11-11) | Renesas' small-signal MOSFETs are obsolete. With the processor at 5 V, Renesas' RJF0608JSP-00#J0 (SOP-8, AEC-Q101, gate 3.5 to 12 V; 2,475 in the Renesas table) becomes a candidate, but no single-unit DigiKey listing was found. onsemi's AEC-Q101 version of B1 is the 2V7002LT1G |
| Gauge steppers | X27.569 | Juken (DigiKey Marketplace) | | Renesas makes no motors |
| Harness connector | ATM15-12PA-BM01 | Amphenol | | Renesas makes no connectors |

Not chosen yet: the buck's low-side switch and inductor, the load-dump protection, the MOSFET's Zener clamp, and the passives.

## 4. Instruments: functional requirements

### 4.1 Speedometer

| ID | Requirement |
|---|---|
| FR-1 | Shows road speed on the original AC speedometer head, on its own 0–120 MPH dial (decided, 2026-11-11). A bought electronic cable drive box, the Dakota Digital ECD-200BT-1, turns the head through a new speedometer cable (decided, 2026-11-11). The board sends the box a speed pulse (FR-33). The legend stays MPH (decided). |
| FR-2 | Speed is computed from the motor speed the inverter reports, divided by the drive unit's fixed reduction and multiplied by the tyre rolling circumference (decided, OQ-2). The reduction and circumference are calibration values. Wheelspin makes it read high and locked wheels briefly read low; no wheel-speed sensor is added. |
| FR-3 | Never reads below true speed. Target accuracy is 0 to +2 MPH from 0 to 120 MPH (proposed). With the original head, the reading also depends on the head's own movement, which hasn't been checked against a known input yet. Nothing else counts the pulses (FR-5), so the pulse rate can be bent to correct the head's error (OQ-21). |
| FR-4 | Above 120 MPH the needle holds at 120. It never wraps or hits the stop hard. Holding it means capping the pulse rate. |
| FR-33 | The board makes the speed pulse on one timer output of the processor, at a rate proportional to road speed (FR-2). The box stays on one fixed pulses-per-mile preset. The firmware scales the pulse rate by the head's turns per mile, a calibration value (NFR-7), so the head is trimmed in firmware rather than with the box's own adjustment (proposed). The output stage and rates are in [`../Electrical/Speedometer-Drive-All-In-One-Parts-List.md`](../Electrical/Speedometer-Drive-All-In-One-Parts-List.md), section B. They are inferred until Dakota confirms what its speed input expects. |

### 4.2 Odometer and trip

| ID | Requirement |
|---|---|
| FR-5 | The original head's odometer (5 drums) and trip meter (4 drums, the last one tenths) aren't used. Both were already broken when the car came in, and they stay as they are, not repaired (decided by the owner, 2026-11-17, OQ-21; [`Original-Gauges.md`](Original-Gauges.md)). The dash shows no distance. The drum counters stepped by the ESP32 in v0.3 stay dropped. FR-6 to FR-8 (the trip-reset knob, distance from the cable, and distance stored by the ESP32) are deleted (owner, 2026-11-17). |

### 4.3 Charge (was Gas)

| ID | Requirement |
|---|---|
| FR-9 | Shows battery state of charge on the E / ½ / F scale, using the BMS's usable SOC: E is 0 % usable and F is 100 % usable (decided, OQ-3). As with a fuel gauge, E means stop soon; the pack still holds its bottom buffer. |

### 4.4 Motor °C (was Water)

| ID | Requirement |
|---|---|
| FR-10 | Shows motor temperature on the 0 / 60 / 120 °C scale (decided). The 0–60 and 60–120 halves of the original dial are unequal in length, so each half is mapped on its own. |
| FR-11 | The source is the stator temperature the inverter reports (decided, OQ-4). Check the 120 °C top end against the controller's derate threshold once the controller is chosen. |

### 4.5 Battery °C (was Oil)

| ID | Requirement |
|---|---|
| FR-12 | Shows battery temperature on the −20 / 20 / 60 °C scale (decided). The car will be driven and parked outdoors in freezing weather, so the full cold range stays on the dial (OQ-5). Readings beyond the scale hold at the end of the scale. |
| FR-13 | The source is the hottest cell temperature from the BMS (decided, OQ-6). |

### 4.6 Gear (replaces Regen kW, was Battery ammeter)

| ID | Requirement |
|---|---|
| FR-23 | Shows the gear the VCU confirms with a needle on a small gauge, pointing at P, R, N or D on that gauge's scale (decided by the customer, 2026-11-11: option 1 on the gear-indicator options sheet). The gear gauge takes Regen kW's place, bottom right, and looks as drawn on that sheet, [`gear-indicator-options.svg`](gear-indicator-options.svg), option 1 and detail A: legend "Gear", P at the top of the scale and D at the bottom (owner, 2026-11-11). Regen kW and its requirements (FR-14 to FR-16) are dropped. The backlit P R N D letters of v0.3, their LEDs and their light isolation are dropped, so OQ-16 is closed. |
| FR-24 | The gear needle rests on P whenever it isn't showing a live gear: with the key off, including while charging, and when the gear is unknown or stale (decided by the owner, 2026-11-11, OQ-19; replaces v0.3's "no letter lit", OQ-9). With the key off the car is parked or charging. The VCU+ sleeps when ignition is removed and wakes only on ignition or a charging plug (Quick Start Guide, "Sleep Mode"), and it blocks gear engagement while a charging plug is detected (Quick Start Guide, "EVSE"). The board knows the key is off from its own ignition input (7.2), or from the VCU's going-to-sleep message (7.1) (proposed). P sits at the motor's stop end, so homing at power-up (FR-27) leaves the needle on P (proposed). With the key on, a gear the VCU reports as unknown, or no gear message at all, is a fault. The needle shows P then (decided), and the BRIGHT LIGHTS lamp flashes (FR-34, FR-35), so the driver can tell a fault from a real P (goal 4). |

### 4.7 BRIGHT LIGHTS lamp

| ID | Requirement |
|---|---|
| FR-25 | Lights steady when high beam is on, from a hard-wired 12 V high-beam input, as on the original. |
| FR-34 | The same lamp warns the driver: with the key on, it flashes while any warning in FR-35 is active (decided by the owner, 2026-11-17, OQ-18). Flashing takes priority over high beam, and the lamp goes back to steady or off when the warning clears (decided). It flashes about twice a second, equal on and off (proposed). The lamp only says that something is wrong; which warning it is goes in the diagnostics log (NFR-8), read over the board's USB port (OQ-17). There is no other warning light, and READY, CHARGING and POWER LIMITED aren't shown (owner, 2026-11-17, OQ-18). |
| FR-35 | The warnings that flash the lamp (decided by the owner, 2026-11-17): **(1) VCU fault:** the latest Dynam message 500 `VCU_errorMatrix` has any bit set (7.1). Dynam's DBC gives no send rate for message 500, so the lamp follows the latest one received. **(2) Lost data:** any CAN message the dash uses is stale (FR-28), except in the first 2 s after key-on, while the VCU starts (FR-27) (proposed). **(3) Gear fault:** the VCU reports the gear as invalid (FR-24). **(4) 12 V not charging:** while message 300 reports pre-charge done (`BMS_precharge` = 2), so the traction pack is switched in, the board's own reading of its 12 V supply stays below 13.0 V for more than 30 s (threshold and time proposed, calibration values, NFR-7). That means the DC-DC isn't charging the 12 V battery (NFR-1). Set the threshold once the 12 V battery and the DC-DC are chosen. |

### 4.8 Night lighting

| ID | Requirement |
|---|---|
| FR-32 | Panel lighting comes on with the parking/headlamp switch, as on the original (decided, OQ-14). It uses warm-white LEDs, chosen to look like incandescent bulbs (proposed). The panel LEDs run straight from the panel-lighting feed, not through the ESP32, so they light even while the board sleeps (proposed). There is one night level and no dimmer knob (decided). |

## 5. Power, start-up and shut-down

| ID | Requirement |
|---|---|
| FR-26 | The board is fed from permanent 12 V. It wakes on ignition/run, or on a hard-wired charge-wake signal (decided). The charge wake is one spare VCU+ high-side output (HS1–HS8, 1.5 A each, Quick Start Guide, J3), which a VCU+ plugin holds on whenever the VCU+ is awake: at key-on and while charging. The plugin sets it with `setOut` in `onTick()` and clears it with `clearOut` in `onSleep()` (Plugin Reference Manual) (decided by the owner, 2026-11-18). The VCU+'s high-side supply pins, J3-6 and J3-7, must be fed from permanent 12 V, or the output is dead while charging. Dynam doesn't state whether plugins run while charging; confirm that with Dynam or on a VCU+ before the harness is built. When both are off, it parks every small-gauge needle at rest, stops the speed pulse, turns off every light, and then sleeps. Rest is the bottom of each scale (decided by the owner, 2026-11-06), except the gear gauge, which rests on P (FR-24). |
| FR-27 | At power-up it homes every small-gauge stepper against its stop. There is no needle sweep (decided, OQ-12): after homing, the needles rise to their readings as on an original dash. Live readings show within 2 s of ignition on (proposed). |
| FR-28 | If a signal is stale for more than 500 ms (proposed), its needle eases back to rest. A needle never freezes on its last value. For the speedometer, the speed pulse ramps down to zero. With the key on, stale data also flashes the BRIGHT LIGHTS lamp (FR-35). |
| FR-29 | Sleep current is low enough not to drain the 12 V battery over weeks parked. The target is ≤ 1 mA (proposed). |

## 6. Needle behaviour

| ID | Requirement |
|---|---|
| FR-30 | Each small-gauge needle is updated at least 50 times a second, with damping set per gauge (proposed). The gear needle responds quickly (proposed); the temperature needles move slowly, like the originals. The speed needle moves with the head's own damping. |
| FR-31 | No audible stepper noise or visible stepping at normal speeds (proposed: microstepping). |

## 7. Interfaces

### 7.1 CAN signals needed

The source is the Dynam Labs VCU+ (OQ-1); its manuals and its DBC file, [`dynam-VCU+.dbc`](Vendor-Docs/dynam-VCU+.dbc), are in [`Vendor-Docs/`](Vendor-Docs/). Message IDs below are decimal, as in the DBC. The DBC gives no bit rate; Dynam says it "is usually 500 kbps" (Dynam Pulse getting-started page). The VCU+ must provide these signals on CAN. For any signal its standard messages lack, a VCU+ plugin can send a custom CAN message on CAN2 or CAN3 (Plugin Reference Manual, `sendCAN`).

| Signal | Unit | Used by | Notes |
|---|---|---|---|
| Motor speed | rpm | Speed pulse (speed needle) | ÷ fixed reduction × tyre circumference (FR-2, FR-33). Dynam message 200 `DI_state`, signal `DI_rpm` (DBC) |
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

Pack voltage and pack current (or pack power) are no longer needed: they fed Regen kW, which the gear gauge replaces (v0.4). Ready to drive, charging active and power limit active are no longer needed either: they fed the message ring, and they aren't shown on the dash (OQ-18, v0.5).

### 7.2 Discrete I/O

Every input below, and CAN, comes in through the one harness connector (NFR-5). The outputs stay inside the cluster, except the speed pulse, which goes out through the same connector to the box in the car (OQ-20). The USB service port is on the board and isn't on the harness connector (OQ-17).

| Signal | Direction | Notes |
|---|---|---|
| 12 V permanent | in | Supply. The board also measures it, through a resistor divider into an analog input of the processor, for the 12 V check (FR-35) |
| Ground | in | Supply return |
| Ignition / run | in | Wake |
| Charge wake | in | Wake while charging. From a VCU+ high-side output that a plugin holds on while the VCU+ is awake, at key-on and while charging (FR-26) |
| High beam | in | BRIGHT LIGHTS |
| Panel lighting | in | From the parking/headlamp switch; feeds the panel LEDs (FR-32) |
| Speed pulse | out | To the cable drive box in the car (FR-33, OQ-20), through the harness connector |
| 4 small-gauge steppers, lamp LED | out | Inside the cluster; not on the harness connector |
| USB service port | both | On the board, reached only with the cluster out; not on the harness connector. Carries configuration (NFR-7) and diagnostics (NFR-8) (decided, OQ-17) |

**Note (2026-11-06, updated in v0.7):** the connector carries 9 wires, the speed pulse included (OQ-20).

The wake wires stay hard-wired (decided by the owner, 2026-11-18, once the VCU+ was chosen). Two options with fewer wires were considered and not taken:
- **Wake over CAN (7 wires):** a CAN transceiver that switches the board's supply on when it sees bus traffic would replace the ignition and charge-wake wires.
- **One VCU+ wake wire (8 wires):** the charge-wake output above would replace the ignition wire.

The reasons:
- The harness connector doesn't get smaller.
- With its own ignition wire, the board wakes at key-on even when the VCU+ is dead or the bus is broken, so the lost-data warning can flash (FR-35, goal 4). Woken only by the VCU+, the board would stay dark then, with every needle at rest, which looks like the car is off.
- Dynam doesn't state that the VCU+ sends CAN while charging, or that it goes silent when it sleeps.
- Any other node on the bus could wake the board, or keep waking it, and drain the 12 V battery.

High beam and panel lighting could still come over CAN, but only if another module reads the light switch and sends its state. Nothing in the current plan does that, so they stay hard-wired too.

## 8. Non-functional requirements

| ID | Requirement |
|---|---|
| NFR-1 | **Supply:** 12 V nominal, working from 9 to 16 V, with reverse-polarity protection and automotive transient protection (proposed). The 12 V comes from a DC-DC on the traction pack that charges a small 12 V battery (decided, OQ-13). The battery keeps the permanent feed alive while the pack contactors are open. |
| NFR-2 | **Temperature:** works from −40 to +105 °C ambient behind the dash (proposed; was −20 to +70 °C until v0.11). Sun-soaked dashboards measure about 70 °C, the closed cluster housing plus the regulator and motor drivers add heat on top, and every automotive temperature grade starts at −40 °C, so the wider range costs nothing in part selection (MCU review, 2026-11-18). Every part behind the dash is rated to at least 105 °C (proposed). |
| NFR-3 | **Look:** nothing modern is visible from the driver's seat. Everything sits behind the faceplate and inside the cluster housing. |
| NFR-4 | **Fit:** the board and mechanisms fit the cluster housing depth (to be measured). The cable drive box sits in the car, so it doesn't have to fit (OQ-20). |
| NFR-5 | **Connector:** the cluster has exactly one cable to the car. Its single harness connector is mounted on the back of the PCB, so the cluster unplugs in one step (decided). CAN, power, ground, every discrete input in 7.2 and the speed pulse go through it, and nothing else is wired between the cluster and the car. It is a sealed automotive connector (proposed). The connector is a 12-pin pair in the Deutsch DTM size from Amphenol's ATM series. It is vertical, so the plug goes straight in from behind the cluster (decided by the owner, 2026-11-18). Header on the board: Amphenol ATM15-12PA-BM01 (DigiKey 889-3336-ND), with gold contacts, 30.20 mm tall above the board (DigiKey). Plug on the harness: Amphenol ATM06-12SA (DigiKey 889-1482-ND) or TE Deutsch DTM06-12SA, keyed A like the header. The plug's wedge lock, sockets and crimp tool are still to pick, once the wire sizes are known. The 12 pins carry the 9 wires in 7.2 and leave 3 spare. The harness is clamped to the car near the cluster, so the board doesn't carry the harness's weight (proposed). **Exception:** the cable drive box sits in the car (OQ-20), so its cable to the head is a second link between the car and the cluster. The cable unscrews from the head's input, so the cluster still comes out (proposed). |
| NFR-6 | **Units:** SI inside firmware and documentation. Converted for display only where the faceplate legend requires it (MPH). |
| NFR-7 | **Configuration:** calibration values (tyre circumference, ratio, the head's turns per mile, gauge maps, CAN IDs and scaling) live in non-volatile memory and can be changed without reflashing (proposed), over the board's USB port, with the cluster out (decided, OQ-17). |
| NFR-8 | **Diagnostics:** a log of received signals, states and faults (proposed), read over the board's USB port, with the cluster out (decided, OQ-17). |
| NFR-9 | **Build class:** IPC Class 3, high-reliability (decided by the owner, 2026-11-24: "we will be creating a Class 3 product"). The bare board is made to IPC-6012 Class 3, the assembly is built and inspected to IPC-A-610 and J-STD-001 Class 3, and the harness side of the connector (NFR-5) is crimped to IPC/WHMA-A-620 Class 3 (proposed). The board house and the assembler are told the class when the board is ordered, and the Altium design rules, such as the annular ring with no via breakout, are set to match (proposed). Parts whose solder joints can be inspected after soldering are preferred, such as the leaded LFQFP and HTSSOP packages in section 3 over leadless QFN packages (proposed). Class 3 covers how the board is made; part qualification is separate, AEC-Q100 for the processor (section 3). |

## 9. Open questions

### 9.1 Open

| # | Question | Options | Where |
|---|---|---|---|
| OQ-22 | Firmware toolchain for the RL78/D1A | Renesas' CC-RL compiler (optimization limited after a 60-day trial) or LLVM for RL78, in Renesas' e² studio either way. There is no Zephyr or Arduino support. e² studio is listed for 64-bit Windows 10 and 11, so check whether it and the E2 Lite's USB driver run on the owner's ARM64 Surface, or use another PC. Either way the bench firmware is rewritten in C. Raised in v0.11 for the TI chip; moved to the RL78 in v0.15. | Section 3 (Firmware), M2 |

### 9.2 Answered in v0.2

| # | Question | Answer | Where |
|---|---|---|---|
| OQ-2 | Speed source | Motor rpm ÷ fixed reduction × tyre circumference | FR-2 |
| OQ-3 | Charge gauge E / F | BMS usable SOC: E = 0 %, F = 100 % usable | FR-9 |
| OQ-4 | Motor °C source | Stator | FR-11 |
| OQ-5 | Driven in freezing weather? | Yes; keep −20 / 20 / 60 °C | FR-12 |
| OQ-6 | Battery °C source | Hottest cell | FR-13 |
| OQ-7 | Regen kW while charging | Shows charge power on the regen side | FR-16 (removed in v0.4 with Regen kW) |
| OQ-8 | Message priority | SERVICE > CHARGING > POWER LIMITED > READY > SAFETY FIRST | FR-20 (removed in v0.3 with the ring) |
| OQ-9 | Gear letter with the car off | None lit | FR-24 (replaced in v0.4: the gear needle rests on P, OQ-19) |
| OQ-10 | Odometer unit | Miles | FR-7 (removed in v0.6 with the odometer, OQ-21) |
| OQ-11 | Trip reset | Period-style knob under the dash, on the counter's mechanical reset | FR-6 (the head's own reset knob in v0.4; removed in v0.6 with the trip meter, OQ-21) |
| OQ-12 | Needle sweep at start-up | No | FR-27 |
| OQ-13 | 12 V source | DC-DC from the traction pack, charging a small 12 V battery | NFR-1 |
| OQ-14 | Night lighting | On with the parking/headlamp switch, one night level, no dimmer | FR-32 |
| OQ-15 | Warning chime | None | Section 2 |

### 9.3 Answered in v0.4

| # | Question | Answer | Where |
|---|---|---|---|
| OQ-16 | Gear-letter light bleed | Closed: the customer chose a gear needle on a small gauge (option 1), so there are no lit letters | FR-23 |
| OQ-19 | Gear needle rest | On P: with the key off the car is parked or charging. A gear fault with the key on also shows P until OQ-18 is answered (owner, 2026-11-11) | FR-24 |

Which small gauge gives way to the gear gauge was settled in the same revision: Regen kW, bottom right, as drawn on the options sheet (owner, 2026-11-11). It never had a question number.

### 9.4 Answered in v0.5

| # | Question | Answer | Where |
|---|---|---|---|
| OQ-18 | Warnings without the message ring | The BRIGHT LIGHTS lamp, the original high-beam lamp at the top of the speedometer head, flashes for a VCU fault, lost data, a gear fault or a 12 V battery that isn't being charged. Steady still means high beam. READY, CHARGING and POWER LIMITED aren't shown: the gauges cover them (owner, 2026-11-17) | FR-34, FR-35 |

### 9.5 Answered in v0.6

| # | Question | Answer | Where |
|---|---|---|---|
| OQ-1 | Which VCU, inverter and BMS drive the Model 3 motor | **VCU** (2026-11-06): Dynam Labs VCU+, the unit the firm used on the 997 EV. It supports the Model 3 **rear** motor only, so the drive unit is a Model 3 rear (Quick Start Guide, "Drive Unit"). **BMS** (owner, 2026-11-12): Dynam Labs DL-BMS-1, with the VCU+ as pack master, so the dash listens only to the VCU+. Dynam's BMS is in beta. The bench uses simulated CAN from the Fake VCU, built to Dynam's DBC | Sections 2, 3, 7.1 |
| OQ-17 | Service link | A USB port on the board, reached with the cluster out. Configuration, diagnostics and which warning the lamp is flashing for are all read there. No Bluetooth, Wi-Fi or CAN service path is needed (owner, 2026-11-17) | NFR-7, NFR-8, FR-34, 7.2 |
| OQ-20 | Where the cable drive box sits | In the car (owner, 2026-11-17: "in the confines of the car"). So the speed pulse takes the ninth harness-connector pin, the box's cable to the head is an exception to NFR-5, and the box no longer has to fit the cluster (NFR-4) or take its key-on 12 V from the board | Section 3, 7.2, NFR-4, NFR-5 |
| OQ-21 | Speedometer conflicts from reusing the head | The head's odometer and trip meter aren't used: both were broken when the car came in, and they stay as they are, not repaired (owner, 2026-11-17). Nothing else counts the pulses, so the needle wins all three cases: (a) the pulse rate can be bent to correct the needle (FR-3), (b) the needle holds at 120 MPH (FR-4), (c) the pulse ramps to zero on stale data (FR-28). The board doesn't store distance either: FR-8 deleted (owner, 2026-11-17) | FR-3, FR-4, FR-5, FR-28 |

### 9.6 Answered in v0.14

| # | Question | Answer | Where |
|---|---|---|---|
| OQ-23 | One PCB that takes either processor | Closed: with one processor chosen (OQ-24), one board layout takes it. The options were a plug-in processor card, both footprints on one board, or one layout per chip (raised in v0.12) | Section 3 (Processor) |
| OQ-24 | Which processor goes on the board | The TI MSPM0G3519-Q1 in the 48-pin LQFP, M0G3519QPTRQ1, DigiKey 296-M0G3519QPTRQ1CT-ND (owner, 2026-11-24). The Renesas RL78/F24 is set aside. The owner also looked at the same chip's 64-pin (M0G3519QPMRQ1) and 80-pin (M0G3519QPNRQ1) packages before settling on the 48-pin. Superseded in v0.15 (9.7) | Section 3 (Processor), M2 |

### 9.7 Answered in v0.15

| # | Question | Answer | Where |
|---|---|---|---|
| OQ-24 | Which processor goes on the board (reopened) | The Renesas RL78/F15 in the 48-pin LFQFP, R5F113GKCLFB#15, DigiKey 559-R5F113GKCLFB#15-ND, AEC-Q100, in stock (owner, 2026-11-26). The TI MSPM0G3519-Q1 is set aside. Superseded in v0.16 (9.8) | Section 3 (Processor), M2 |

### 9.8 Answered in v0.16

| # | Question | Answer | Where |
|---|---|---|---|
| OQ-24 | Which processor goes on the board (reopened again) | The Renesas RL78/D1A in the 80-pin LFQFP, R5F10DMJCLFB#12, DigiKey 559-R5F10DMJCLFB#12-ND, AEC-Q100, 952 in stock. It drives the four X27s itself, so it also replaces the two TI DRV8908-Q1 gauge drivers. Chosen by the owner on 2026-11-26 under the new rule that every part is Renesas where Renesas makes one. The RL78/F15 is set aside | Section 3 (Processor, Gauge drivers), M2 |
| OQ-25 | Which supply the processor runs from | 5 V. The RL78/D1A's motor outputs must sit at its own supply (SMVDD0 = SMVDD1 = VDD, datasheet page 115), and the X27 coils are rated 5 to 9 V, so the board has one 5 V rail and no 3.3 V rail | Section 3 (Processor, Board power) |

### 9.9 Answered in v0.17

| # | Question | Answer | Where |
|---|---|---|---|
| OQ-26 | How the 5 V rail is powered awake and asleep | Option (A): the ISL78201 buck alone, always on, in its light-load PFM mode, at about 0.3 mA with no load. The processor sleeps in a stop mode on that rail. The ISL78301 LDO is set aside, and options (B), an LDO for sleep OR-ed with the buck, and (C), a self-hold latch, weren't taken. Chosen by the owner on 2026-11-26 | Section 3 (Board power), FR-29 |

## 10. Milestones (proposed)

| # | Milestone | Done when |
|---|---|---|
| M0 | PRD agreed | Open questions answered or deferred with an owner |
| M1 | Bench needle | A microcontroller + CAN transceiver + one X27.569 follows a simulated CAN signal smoothly. Done on the bench with a classic-ESP32 dev board (Dash Brain step 2, 2026-11-17) |
| M2 | Bench dash | All four small-gauge needles (the gear gauge included), the lamp and the speed pulse run from replayed CAN data, on the RL78/D1A (OQ-24) with the rewritten firmware (proposed) |
| M3 | Speedometer and power | The board's speed pulse turns the original head through the cable drive box, and the needle follows the simulated speed. Key-off parking works on hold-up power |
| M4 | PCB rev A | A board that fits the cluster housing passes the M2–M3 tests |
| M5 | In car | Works against the real VCU, with speed checked against GPS |

## Revision history

| Rev | Date | Change |
|---|---|---|
| 0.1 | 2026-10-29 | First draft from the faceplate decisions (drafts v1–v8) |
| 0.2 | 2026-10-29 | Review with the owner: OQ-2 to OQ-15 answered, OQ-1 deferred. Adds the charge wake (FR-26), night lighting (FR-32), gear-letter light isolation (FR-23), the single harness connector on the back of the board (NFR-5), OQ-16 and OQ-17. |
| 0.3 | 2026-11-06 | Message ring removed by the owner: FR-17 to FR-22 and the old M3 deleted, ring references taken out of FR-13, FR-26 to FR-28, FR-32, sections 3 and 7, and NFR-4. Adds OQ-18 (warnings without the ring) and the connector wire-count note in 7.2. Records the VCU in OQ-1 (Dynam Labs VCU+, Model 3 rear drive unit) and adds its manuals in `Docs/Vendor-Docs/`. |
| 0.4 | 2026-11-11 | Owner's hybrid speedometer: the original head, turned by a bought cable drive box (Dakota Digital ECD-200BT-1) from a speed pulse on the board, replaces the X27 speedometer, and the head's own odometer and trip meter replace the drum counters (FR-1, FR-3 to FR-8 rewritten, FR-33 added). Customer's gear-indicator pick, option 1: a needle on a small gauge replaces the lit P R N D letters (FR-23 and FR-24 rewritten, gear-letter dimming taken out of FR-32, OQ-16 closed). The owner put the gear gauge in Regen kW's place, as drawn on the options sheet: Regen kW deleted (FR-14 to FR-16, its CAN signals), and the gear gauge is now section 4.6, with BRIGHT LIGHTS and night lighting renumbered 4.7 and 4.8. The gear needle rests on P (FR-24, from the VCU+ sleep and charging behaviour in its manuals), with a going-to-sleep CAN message from a VCU+ plugin (7.1). Sections 1–3, 5–8 and the milestones changed to match. Records the owner's small-gauge rest rule of 2026-11-06 in FR-26. Adds OQ-19 to OQ-21; OQ-19 (gear needle rest) answered in the same revision. |
| 0.5 | 2026-11-17 | OQ-18 answered by the owner: the BRIGHT LIGHTS lamp flashes for warnings (FR-34), and FR-35 lists them, including a new 12 V check measured by the board. FR-24, FR-25 and FR-28 point to the lamp. Section 1, the non-goals, 7.1 (Dynam messages 500 and 300 replace the four message-ring flags) and 7.2 (12 V measured by the board) changed to match. |
| 0.6 | 2026-11-17 | OQ-1, OQ-17, OQ-20 and OQ-21 answered, so no open questions remain. OQ-1: the BMS is the Dynam DL-BMS-1, with the VCU+ as master (sections 2 and 3). 7.1 now names each signal's message: Dynam's 102 (gear, no plugin needed), 200 and 202, and our 310 for charge and battery °C, sent by a VCU+ plugin. The bit-rate line now cites Dynam rather than the DBC, which has none. X27.168 changed to X27.569 (section 3, M1). OQ-17: configuration, diagnostics and the lamp's warning log go through a USB port on the board, reached with the cluster out (NFR-7, NFR-8, FR-34, 7.2). OQ-20: the cable drive box sits in the car, so the speed pulse is the ninth harness-connector pin (section 3, 7.2), the box drops out of NFR-4, and its cable to the head is an exception to NFR-5. OQ-21: the head's odometer and trip meter aren't used and stay broken, so the needle wins every conflict. FR-5 rewritten; FR-6 to FR-8 deleted (FR-8 by the owner). Odometer and trip wording taken out of sections 1–3, FR-3, FR-4, FR-28, 7.1, 7.2, NFR-6, 9.2 and M3. |
| 0.7 | 2026-11-18 | Wake wires decided by the owner, now that the VCU+ is chosen: they stay hard-wired, so the connector keeps 9 wires. The charge wake is a VCU+ high-side output that a plugin holds on while the VCU+ is awake (FR-26, 7.2). The 7.2 note records why wake over CAN and a single VCU+ wake wire weren't taken. |
| 0.8 | 2026-11-18 | Harness connector chosen by the owner (NFR-5): a vertical 12-pin Amphenol ATM pair, header ATM15-12PA-BM01 on the board, plug ATM06-12SA or TE Deutsch DTM06-12SA on the harness. |
| 0.9 | 2026-11-18 | ESP32 module chosen by the owner (section 3): the ESP32-WROOM-32E-H4, rated −40 to 105 °C, soldered onto the board, in DigiKey's own stock (1965-ESP32-WROOM-32E-H4CT-ND). It has the same chip as the bench board. The ESP32-S3-WROOM-1-H4, picked first, can't be bought. The service port needs a USB-to-serial chip. |
| 0.10 | 2026-11-18 | Processor changed by the owner (section 3): the bare ESP32-S3 chip, rated −40 to 105 °C, soldered onto the board (DigiKey 1965-ESP32-S3-ND, in stock), replaces v0.9's ESP32-WROOM-32E-H4. The S3 has USB built in, so the USB-to-serial chip is no longer needed. The board adds an SPI flash chip and a 40 MHz crystal, each rated for at least 105 °C (proposed). |
| 0.11 | 2026-11-18 | Processor changed by the owner after the MCU review (section 3): the TI MSPM0G3519-Q1 in a 48-pin LQFP (DigiKey M0G3519QPTRQ1, in stock), AEC-Q100 Grade 1, replaces v0.10's bare ESP32-S3, under the owner's new rule that the processor must be AEC-Q100 qualified. The chip has no USB, so the service port goes back to a USB-to-serial bridge (Microchip MCP2200T-E/SS, powered from the cable), accepted by the owner. The external SPI flash goes; the 40 MHz crystal stays, now as the CAN clock. Names the CAN transceiver (TCAN1042HGVDRQ1) and the board-regulator candidates (TPS7A1633-Q1 or LMR36503-Q1) in place of the bench TJA1050 and R-78E. NFR-2 widened to −40 to +105 °C. Firmware line rewritten: no PlatformIO or Arduino for the chip; the toolchain is open as OQ-22. FR-33, 7.2 and M1 no longer name the ESP32; M2 names the new chip. The review and its notes are filed as `MCU-Selection.md` and `MCU-Selection-Notes/`. |
| 0.12 | 2026-11-23 | The owner keeps two processor candidates (section 3): the Renesas RL78/F24, set aside in v0.11, is back and is the owner's most likely pick, and the TI MSPM0G3519-Q1 stays as the other. The final pick is OQ-24, gated on finding the RL78/F24 in small quantities. Adds OQ-23, the owner's wish for one PCB that takes either chip. The section 3 diagram names both chips; the firmware line covers the RL78/F24 and keeps the gauge logic apart from each chip's drivers; the 64-pin TI fallback's second CAN-FD controller is noted; OQ-22 applies only if the TI chip is chosen; M2 names the chosen processor. This revision and v0.11 were brought onto the `buick-dash-brain-motors` branch from an uncommitted copy of the repository. |
| 0.13 | 2026-11-24 | Adds NFR-9: the owner's IPC Class 3 build class, for the board, its assembly and the harness crimps. |
| 0.14 | 2026-11-24 | Processor chosen by the owner (OQ-24): the TI MSPM0G3519-Q1 in the 48-pin LQFP, M0G3519QPTRQ1; the Renesas RL78/F24 is set aside, and OQ-23 (one board for either chip) closes. Both move to the new section 9.6. Section 3: the diagram names the one chip; the transceiver's VCC needs 5 V (SLLSES9D); "Board regulator" becomes "Board power", with an always-on 3.3 V LDO and a switched 5 V buck for the X27s and the transceiver, and the reason the X27s don't run from 12 V; a new "Gauge drivers" line has two DRV8908-Q1 instead of four; the firmware line drops the RL78/F24. OQ-22 now applies; M2 names the chip. |
| 0.15 | 2026-11-26 | Processor changed by the owner (OQ-24 reopened and answered, new section 9.7): the Renesas RL78/F15 in the 48-pin LFQFP, R5F113GKCLFB#15 (DigiKey 559-R5F113GKCLFB#15-ND, AEC-Q100, in stock) replaces the TI MSPM0G3519-Q1, which is set aside. Section 3: the diagram names the RL78/F15; the processor line gives DigiKey's listing and six datasheet checks still to make; the 40 MHz crystal, the TI fallback and the SWD header go (the crystal is re-chosen after check (a)); debugging uses the E2 emulator Lite; the USB bridge's regulator follows the processor's logic voltage; the 3.3 V rail and the sleep budget are marked for re-checking; the firmware line names Renesas' toolchain. OQ-22 moves to the RL78/F15. Adds OQ-25, whether the processor runs from 3.3 V or 5 V. M2 names the chip. |
| 0.16 | 2026-11-26 | The owner's new sourcing rule: every part is Renesas where Renesas makes one, from DigiKey (section 3). Processor changed by the owner (OQ-24 reopened and answered again, new section 9.8): the Renesas RL78/D1A in the 80-pin LFQFP, R5F10DMJCLFB#12, drives the four X27s from its own stepper outputs, so it replaces both v0.15's RL78/F15 and v0.14's two TI DRV8908-Q1, which are set aside. OQ-25 answered: the processor and its motor outputs run from one 5 V rail, so the 3.3 V rail and the TPS7A1633-Q1 go. Board power is now a Renesas ISL78201 buck and a Renesas ISL78301 LDO, with how they share the rail open as new OQ-26. Adds a Renesas reverse-polarity MOSFET (NP36P04SDG-E1-AY), an 8 MHz crystal (ECS-80-12-30Q-DS-TR), and a parts-by-maker table at the end of section 3. The CAN transceiver, the USB bridge (kept by the owner), the USB ESD diode and the speed-pulse MOSFET stay with their makers, because Renesas has no current part for them. The USB bridge runs from the cable's 5 V without a regulator. OQ-22 moves to the RL78/D1A and notes the ARM64 check. M2 names the chip; NFR-9 names the new packages. |
| 0.17 | 2026-11-26 | OQ-26 answered by the owner (new section 9.9): the ISL78201 buck alone makes the 5 V rail and runs all the time, dropping into PFM at light load, and the processor sleeps on it in a stop mode. The ISL78301 LDO is set aside and leaves the parts-by-maker table. The buck's enable no longer gets a logic-level drive: how it is held on, and how PFM is selected, are open. The sleep current still has to be added up against FR-29. |
