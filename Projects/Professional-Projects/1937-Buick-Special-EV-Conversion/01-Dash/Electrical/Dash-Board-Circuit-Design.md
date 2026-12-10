# 01-Dash: Dash board circuit design

| | |
|---|---|
| Status | **Draft v0.13** (2026-12-10). The basis for the Altium schematic, `AZR-E02-261210-001`. v0.2 (2026-12-02) settled the hardware-manual checks; v0.3 added the turn-signal arrows and the clicker (5.7); v0.4 records the owner's decisions on section 8 (2026-12-03); v0.5 records the green turn arrows and their position (owner, 2026-12-03); v0.6 records three panel lamps and that the gear selector's electronics stay off this board (owner, 2026-12-04); v0.7 picks the buck's low-side MOSFET and inductor (5.2); v0.8 adds the board-temperature thermistor and the humidity sensor (5.9, owner, 2026-12-04) and moves the buck's MODE drive from P30 to P32; the same day the owner accepted TI's humidity sensor in place of a Renesas one; v0.9 picks the parts of sheet 1, power in (5.1), and names the 12 V nets and J1's nets (section 6); v0.10 picks the parts of sheet 2, the buck (5.2), corrects its compensation resistor R3 from 20 kΩ to 2.0 kΩ and adds a fifth output capacitor, so the power circuit, sheets 1 and 2, is drafted in full; v0.11 picks the parts of sheet 3, the processor (5.3), and takes the E2 header J3's pin numbering from Renesas R20UT1994; v0.12 picks the parts of sheet 5, CAN (5.5): TI's ESD2CAN24DBZRQ1 ESD diode, a footprint for TDK's ACT45B choke with 0 Ω straps fitted in its place, the split termination's parts (not fitted, in 1206 for bus faults), and a 10 kΩ pull-up on the transceiver's STB; v0.13 (2026-12-10) replaces the nine-sheet plan with four A3 sheets (section 3) and refers to circuits by their section number: the sheet numbers quoted above for v0.9 to v0.12 were the old plan's, equal to the section numbers (sheet 1 is 5.1, sheet 5 is 5.5) |
| Scope | The circuit of the dash board behind the faceplate: power, processor, the four gauge motors, CAN, inputs, outputs, USB service port, board sensors and harness connector |
| Requirements | [`../Docs/PRD.md`](../Docs/PRD.md) v0.42. Requirement numbers (FR-n, NFR-n) are the PRD's |

**Decided** means agreed with the owner (it comes from the PRD). **Proposed** means it's my default until the owner reviews it. Everything in this draft that the PRD doesn't already settle is proposed. **To check** marks a fact still to confirm in a document or on the bench before layout.

Documents read for this draft (2026-12-02):
- Renesas RL78/D1A datasheet R01DS0463EJ0120, Rev. 1.20 (the Library excerpt)
- Renesas RL78/D1A User's Manual: Hardware R01UH0317EJ0120, Rev. 1.20 (in the Library since 2026-12-02; "the manual" below)
- Renesas ISL78201 datasheet FN8615, Rev. 2.00
- TI TCAN1042-Q1 datasheet SLLSES9D
- Microchip MCP2200 datasheet DS20002228E
- Juken X27 specification SP-X27-e-C

Read for v0.8 (2026-12-04): Vishay NTCS0603E3 datasheet 29056 and TI HDC302x-Q1 datasheet SNAS817E (5.9).

Read for v0.9 (2026-12-04): Bourns SMBJ-Q datasheet REV. 10/20 and TI BZX84Cx-Q1 datasheet SLVSI70D (5.1).

Read for v0.10 (2026-12-04): FN8615 pages 19 to 21 again, for the compensation equations and the PFM notes (5.2), and the Dynam VCU+ Quick Start Guide's CAN wiring notes (section 10).

Read for v0.11 (2026-12-05): Renesas R20UT1994 Rev. 9.50, the E2 Lite's notes on connecting RL78 parts, sections 2.2 to 2.5; Rohm's CSL0901VT1(C) datasheet, Rev. 007; and the manual's chapter 27, the regulator (5.3).

Read for v0.12 (2026-12-05): TI TCAN1042-Q1 datasheet SLLSES9D again, now filed, for its supply, STB and fault-current figures and the package addendum; TI ESD2CANxx24-Q1 datasheet SLVSFW5D; TDK's ACT45B choke datasheet (April 2025); and Vishay's D/CRCW e3 resistor datasheet 20035 for its derating (5.5).

## 1. Block diagram

```
 harness connector J1 (Amphenol ATM15-12PA-BM01, 12 pins)
   │
   ├─ 12 V permanent ─ TVS ─ reverse-polarity P-FET ─ V12P ─ π filter ─ V12F ─ ISL78201 buck ─ +5V (always on)
   │                                                  └─ divider ─ ANI2 (12 V check, FR-35)
   ├─ ignition ──────┐
   ├─ charge wake ───┤ 4 × 12 V input stages (inverting, pre-biased NPN) ─ INTP pins (wake, FR-26)
   ├─ high beam ─────┤
   ├─ panel light ───┘── also feeds the panel LED strings directly (FR-32)
   ├─ left turn ──── diode, TVS ─ left arrow LED (J5) ─ 20 mA regulator ─ GND (FR-37, no MCU)
   ├─ right turn ─── the same, right arrow LED (J6)
   │    both turn lines, each through a diode ─ clicker relay coil ─ GND (FR-38, no MCU)
   ├─ CAN H/L ── ESD ─ termination (not fitted) ─ choke (0 Ω straps) ─ TCAN1042HGV-Q1 ─ CTxD0/CRxD0
   └─ speed pulse ◄── 2V7002 open drain, pulled up from ignition (FR-33)

 +5V ── RL78/D1A R5F10DMJCLFB#12 (VDD = SMVDD0 = SMVDD1 = AVREFP)
          ├─ SM1x–SM4x ── 4 × Juken X27.569: Charge, Motor °C, Battery °C, Gear
          ├─ TO25 ── 2V7002 ── BRIGHT LIGHTS LED (in the speedometer head, J4)
          ├─ P32  ── 2V7002 ── buck MODE (forced PWM awake, PFM asleep)
          ├─ P66 ── 4.7 kΩ ── ANI4 ── NTC thermistor: board temperature, next to the MCU
          ├─ SCL11/SDA11 (P30/P31) ── HDC3021-Q1: cluster air humidity and temperature (I2C)
          ├─ LTxD0/LRxD0 ── MCP2200 USB-to-serial (powered from the cable) ── USB-C J2
          └─ TOOL0, RESET ── E2 emulator Lite header J3
```

## 2. The PRD's pre-schematic checks (section 3, items a–e)

| Check | Result |
|---|---|
| (a) aFCAN clock from the crystal | **Settled; doesn't change the schematic.** PCKSEL.CANMCK0 feeds the aFCAN either fMAIN or fMP, the PLL clock (manual, Figure 14-25). The firmware selects the X1 crystal as fMAIN (or as the PLL's source), so the crystal times CAN. 8 MHz divides to 500 kbit/s at 16 time quanta, and 24 MHz from the PLL (8 MHz × 3) divides by 3 to the same. The manual's 1 Mbit/s maximum needs a CAN clock of at least 8 MHz (Table 14-1) |
| (b) Motor-output drop at about 22 mA | **The 5 V rail stays.** For SMVDD from 4.0 to 5.5 V the stepper pins give VOH ≥ SMVDD − 0.5 V at −32 mA and VOL ≤ 0.5 V at 32 mA, up to 105 °C (datasheet §4.4.3). That is at most about 16 Ω per side. An X27 coil (about 260 Ω) then sees about 4.5 V of a 5.0 V rail, about 9 % less than an ideal 5 V source. Juken's own sheet assumes direct drive from a microcontroller "supplying 20 mA output current at Vdd of 5 volts" (SP-X27-e-C). The per-group limit is 96 mA at 105 °C at ≤ 70 % duty (§4.4.3), against at most 44 mA per motor. Confirm on the bench: no missed steps with the real needles, hot and cold |
| (c) Stop current and wake | **FR-29 is met on paper:** about 0.23 mA typical and 0.47 mA worst (section 9). STOP mode is 0.4 µA typical and 120 µA maximum (§4.2.1, IDD3). Each wake input has its own INTP pin (section 4) |
| (d) Pin assignment | **Done:** section 4. The 80-pin part has **no plain UART0**: the datasheet lists RxD0/TxD0 as "–" for 80 pins (§2.1.6), and the manual has UART0 on 128-pin parts only (Figure 4-75). So the USB bridge uses LIN-UART0 in UART mode. Each peripheral has its own pin-select bit (manual, Figures 4-75 and 4-76): STSEL1.SCAN0 = 1 moves aFCAN0 to P00/P01, and STSEL0.SUARTF0 = 0 keeps UARTF0 on P71/P70, so both pin choices hold together |
| (e) Homing against the stop | **No hardware needed.** Zero-point detection uses each motor's SMk4 pin, the cosine − output, set as an input while it measures (manual §15.1.3 and Table 15-1). Homing by zero-point detection or by a fixed overdrive is a firmware choice |

## 3. Schematic sheets

Four A3 sheets under one number, `AZR-E02-261210-001` (v0.13). The nine-sheet plan of v0.12 and
earlier gave each circuit its own sheet; the circuits keep those numbers as sections 5.1 to 5.9.
Flat design: nets cross sheets by port or net label, named as in section 6. With about 135 parts,
four sheets keep each one readable without crowding.

| Sheet | Title | Circuits (section 5) |
|---|---|---|
| 1 | Power and Harness Connector | J1 whole (section 6); power in: TVS, reverse-polarity FET, π filter, 12 V divider (5.1); the buck, ISL78201 and its parts, MODE control (5.2) |
| 2 | Processor, CAN and Gauges | RL78/D1A, decoupling, crystal, reset, E2 header, status LED (5.3); 4 × X27.569 (5.4); TCAN1042HGV-Q1, ESD, choke footprint with 0 Ω straps, termination options (5.5) |
| 3 | Inputs and Outputs | 4 × 12 V input stage (5.6); speed pulse, BRIGHT LIGHTS LED, panel LEDs, turn arrows, clicker (5.7) |
| 4 | USB Service Port and Sensors | USB-C, ESD, MCP2200, VBUS sense (5.8); board-temperature thermistor, humidity and air-temperature sensor (5.9) |

The Altium project is `1937-Buick-Instrument-Cluster/`, beside this document. Its sheet files
carry the project name and the sheet's subject (`1937-Buick-Instrument-Cluster-Power.SchDoc`,
`-Processor`, `-IO`, `-Service`); the number is in each sheet's `DocumentNumber` parameter and
printed on every sheet, with `SHEET n OF 4` and `REV A`.

A four-layer board (signal, ground, power, signal) with one unbroken ground plane is proposed, for EMC and for the buck's thermal pad (FN8615 asks for 20 or more vias in it). The one exception is a small cut-out in the planes under the humidity sensor, which TI asks for (5.9).

## 4. Processor pin map (R5F10DMJCLFB, 80-pin LFQFP)

Pin numbers are from the datasheet's 80-pin diagram (§1.4.6). Every port pin on this package runs from VDD/EVDD, except P80–P87 and P90–P97, which run from SMVDD0 and SMVDD1 (§2.1, Table 2-1). Every supply is the one 5 V rail.

| Pin | Port / function | Net | Notes |
|---|---|---|---|
| 1–3 | P27–P25 / ANI7–ANI5 | spare | Test points. Digital, since ADPC = 05H makes only ANI0–ANI4 analog (manual Figure 11-15) |
| 4 | P24 / ANI4 | TEMP_SENSE | Board-temperature thermistor (5.9) |
| 5 | P23 / ANI3 | VBUS_SENSE | USB cable present (5.8) |
| 6 | P22 / ANI2 | V12_SENSE | 12 V check (FR-35 (4)) |
| 7 | P21 / AVREFM | GND | Renesas recommends the AVREFP and AVREFM pins as the A/D reference (§4.7.1) |
| 8 | P20 / AVREFP | AVREFP | From +5V through 10 Ω, with 1 µF and 0.1 µF |
| 9 | P40 / TOOL0 | TOOL0 | E2 header. Pull-up to +5V |
| 10 | P71 / LTxD0 (also TOOLTxD) | UART_TX | To the MCP2200 RX |
| 11 | P70 / LRxD0 (also TOOLRxD) | UART_RX | From the MCP2200 TX. Schmitt1 input, VIH = 0.65 EVDD (§4.4.1) |
| 12 | RESET | RESET_N | 10 kΩ pull-up; E2 header |
| 13, 14 | P124 / XT2, P123 / XT1 | unused | No sub-clock. Each pin to VSS through its own 10 kΩ (manual Table 2-7: to VDD or VSS through a resistor) |
| 15 | P137 / INTP5 | spare | Input only. To VSS through 10 kΩ (Table 2-7) |
| 16, 17 | X2, X1 | XTAL | 8 MHz crystal (5.3) |
| 18 | REGC | REGC | 0.68 µF to VSS (0.47 to 1.0 µF allowed, §4.9) |
| 19 | VSS / EVSS | GND | |
| 20 | VDD / EVDD | +5V | |
| 21 | P60 / INTP1 | HIBEAM_N | Input stage; wake, for the BRIGHT LIGHTS lamp with the key off (FR-25, FR-26) |
| 22 | P61 / INTP3 | CHGWAKE_N | Input stage; wake (FR-26) |
| 23 | P65 / TO25 | LAMP_PWM | BRIGHT LIGHTS driver (5.7) |
| 24 | P66 | TEMP_FEED | Powers the thermistor divider only while it's read (5.9) |
| 25, 26 | P10, P11 | spare | P10 is INTP4, P11 is INTPLR1 |
| 27 | P12 / INTP2 | PANEL_N | Panel-lighting sense (5.6) |
| 28 | P17 / INTP0 | IGN_N | Input stage; wake (FR-26) |
| 34 | P16 / TO16 | SPEED_OUT | Speed-pulse driver (5.7, FR-33) |
| 39 | P03 | STATUS_LED | Bring-up LED on the back of the board |
| 40 | P02 | CAN_STB | TCAN1042 STB |
| 41 | P01 / CRxD0 | CAN_RXD | Schmitt1 input available |
| 42 | P00 / CTxD0 | CAN_TXD | CAN pins on P00/P01, so P70/P71 stay free for the UART |
| 48 | P32 | BUCK_PWM | Gate of the MODE FET (5.2). Moved from P30 in v0.8, to free the I2C pins |
| 49 | P31 / SDA11 | I2C_SDA | Humidity sensor (5.9). N-ch open drain (POM) |
| 50 | P30 / SCL11 | I2C_SCL | Humidity sensor (5.9). N-ch open drain (POM) |
| 61–64 | P97–P94 / SM44–SM41 (ZPD44 on 61) | M4 | Gear gauge |
| 65, 66 | SMVSS1, SMVDD1 | GND, +5V | Motors 3 and 4 |
| 67–70 | P93–P90 / SM34–SM31 (ZPD34 on 67) | M3 | Battery °C |
| 71–74 | P87–P84 / SM24–SM21 (ZPD24 on 71) | M2 | Motor °C |
| 75, 76 | SMVSS0, SMVDD0 | GND, +5V | Motors 1 and 2 |
| 77–80 | P83–P80 / SM14–SM11 (ZPD14 on 77) | M1 | Charge |
| 29–33, 35–38, 43–47, 51–56 | other ports | spare | Brought to test points where layout allows. Firmware sets them as outputs, which Table 2-7 allows to be left open |
| 57–60 | COM3–COM0 | unused | LCD common outputs. Leave open (Table 2-7) |

Which gauge sits on which motor channel is for layout: the channels are interchangeable.

Ports sit as inputs after any reset and in flash-programming mode (manual §29.3.3). So every driver FET in section 5 has a gate pull-down and stays off until the firmware drives it. The TCAN1042's STB pull-up and the buck's MODE also default safely, to standby and PFM.

## 5. Circuits

### 5.1 Power in (sheet 1)

**Nets (proposed, v0.9):** `V12_IN` runs from J1 pin 1 to the reverse-polarity FET; `V12P` is after the FET; `V12F` is after the π filter and feeds the buck (5.2); `V12_SENSE` goes to ANI2 (5.3). J1 goes whole on this sheet, with every pin labelled by its net (section 6), so the connector is drawn in one place.

**Passives (proposed):** resistors are Panasonic ERJ-3EKF, 0603, 1 %, thick film, AEC-Q200 (the 100 kΩ, ERJ-3EKF1003V, showed about 1.58 million at DigiKey, regional search snippet, 2026-12-04). Ceramic capacitors are Murata GCM, its automotive line.

| Part | Value / part | Notes |
|---|---|---|
| Harness connector J1 | Amphenol ATM15-12PA-BM01 (decided), footprint from Amphenol's drawing | Pin 1 is `V12_IN`, pin 2 is `GND`; the other pins reach their sheets by net name (section 6). DigiKey 889-3336-ND (PRD NFR-5) |
| TVS at J1 | **Bourns SMBJ24CA-Q** (proposed), `V12_IN` to `GND`: 600 W, **bidirectional**, AEC-Q101, VRWM 24 V, VBR 26.7–29.5 V, clamps at 38.9 V at 15.5 A (10/1000 µs), leakage ≤ 1 µA at 24 V, TJ −55 to +150 °C, DO-214AA (SMB) (Bourns SMBJ-Q datasheet, REV. 10/20). DigiKey about 9,500 (regional search snippets, 2026-12-04) | Bidirectional, so it also clamps negative pulses before they reach the P-FET. Its 38.9 V clamp is inside the ISL78201's 40 V operating limit (FN8615, VIN pins). It doesn't conduct on a −14 V reverse battery or a 24 V jump start. `-Q` is the 13-inch (330 mm) reel, `-QH` the 7-inch (178 mm) |
| Reverse-polarity FET | Renesas NP36P04SDG-E1-AY (decided in the PRD, −40 V), TO-252 (DPAK) | Drain to `V12_IN`, source to `V12P`, so the body diode conducts at power-up and blocks a reverse battery |
| Gate resistor | 100 kΩ, ERJ-3EKF1003V, gate to `GND` | |
| Gate clamp | **TI BZX84C15VDBZRQ1** (proposed), cathode to source (`V12P`), anode to gate: 15 V ±5 % (14.25–15.75 V at 5 mA), AEC-Q101, −55 to +150 °C, SOT-23, pin 1 anode, pin 2 not connected, pin 3 cathode (TI SLVSI70D). DigiKey stock unclear: regional snippets show 0 to about 2,990 (2026-12-04, to check). Diodes' BZX84C15Q-7-F (AEC-Q101, datasheet not read) is the fallback | Keeps VGS inside ±20 V during transients. Leakage is at most 0.03 µA at 10.5 V. The datasheet gives no figure between there and 14.25 V, so at 14.4 V a part at the low end of its tolerance could pass a few µA through the 100 kΩ (inside section 9's 5 µA); at 16 V, up to about 18 µA |
| π filter inductor | **Bourns SRP4020TA-2R2M** (proposed), `V12P` to `V12F`: 2.2 µH, shielded, AEC-Q200, Irms 4.0 A, Isat 6.0 A, DCR 61 mΩ maximum, the same 4020 footprint as the buck inductor (SRP4020TA datasheet, REV. 07/20). DigiKey about 14,000 to 43,000 (search snippets, to check) | For conducted EMI at 500 kHz. Fitted from the start (proposed). With the bulk capacitor on `V12F` the filter's corner is about 15 kHz, and its output impedance peaks at about 1.5 Ω at most, far below the buck's input impedance (about 50 Ω at 9 V and full load), so the filter can't make the buck unstable (calculated) |
| π filter capacitors | 4 × 4.7 µF 50 V X7R 1210, **Murata GCM32ER71H475KA55L** (proposed; AEC-Q200, −55 to +125 °C): two on `V12P`, before the inductor, and two on `V12F`, after it. DigiKey about 110,000 (aggregator snippet, to check) | |
| Bulk | 47 µF 50 V hybrid polymer, **Panasonic EEH-ZC1H470P** (proposed), on `V12F`: AEC-Q200, −55 to +125 °C, 4,000 h at 125 °C, 30 mΩ ESR, 1.25 A ripple at 100 kHz, case F, 8 × 10.2 mm. DigiKey about 680 to 960 (regional snippets, to check) | FN8615 says an aluminium capacitor is normally needed for a stable input and for EMC. At the buck's input it also damps the π filter. DigiKey also lists an EEH-ZC1H470V, 10.8 mm tall: whether that's Panasonic's vibration-proof version, which would suit a car, is to check |
| 12 V divider | 330 kΩ over 47 kΩ, 1 %, ERJ-3EKF3303V and ERJ-3EKF4702V, from `V12P` to `V12_SENSE` (ANI2), with 100 nF 50 V X7R 0603, Murata GCM188R71H104KA57D (to check stock), at the pin | Ratio 0.1247: 16 V gives 2.0 V; full scale is 40.1 V; 39 mV of 12 V per count; 38 µA drawn at 14.4 V. The 13.0 V threshold (FR-35) reads as count 332. Accuracy is about ±0.4 V worst case: ±1 % buck, two 1 % resistors, and the A/D's ±3.5 LSB total error (§4.7.1) |

### 5.2 Buck: +5V, always on (sheet 1)

Renesas ISL78201AVEZ-T7A (decided in the PRD), synchronous buck at 500 kHz. Renesas' own design example in FN8615 is at our operating point: 12 V in, 5 V out, 500 kHz, L = 10 µH, about 60 µF of ceramic output capacitance, R1 = 105 kΩ, RBIAS = 20 kΩ. So its values are the starting point, except R3 (FB and COMP row, v0.10).

**Parts (proposed, v0.10):** resistors are Panasonic ERJ-3EKF, 0603, 1 %, AEC-Q200, as in 5.1. Capacitors are Murata GCM or KEMET's AUTO range, both automotive lines (AEC-Q200); the compensation capacitors are C0G, so their value doesn't move with voltage or temperature. DigiKey stock is from search snippets (2026-12-04), to read when ordering.

| Pin | Connection | Why |
|---|---|---|
| PGND (1) | Power ground: the low-side FET's source, the input and output capacitors' grounds | FN8615 pin description |
| SGND (5) | Quiet ground for FS, SS, the FB divider, ILIMIT, EXT_BOOST and VCC's capacitor; joined to PGND at the thermal pad | "The return path for the control and monitor portions of the IC" (FN8615) |
| VIN (3, 4) | `V12F`, after the π filter (5.1); 1 µF 50 V X7R 0805, Murata GCM21BR71H105KA03L (DigiKey about 166,000), and 0.1 µF 50 V X7R 0603, Murata GCM188R71H104KA57D, at the pins | FN8615 |
| EN (8) | 100 kΩ, ERJ-3EKF1003V, to VCC | Enabled high or floating, range 0 to 5.5 V; never tie it to 12 V |
| FS (9) | SGND | Tied to GND, VCC or left open, it runs at 500 kHz. The minimum on-time (225 ns maximum) rules out 2.2 MHz at 16 V |
| SS (10) | 10 nF 50 V X7R 0603, KEMET C0603C103K5RACAUTO, to SGND | About 1.5 ms (EQ. 1: CSS in nF = 6.5 × tSS in ms). The rail then rises at about 3.3 V/ms, well under the RL78's 50 V/ms limit (§4.1) |
| FB (11), COMP (12) | Upper (R1) 105 kΩ, ERJ-3EKF1053V, from +5V; lower (RBIAS) 20.0 kΩ, ERJ-3EKF2002V, to SGND: VOUT = 0.8 V × (1 + 105/20) = **5.00 V**. Type III: **R3 2.00 kΩ**, ERJ-3EKF2001V, in series with C3 470 pF C0G, KEMET C0603C471J5GACAUTO (DigiKey 399-6892-1-ND, about 23,000 to 62,000), across the upper resistor; R2 15.0 kΩ, ERJ-3EKF1502V, in series with C1 150 pF C0G, KEMET C0603C151J5GACAUTO, from COMP to FB. FB filter, in series from FB to SGND: 1.00 kΩ, ERJ-3EKF1001V, and 470 pF C0G, C0603C471J5GACAUTO | **R3 is 2.0 kΩ, not the 20 kΩ of v0.9 and earlier.** FN8615's example text says "R3 to be 20k", but its own equations give 1.95 kΩ (EQ. 34: R3 = R1 / (0.73 RoCofSW − 1) with Ro = 2.5 Ω, Co = 60 µF), and only that value puts the pole 1/(2πR3C3) at 169 kHz, the 0.35 to 0.5 × fSW the datasheet asks for. With 20 kΩ the pole sits at 17 kHz, below crossover, and the phase margin is about 33°, short of the 45° target. C1 = 179 pF and R2 = 12.7 kΩ from EQ. 35–36 match the example's 150 pF (plus about 30 pF inside the IC) and 15 kΩ. **Checked at our load (calculated, v0.10):** with the datasheet's small-signal model (EQ. 20–29, Rt = 0.20 V/A), crossover is about 39 kHz, phase margin 78° and gain margin 12.6 dB at 0.28 A with 60 µF; 0.01 A and 2 A give the same within 4 kHz, because in peak current mode the loop above the output pole doesn't depend on the load. Across 50 to 110 µF of effective output capacitance the margins stay 75–80° and 10.8–18.7 dB, against FN8615's targets of 45° and 10 dB. Renesas' ISL78200 iSim model or a bench loop measurement can confirm. With PFM, no capacitor goes straight from COMP to FB, and an FB filter of 499 Ω–1 kΩ with 470 pF is recommended (FN8615) |
| ILIMIT (13) | 196 kΩ, ERJ-3EKF1963V, to SGND | About 1.5 A peak limit (EQ. 14), so the inductor can be small. The default 3.6 A needs a much larger inductor |
| MODE (14) | Drain of an onsemi 2V7002LT1G (AEC-Q101, SOT-23; DigiKey about 27,000 to 77,000); source to GND; gate from P32 (`BUCK_PWM`) through 100 Ω, ERJ-3EKF1000V, with a 100 kΩ gate pull-down, ERJ-3EKF1003V | Low means forced PWM; floating means PFM. Awake, the MCU turns the FET on for quiet, fixed-frequency PWM. Asleep or in reset it's off, so PFM, which FR-29 needs: forced PWM alone draws 1.3 mA. The FET keeps the 5 V MCU pin off MODE, which is rated only to VCC + 0.3 V. **Whether MODE is read while running isn't stated in FN8615** (EXT_BOOST is the pin it says latches). If it were read only at start-up, MODE would be floating then, with the MCU in reset, so the buck would stay in PFM: it still works, with a varying frequency and a little more ripple at light load. To confirm on the bench |
| PGOOD (15) | 100 kΩ, ERJ-3EKF1003V, to VCC; test point | Open drain |
| EXT_BOOST (18) | SGND | Below 200 mV at power-up latches buck mode |
| SYNC (19) | Open (no-connect marker on the schematic) | |
| AUXVCC (7) | +5V | Cuts the no-load input current from 300 µA to 180 µA (12 V in, 5 V out) |
| VCC (6) | 4.7 µF 16 V X7R 0805, Murata GCM21BR71C475KA73L (DigiKey about 84,000), to SGND | The minimum FN8615 gives |
| BOOT (2) – PHASE (16, 17) | 1 µF 25 V X7R 0603, Murata GCM188R71E105KA64D | FN8615 recommends 1 µF |
| LGATE (20) | Low-side N-MOSFET Diodes DMTH6016LFDFWQ-7R (proposed): drain to PHASE, source to PGND, gate to LGATE, with 5.1 kΩ, ERJ-3EKF5101V, LGATE to GND | Needs ≥ 60 V, fully on at the gate drive, Qg ≤ 10 nC, AEC-Q101. LGATE swings to VCC, 4.2 to 4.8 V (FN8615), and the part is specified at 4.5 V: 27.5 mΩ maximum, 7.5 nC. 60 V, AEC-Q101, 175 °C junction, U-DFN2020-6 with plated sides for solder inspection (DS40959). `-7R` is the tape orientation DigiKey stocks; `-7` is the same part. Renesas' logic-level 60 V automotive MOSFET, the NP16N06YLL, is obsolete |
| Inductor | Bourns SRP4020TA-100M (proposed), PHASE to +5V: 10 µH shielded, AEC-Q200 | Needs Isat ≥ 2 A and Irms ≥ 1 A: it has 2.3 A (20 % drop) and 1.8 A, 243 mΩ maximum, −55 to +150 °C with its own heating, 4.45 × 4.06 × 1.8 mm (2.0 maximum) (Bourns SRP4020TA, REV. 07/20). About 20 mW lost in its winding at 0.28 A. Stocked by DigiKey, which the owner requires (2026-12-04). Ripple 0.58 A peak to peak at 12 V and 0.69 A at 16 V. Peak about 0.65 A at 0.3 A load |
| Output | 5 × 22 µF 16 V X7R 1210, Murata GCM32ER71C226KE19L (proposed; AEC-Q200, DigiKey 490-5242-1-ND; regional snippets range from 0 to about 145,000), +5V to PGND | Five rather than four (v0.10): a 16 V X7R part loses part of its value at 5 V of DC bias, and with that loss (taken as 40 %), the −10 % tolerance and X7R's ±15 % over temperature all at once, 110 µF nominal falls to about 50 µF, where the loop still has 75° of phase margin and 10.8 dB of gain margin (calculated, as in the FB and COMP row). Murata's datasheet has no DC-bias curve; read it in Murata's SimSurfing tool (to check). Output ripple about 2.4 mV at 60 µF and 0.58 A of inductor ripple (calculated) |
| PAD (21) | GND plane, ≥ 20 vias | FN8615 layout notes |

Load: at most about 280 mA (section 9), so the 2.5 A part runs cool. The minimum on-time still holds at a 40 V transient: 250 ns against the 225 ns maximum.

### 5.3 Processor (sheet 2)

The processor is Renesas R5F10DMJCLFB#12 (PRD), 80-pin LFQFP.

**Parts (proposed, v0.11):** the same families as 5.1 and 5.2. Resistors are Panasonic ERJ-3EKF, 0603, 1 %, AEC-Q200. Capacitors are Murata GCM X7R and KEMET's AUTO C0G, both AEC-Q200, plus one TDK CGA part, TDK's automotive line, where Murata has no X7R part (REGC row). DigiKey stock is from search snippets (2026-12-05), to read when ordering.

| Item | Value / part | Notes |
|---|---|---|
| VDD/EVDD (20) | 0.1 µF 50 V X7R 0603, GCM188R71H104KA57D, at the pin; 4.7 µF 16 V X7R 0805, GCM21BR71C475KA73L, nearby | Both already in 5.1 and 5.2 |
| SMVDD0 (76), SMVDD1 (66) | 0.1 µF, GCM188R71H104KA57D, at each pin; one 10 µF 16 V X7R 1206, **Murata GCM31CR71C106KA64L**, shared near the motors: AEC-Q200, −55 to +125 °C, DigiKey 490-4793-1-ND, about 304,000 (21-week factory lead time) | They must equal VDD (§4.1). A 16 V part loses less of its value at 5 V than a 10 V one |
| AVREFP (8) | 10.0 Ω, **ERJ-3EKF10R0V**, from +5V; 1 µF 25 V X7R 0603, GCM188R71E105KA64D (5.2), and 0.1 µF, GCM188R71H104KA57D, at the pin | AVREFP may sit down to VDD − 0.5 V (§4.7.1); 10 Ω drops about 1 mV at its 100 µA maximum. DigiKey stock of ERJ-3EKF10R0V differs by regional page, from about 65,000 to backorder; DigiKey names Vishay CRCW060310R0FKEA as a direct substitute |
| REGC (18) | 0.68 µF 16 V X7R ±10 % 0603, **TDK CGA3E1X7R1C684K080AC**: AEC-Q200, −55 to +125 °C, DigiKey 445-5673-1-ND, about 106,000 | Must stay within 0.47–1.0 µF (datasheet §4.9). Worst cases: 0.68 µF −10 % −15 % = 0.52 µF, and +10 % +15 % = 0.86 µF (calculated). REGC sits at only 1.8 or 2.1 V (manual Table 27-1), so the DC-bias loss is small. **Why TDK:** Murata's 0.68 µF 16 V automotive 0603, GCM188C71C684KA64D, is X7S (±22 % over temperature), which could fall to about 0.48 µF before any DC-bias loss, too close to 0.47 µF. No KEMET AUTO 0.68 µF 16 V X7R 0603 turned up at DigiKey |
| Crystal | ECS-80-12-30Q-DS-TR, 8 MHz, 12 pF load (PRD). Load capacitors 2 × 15 pF 50 V C0G ±5 % 0603, **KEMET C0603C150J5GACAUTO** (DigiKey 399-6859-2-ND is the reel; about 1,650 in stock in an aggregator's June 2026 snapshot) | 2 × (12 pF − about 4.5 pF stray) to start. Trim on the real board (PRD) |
| RESET (12) | 10.0 kΩ, **ERJ-3EKF1002V**, to +5V, no capacitor, to J3 pins 10 and 13 | This is Renesas' connection example for a board whose only reset is at power-up (R20UT1994 Rev. 9.50, Figure 2-11): the emulator's RESET_OUT (pins 10 and 13) goes straight to RESET, pulled up by 1 to 10 kΩ, and RESET_IN (pin 6) stays open. Renesas allows no capacitor, series resistor or filter on these lines (§2.5.1). Without a reset circuit the emulator can't be plugged into a running board ("hot plug-in"), so plug it in with the board off. There's no reset IC, so nothing fights the emulator's reset (manual §29.3.2 warns about that). Reset at power-up comes from the LVD in reset mode, option byte 000C1H, at 4.06 V rising and 3.98 V falling (manual Figure 28-2 and chapter 25; datasheet §4.7.4). The datasheet requires LVD reset or an external reset while the supply rises to 2.7 V. A 4 V threshold also keeps the motor pins inside the 4.0–5.5 V range their specs are given for |
| TOOL0 (9) | 1.00 kΩ, ERJ-3EKF1001V (5.2), to +5V, to J3 pin 5 | "Connect this pin … via an external 1 kΩ pull-up resistor" (manual §29.3.1). As a port, it must not see a low longer than 1 ms after reset. R20UT1994 §2.5.2: no capacitor, series resistor or filter on TOOL0; a single resistor, not one of a resistor array; and the track not alongside or across fast signals |
| Unused pins | XT2 (13), XT1 (14), P137 (15): 10.0 kΩ, ERJ-3EKF1002V, each to VSS | Section 4 (manual Table 2-7) |
| E2 header J3 | **3M N2514-6002-RB**: 14 pins, 2 × 7 at 2.54 mm, straight, through-hole, a four-wall shrouded header, so the cable goes in one way only. DigiKey MHC14K-ND, about 11,600 | Renesas recommends 3M's 2514-6002 (R20UT1994 Table 2-1); the 2514-6002UB is obsolete at DigiKey, and the N2514-6002-RB is the same 3M 2500-series straight 14-pin header. **Pins** (Table 2-2, "RL78 family MCUs in general", which includes the D1A): 2, 12 and 14 GND; 5 TOOL0; 8 VDD (+5V); 9 EMVDD (+5V: TOOL0's drive supply, which is EVDD); 10 and 13 both to RESET; 6 RESET_IN open (Figure 2-11); 1, 3, 4, 7 and 11 reserved, left open. The emulator checks it's connected through pins 2, 12 and 14, so all three go to GND. Tracks from J3 to the processor within 50 mm, joined to nothing else (§2.5). **The E2 Lite can supply only 3.3 V** (§2.5.4), so the board runs from its own 12 V while it's programmed and the E2 Lite's power output stays off. Renesas says not to use on-chip debug in mass-production units (manual §30.1), so production boards are only programmed |
| Status LED | P03 → 1.00 kΩ, ERJ-3EKF1001V → red LED, **Rohm CSL0901VT1C** → GND, on the back of the board | AEC-Q102, −40 to +110 °C, 0603 with a lens, 1.24 mm tall, 630 nm, VF 1.8–2.5 V at 20 mA (Rohm datasheet CSL0901VT1(C), Rev. 007). It takes about 3 mA: (5.0 V − about 2 V) ÷ 1 kΩ. The port limit is 5 mA per pin, and the LED's derating curve allows about 16 mA at 105 °C. Out of sight (NFR-3). **DigiKey stock is unclear** (0 on DigiKey's Canadian page, a 10-week lead time on its UK page; to check). Fallback: Rohm CSL0903UT1C, 620 nm, also AEC-Q102 and −40 to +110 °C (datasheet read). Rohm's well-stocked SML-D12V8WT86C is rated only to 100 °C, short of NFR-2's 105 °C |

**Processor parts list, 5.3 (proposed):**

| Qty | Part | Value | New in this circuit? |
|---|---|---|---|
| 1 | Renesas R5F10DMJCLFB#12 | RL78/D1A | PRD |
| 1 | ECS-80-12-30Q-DS-TR | 8 MHz crystal | PRD |
| 4 | Murata GCM188R71H104KA57D | 0.1 µF 50 V X7R 0603 | 5.1 and 5.2 |
| 1 | Murata GCM21BR71C475KA73L | 4.7 µF 16 V X7R 0805 | 5.2 |
| 1 | Murata GCM188R71E105KA64D | 1 µF 25 V X7R 0603 | 5.2 |
| 1 | Murata GCM31CR71C106KA64L | 10 µF 16 V X7R 1206 | new |
| 1 | TDK CGA3E1X7R1C684K080AC | 0.68 µF 16 V X7R 0603 | new |
| 2 | KEMET C0603C150J5GACAUTO | 15 pF 50 V C0G 0603 | new |
| 1 | Panasonic ERJ-3EKF10R0V | 10.0 Ω | new |
| 4 | Panasonic ERJ-3EKF1002V | 10.0 kΩ | new |
| 2 | Panasonic ERJ-3EKF1001V | 1.00 kΩ | 5.2 |
| 1 | Rohm CSL0901VT1C | red LED | new |
| 1 | 3M N2514-6002-RB | 14-pin header, J3 | new |

### 5.4 Gauges (sheet 2)

Four Juken X27.569 (decided). The X27's coil 1 is pin 1 (+) and pin 2 (−), coil 2 is pin 4 (+) and pin 3 (−) (SP-X27-e-C, Figure 7). Each motor wires straight to its four pins with no other parts:

| RL78 pin (manual Table 15-1) | X27 pin |
|---|---|
| SMk1, sine + | 1 (coil 1 +) |
| SMk2, sine − | 2 (coil 1 −) |
| SMk3, cosine + | 4 (coil 2 +) |
| SMk4, cosine − / ZPDk4 | 3 (coil 2 −) |

Coil 1 is the sine coil and coil 2 the cosine coil. Zero-point detection senses the cosine coil through SMk4 (manual §15.1.3), which this wiring gives it. Reversing a coil only reverses direction, which firmware can undo. The controller must be shut down before STOP mode (manual, MCNTC0 "Power save mode preparation"); that is firmware.

### 5.5 CAN (sheet 2)

TI TCAN1042HGVDRQ1 (PRD), SOIC-8, AEC-Q100 Grade 1. "H" is ±70 V bus fault protection; "V" adds the VIO pin (SLLSES9D). TI's package addendum (11 November 2026) lists the code as active, −55 to +125 °C, marked 1042V, 2,500 to a reel. DigiKey about 4,570 to 5,790 (regional search snippets, 2026-12-05).

**Nets (proposed, v0.12):** `CAN_TXD`, `CAN_RXD` and `CAN_STB` go to the processor (section 4). `CANH_XCVR` and `CANL_XCVR` run from the transceiver to the choke. `CANH` and `CANL` run from the choke out to J1 pins 7 and 8 (section 6). `CAN_SPLIT` is the termination's midpoint.

**Parts (proposed, v0.12):** the same families as 5.1 to 5.3, except Vishay for the termination resistors and TDK for its capacitor, where the usual makers' parts are short (termination row). DigiKey stock is from search snippets (2026-12-05), to read when ordering.

| Item | Connection / part | Notes |
|---|---|---|
| 1 TXD | `CAN_TXD`: P00 / CTxD0 (42) | No series resistor: TI shows one only as an option (SLLSES9D §12.1). The chip pulls TXD up to VIO, so it reads recessive while the port is an input |
| 2 GND | GND | |
| 3 VCC | +5V; 0.1 µF 50 V X7R 0603, GCM188R71H104KA57D, at the pin; 4.7 µF 16 V X7R 0805, GCM21BR71C475KA73L, nearby | TI's values (§11). It draws 40 mA typical and 70 mA maximum while dominant into a typical bus load, 1.5 to 2.5 mA recessive, and at most 5 µA in standby (§7.7) |
| 4 RXD | `CAN_RXD`: P01 / CRxD0 (41) | Driven to VIO, here 5 V |
| 5 VIO | +5V; 0.1 µF, GCM188R71H104KA57D, at the pin | 12 µA typical and 17 µA maximum in standby (§7.7) |
| 8 STB | `CAN_STB`: P02 (40); 10.0 kΩ, ERJ-3EKF1002V, to +5V | High is standby, low is normal (Table 9-3). **The pull-up is new in v0.12.** The chip's own pull-up is weak (at most 20 µA, IIL in §7.7), and TI says its internal pull-ups set a known state only when a pin floats, not against noise (§9.3.5, §9.3.7.1). With 10 kΩ the transceiver stays firmly in standby while the processor is in reset, being programmed or asleep. It draws 0.5 mA only while the board is awake and P02 holds STB low |
| 7 CANH, 6 CANL | `CANH_XCVR`, `CANL_XCVR` | To the choke |
| Choke | Footprint for **TDK ACT45B-510-2P-TL003**, **not fitted**: 51 µH, 200 mA, 50 V DC, DCR 1.0 Ω maximum, AEC-Q200, −40 to +150 °C, EIA 1812, 4.5 × 3.2 × 2.8 mm. The windings are pins 1 to 4 and 2 to 3, with no polarity. TDK's land pattern: four pads, 5.9 mm across the outside lengthwise with 3.2 mm between them, and 3.4 mm across the outside widthwise with 1.6 mm between them (TDK ACT45B datasheet, April 2025). DigiKey 445-3958-1-ND, about 60,000 to 82,000 | TDK's choke for automotive CAN. The TCAN1042-Q1 meets the CAN EMC standards SAE J2962-2 and IEC 62228-3 up to 500 kbit/s without a choke (SLLSES9D §1), so the board starts without one. If EMC testing asks for one, it goes on these pads; the 100 µH ACT45B-101-2P-TL003 fits them too |
| Straps | 2 × 0 Ω 0603, **Panasonic ERJ-3GEY0R00V**, **fitted**: one across each choke winding, `CANH_XCVR` to `CANH` and `CANL_XCVR` to `CANL` | The straps sit beside the choke's footprint. Either the straps or the choke is fitted, never both. AEC-Q200. DigiKey P0.0GCT-ND, about 0.9 to 3.1 million |
| Termination | 2 × 60.4 Ω 1 % 1206, **Vishay CRCW120660R4FKEA**, `CANH` to `CAN_SPLIT` and `CAN_SPLIT` to `CANL`; 4.7 nF 50 V X7R 0603, **TDK CGA3E2X7R1H472K080AA**, `CAN_SPLIT` to GND. **Not fitted** unless the dash ends up at one end of the bus (decided, section 8; the bus layout is still to check, section 10) | **Why 1206:** TI asks for the termination's power rating to cover bus faults (§9.3.6). If CANH shorts to the 14.4 V supply, a node driving dominant pulls up to 100 mA through CANL (IOS(SS_DOM), §7.7). That splits between the bus's two terminations, about 50 mA each, so about 0.15 W in each 60.4 Ω while dominant (calculated). A CRCW1206 is rated 0.25 W up to 70 °C, falling to zero at 155 °C, so about 0.15 W at 105 °C; an 0603 has 0.125 W at 70 °C (Vishay D/CRCW e3 datasheet 20035, 14 April 2026). In normal running each takes at most about 37 mW. **Why these makers:** DigiKey marks Panasonic's ERJ-8ENF60R4V not for new designs. Murata's GCM188R71H472KA37D showed 0 in stock and a 16-week lead time, and KEMET's C0603C472K5RACAUTO a 22-week lead time. DigiKey: the Vishay resistor is 541-60.4FCT-ND, about 46,800; the TDK capacitor about 82,000 to 159,000 (aggregator snippets) |
| ESD diode | **TI ESD2CAN24DBZRQ1**, SOT-23: pins 1 and 2 to `CANH` and `CANL`, pin 3 to GND (SLVSFW5D Table 4-1) | ±24 V working voltage, breakdown 25.5 to 35.5 V, clamps at 37 V typical at 5.7 A (8/20 µs), leakage at most 50 nA at ±24 V, 3 pF typical per line; IEC 61000-4-2 ±30 kV contact, ISO 10605 ±27 kV (330 pF, 330 Ω); AEC-Q101, −55 to +150 °C (TI ESD2CANxx24-Q1 datasheet SLVSFW5D, March 2026). The 24 V working voltage lets it survive a short to a 24 V jump start (§7.2.2), the same case as the input TVS (5.1). It does cap the TCAN1042H's ±70 V rating: a CAN wire shorted to more than about 25 V conducts through the diode. Of TI's three versions it has the highest surge and ESD ratings; the FD and XL versions trade those for less capacitance, which only faster data rates need. DigiKey about 59,000 to 132,000 |

**Order from J1 inward:** the ESD diode at J1, then the termination, then the choke, then the transceiver. That is TI's layout: protection as close to the connector as possible (SLLSES9D §12.1), and the termination on the transceiver side of the ESD diode (SLVSFW5D, typical application). The choke and the termination are drawn on the schematic and laid out, but left off the build (an Altium variant; from memory, unverified). Standby draw is at most 5 µA on VCC and 17 µA on VIO.

**CAN parts list, 5.5 (proposed):**

| Qty | Part | Value | Fitted | New in this circuit? |
|---|---|---|---|---|
| 1 | TI TCAN1042HGVDRQ1 | CAN transceiver | yes | PRD |
| 2 | Murata GCM188R71H104KA57D | 0.1 µF 50 V X7R 0603 | yes | 5.1 to 5.3 |
| 1 | Murata GCM21BR71C475KA73L | 4.7 µF 16 V X7R 0805 | yes | 5.2 and 5.3 |
| 1 | Panasonic ERJ-3EKF1002V | 10.0 kΩ | yes | 5.3 |
| 1 | TI ESD2CAN24DBZRQ1 | CAN ESD diode | yes | new |
| 2 | Panasonic ERJ-3GEY0R00V | 0 Ω 0603 strap | yes | new |
| 1 | TDK ACT45B-510-2P-TL003 | 51 µH CAN choke | no | new |
| 2 | Vishay CRCW120660R4FKEA | 60.4 Ω 1 % 1206 | no | new |
| 1 | TDK CGA3E2X7R1H472K080AA | 4.7 nF 50 V X7R 0603 | no | new |

### 5.6 12 V inputs (sheet 3)

Four identical stages: ignition, charge wake, high beam, and panel-lighting sense (decided, section 8).

```
 J1 pin ──┬── 33 kΩ ──┬── pre-biased NPN (10 k / 10 k), AEC-Q101 ── collector ──┬── 100 kΩ ── +5V
       100 kΩ       10 nF                                                        └── INTPn (active low)
          │           │
         GND         GND
```

- **Threshold (calculated):** on above about 3 to 4 V; with 9 V in, base current is about 120 µA for a 50 µA collector load. Off is held by the 100 kΩ pull-down.
- **Transients:** the base-emitter junction clamps the transistor end. 40 V puts about 1 mA through the 33 kΩ. A reverse battery puts about 0.2 mA reverse through B–E. No Zener is needed.
- **Filter:** about 0.1 to 0.3 ms, against noise and ESD.
- **Draw:** nothing with the input off. With it on, about 0.35 mA from the input line and 50 µA from +5V.
- **Part:** a 10 kΩ / 10 kΩ pre-biased NPN in SOT-23 or SOT-323, AEC-Q101, for example the -Q version of Nexperia's PDTC114E (to confirm). Renesas no longer makes small-signal transistors.
- **Pins:** IGN_N on INTP0 (P17), CHGWAKE_N on INTP3 (P61), HIBEAM_N on INTP1 (P60), PANEL_N on INTP2 (P12). A falling edge on IGN_N, CHGWAKE_N or HIBEAM_N wakes the MCU from STOP (FR-26). PANEL_N needn't wake it, because the panel LEDs don't depend on the MCU (proposed).

### 5.7 Outputs (sheet 3)

**Speed pulse (FR-33).** onsemi 2V7002LT1G (the AEC-Q101 version of the parts list's item B1).
- Gate from P16 / TO16 through 100 Ω, with 100 kΩ gate to source. The drain goes to J1 SPEED.
- The pull-up is 4.7 kΩ to the **ignition** input through a small AEC-Q101 signal diode, not to the permanent 12 V (decided, section 8). The Dakota box is powered only at key-on. A pull-up to the permanent 12 V would feed about 2.5 mA into its unpowered input with the key off: more than FR-29's whole 1 mA budget.
- 1 nF C0G at J1. The rate is about 267 Hz at 120 MPH (193 km/h) on the 8,000 pulses-per-mile preset, about 4,971 per km (parts list, section B).
- The input type is inferred; the bench test at M3 proves it (PRD).

**BRIGHT LIGHTS LED (FR-25, FR-34).** A low-side 2V7002LT1G, gate from P65 / TO25 (100 Ω, 100 kΩ). The LED runs from +5V through a resistor on the board. It sits in the head's lamp tube, wired to a 2-pin connector J4 inside the cluster.
- Resistor = (5.0 V − Vf) ÷ about 10 mA: 300 Ω for a red LED, 200 Ω for white. Set it once the LED and the lens colour are chosen.
- PWM sets brightness; firmware flashes it at about 2 Hz.
- With the key off, the high-beam input wakes the MCU, which lights the LED and sleeps again once the high beam is off (FR-25, decided, section 8).

**Panel LEDs (FR-32).** These run straight from the panel-lighting feed, not through the MCU (PRD).
- The feed enters through a series diode (AEC-Q101, 1 A) and a 24 V unidirectional TVS (SMA).
- It then drives three strings, one per panel lamp (owner: three lamps, 2026-12-04), each two warm-white LEDs plus a 20 mA constant-current regulator, for example onsemi's NSV45020 (the AEC-Q101 version; to confirm).
- **Headroom:** 0.7 V diode + 2 × about 2.9 V LEDs + about 1.8 V regulator is about 8.3 V, under the 9 V minimum. At −40 °C LED Vf rises and the lamps may dim near 9 V; one LED per string avoids that.
- **Heat:** at 16 V the regulator dissipates about 0.19 W per string. Check its derating at 105 °C.
- **Still open, for the layout:** the three lamps' positions. The original lamps haven't been logged ([`../Docs/Original-Gauges.md`](../Docs/Original-Gauges.md), "Lamps: not started").

**Turn arrows (FR-37).** Two arrows cut into the cluster case, each lit by one LED in its own light cell. They run straight from the car's front turn-signal wires, not through the MCU (proposed). They follow the car's flasher, flash for the hazards with the key off and while the board sleeps, and don't depend on the firmware. The stage copies the panel-LED stage above, part for part.

```
 J1-11 left front turn ──|>|──┬──► J5-1 ── LED in the left cell ── J5-2 ──► NSV45020 (20 mA) ── GND
                    1 A diode │
                           24 V TVS
                              │
                             GND
 J1-12 right front turn: the same stage, to J6
```

- **Each input:** a series diode (AEC-Q101, 1 A) and a 24 V unidirectional TVS (SMA), as on the panel-lighting feed. Then out through a 2-pin connector (J5 left, J6 right) to the arrow's LED, and back to a 20 mA constant-current regulator to GND. The two sides share only ground, so one side can't light the other.
- **Headroom:** 0.7 V diode + about 3.6 V for a cold green LED (estimated) + about 1.8 V regulator is about 6.1 V, under the 9 V minimum. The arrows are green (owner, 2026-12-03), so this is the case to design for.
- **Heat:** at 16 V each regulator dissipates about 0.24 W while lit, about 0.12 W averaged over the flash. Check its derating at 105 °C, as for the panel LEDs.
- **Draw:** about 20 mA per arrow, from its own turn-signal wire while that wire is on. Nothing when off, and nothing from +5V or the permanent 12 V, so the sleep budget (section 9) doesn't change.
- **Night (open):** at a fixed 20 mA, an arrow bright enough for daylight may glare at night. Two choices:
  - Accept it, or fit a lower-current regulator.
  - Add a second regulator in parallel, switched by a 2V7002 whose gate a pre-biased NPN pulls low when the panel-lighting feed is on: dim at night, bright by day. That's about three parts per arrow, all types already on the board, and still no MCU.

  Decide on a lighting mock-up of one arrow cell.
- **Not fitted (option):** two more input stages (5.6) would let the MCU see the turn signals, on the spare INTP pins P10/INTP4 (pin 25) and P137/INTP5 (pin 15, input only). That's only useful for logging (NFR-8) or a "signal left on" warning, if the car's turn-signal switch doesn't cancel itself.
- **Tap point in the car:** the front turn wires. Not the rear lamps, which may share the brake light, and not the parking-lamp filament (PRD FR-37).

**Turn-signal clicker (FR-38).** A relay on the board clicks with each flash, the sound of a flasher relay. Its contacts aren't used. It runs from the two turn-arrow inputs, not through the MCU (decided by the owner, 2026-12-03). So it clicks for the hazards with the key off, and with any flasher, including a silent LED one. No new harness pin.

```
 left turn, after its diode and TVS  ──|>|──┐
                                            ├──┬── relay coil ──┬── GND
 right turn, after its diode and TVS ──|>|──┘  └──────|<|───────┘
                                                  flyback diode
```

- **The two diodes keep the sides apart.** Without them, the left signal would also light the right arrow through the coil's shared node. They and the flyback diode are the AEC-Q101 signal diode already on the board (5.7, speed pulse).
- **Coil voltage:** the supply less two diode drops, about 1.4 V. While the car runs, the DC-DC holds about 13.5–14.4 V, so the coil sees about 12–13 V. At the 9 V minimum it sees about 7.6 V, and a 12 V relay may not pull in there, especially hot. Then it doesn't click, but the arrows still light.
- **Draw:** about 30–40 mA of coil current while a signal is on (a typical small relay coil; set by the chosen part), from the turn-signal wires. Nothing otherwise.
- **The relay:** a small PCB relay with a 12 V coil, chosen on the bench:
  - loud enough inside the closed cluster case (a larger relay is louder);
  - a must-operate voltage that stays low when hot;
  - its mechanical life, since it switches with every flash, contacts unloaded;
  - rated to 105 °C (PRD NFR-2).

### 5.8 USB service port (sheet 4)

- **Connector:** USB-C receptacle, USB 2.0 only, with SMT contacts and through-hole shell tabs, for example GCT USB4105-GF-A (to confirm). CC1 and CC2 each have 5.1 kΩ to GND, so a C-to-C cable supplies VBUS.
- **ESD:** TI TPD2E2U06QDBZRQ1 on D+ and D− (PRD). VBUS gets a 5 V TVS, AEC-Q101 (part to pick).
- **Bridge:** Microchip MCP2200T-E/SS (PRD), powered from VBUS only.
  - VDD: 0.1 µF + 1 µF. Total VBUS capacitance stays under the USB 2.0 inrush limit the datasheet cites.
  - VUSB: 0.47 µF ceramic (0.22 to 0.47 µF, DS20002228E §1.6).
  - RST: 10 kΩ to VDD.
  - Clock: 12 MHz with ±0.25 % total tolerance (DS20002228E). Either a crystal with load capacitors, or the Murata CSTCE12M0G15L resonator Microchip shows (check its tolerance and temperature grade).
- **UART levels.** The MCU's TX on P71 goes to the bridge's RX through 1 kΩ. The bridge input switches at 0.8 VDD, met by the MCU's 5 V output. The bridge's TX goes to P70 through 1 kΩ, with 100 kΩ to GND at the MCU side. Its VOH is at least VDD − 0.7 V at 3.5 mA. P70 in Schmitt1 mode switches at 3.25 V, so a cable sagging to 4.4 V still reads correctly.
- **No back-powering.** With no cable, a high TX pin would power the bridge through its input clamp, at up to about 4 mA. So VBUS is sensed: 100 kΩ / 100 kΩ from VBUS to ANI3, with 10 nF. Firmware holds P71 low, or as an input, whenever no cable is present.
- **Option: reflashing over the USB port (proposed, footprints only).** P70/P71 are also TOOLRxD/TOOLTxD. The manual documents programming the flash from an "external device" over exactly these pins, at 115.2 k to 1 Mbit/s. The external device also drives RESET and drives TOOL0 as the mode signal (§29.2, Table 29-3).
  - Hardware: two MCP2200 GPIOs, each through a 2V7002LT1G, pull RESET and TOOL0 low. Both FETs have gate pull-downs, so they stay off without a cable. Fit them as unpopulated footprints.
  - Use: the laptop software would have to speak Renesas' serial-programming protocol. Until it exists, the E2 Lite programs the board.

### 5.9 Board sensors (sheet 4)

The owner asked for two sensors on the board, so the dash records the conditions it lives in rather than leaving them to estimates (owner, 2026-12-04): a thermistor next to the processor, and a humidity sensor that also reads the air temperature in the cluster. Neither needs a harness pin; J1 is full (section 6).

**Board temperature: thermistor.** The processor is rated −40 to +105 °C ambient (NFR-2). The thermistor reads the board beside it, so the margin is measured in the car.

```
 P66 (pin 24) ── 4.7 kΩ 1 % ──┬── P24 / ANI4 (pin 4)
 TEMP_FEED                    ├── NTC 10 kΩ, Vishay NTCS0603E3103FLT ── GND
                              └── 100 nF X7R ── GND
```

- **Part:** Vishay NTCS0603E3103FLT (proposed): 10 kΩ ±1 % at 25 °C, B25/85 = 3435 K ±1 %, 0603, glass-protected, AEC-Q200 qualified, −55 to +150 °C, dissipation factor 3.0 mW/K, thermal time constant under 4 s (Vishay datasheet 29056). The datasheet has no resistance table; Vishay's online R-T calculator gives the table the firmware uses. Renesas makes no thermistors. DigiKey showed about 89,800 in stock (search snippet, 2026-12-04, not read on DigiKey itself).
- **Why P66 feeds it:** the ANI pins (pin group 2) can source only 0.1 mA (datasheet §4.4.2), too little for the divider. P66 is a pin-group-1 port, good for 5 mA (§4.4.1); the divider takes at most about 0.95 mA, at 125 °C. The ANI pins are analog from ANI0 upward without gaps (ADPC, manual Figure 11-15), so the sense pin is ANI4, next to the ones in use, and ADPC = 05H leaves P25–P27 digital.
- **Draws nothing asleep:** P66 goes high only for a reading: about 5 ms for the 100 nF to settle (at most 4.6 kΩ, a 0.46 ms time constant), one conversion, then low. Between readings, and asleep, the divider draws nothing. Switching it also stops the thermistor heating itself: powered all the time it would take about 1.2 mW at 25 °C, about 0.4 °C of self-heating at 3.0 mW/K.
- **Readings (calculated on the nominal B curve):** 25 °C gives about 3.40 V (count 697); 85 °C about 1.18 V (242); 105 °C about 0.78 V (161), with 3.3 counts per °C there, so about 0.3 °C per count.
- **Accuracy near 105 °C (calculated):** thermistor ±1.4 °C (R25 and B tolerances), 4.7 kΩ ±0.4 °C, A/D ±1.1 °C (±3.5 LSB, §4.7.1): about ±2 °C combined, ±3 °C worst case. P66's own output drop can make it read up to about 1.5 °C lower still, extrapolated from VOH ≥ EVDD − 0.5 V at −3 mA (§4.4.1); at a typical drop it's far less. A bench check against a thermometer can store an offset with the calibration values (NFR-7) (proposed).
- **Placement:** within a few millimetres of the D1A, on the same side of the board, so it reads what the processor's package sees. It reads the board, a little warmer than the air around it, so it errs on the safe side against the 105 °C ambient rating.

**Humidity and air temperature: TI HDC3021QDEHRQ1 (owner, 2026-12-04).** Renesas made humidity sensors (HS300x, HS40xx, HS41xx), but all are obsolete: end-of-life notice PLC250010 (15 April 2025), and every one of their Renesas pages reads "Obsolete" (checked 2026-12-04). So the sourcing rule takes another maker (PRD section 3). TI names its HDC302x as the replacement for Renesas' HS4x parts.

- **The part:** AEC-Q100 Grade 1, −40 to +125 °C; 1.62 to 5.5 V, so it runs straight from +5V, with no regulator and no level shifter; I2C up to 1 MHz with a CRC on each result; ±0.5 %RH typical; temperature ±0.1 °C typical and ±0.3 °C maximum from −40 to 100 °C; 2.5 × 2.5 mm WSON-8 (TI datasheet SNAS817E). The humidity element is specified from −20 to +80 °C (recommended operating conditions). Above that the temperature reading still holds, and humidity readings are only a guide.
- **Which version:** the HDC3021-Q1 has a polyimide tape over the sensor opening that protects it through reflow, board wash and conformal coating. **The tape must be peeled off after the last assembly step** (an assembly note, NFR-9). It's the version DigiKey showed in stock: about 3,324 (search snippet, 2026-12-04). The HDC3022QDEJRQ1, with a permanent IP67 filter, showed none and 12 weeks. The wettable-flank versions (HDC3021DEQRQ1, HDC3022DERRQ1), whose joints can be inspected from the side as NFR-9 prefers, weren't found at DigiKey.

| Sensor pin | Connection | Why |
|---|---|---|
| 5 VDD | +5V, 0.1 µF X7R at the pin | TI's recommendation (SNAS817E §8.3) |
| 4 SCL | P30 / SCL11 (pin 50), 4.7 kΩ to +5V | Simplified I2C on the serial array unit (IIC11). P30 and P31 are set to N-ch open drain (POM, manual §2.2.4) |
| 1 SDA | P31 / SDA11 (pin 49), 4.7 kΩ to +5V | TI suggests pull-ups of about 5 kΩ (§8.2.1) |
| 2 ADDR, 7 ADDR1 | GND | Address 0x44 (Table 5-1) |
| 6 RESET | +5V | "If not used, connecting the nRESET pin to VDD is best" (§8.2.1) |
| 3 ALERT | open | Must float when not used (Table 5-1) |
| 9 thermal pad | a floating pad | TI's best practice (§8.4.1) |

- **Pins:** SCL11/SDA11 sit only on P30/P31 or on P60/P61, and P60/P61 carry the high-beam and charge-wake inputs. So the buck's MODE drive moves from P30 to P32 (pin 48), a plain port with nothing else on it.
- **Levels:** with pull-ups to +5V the sensor sees VIH 0.7 × VDD = 3.5 V (SNAS817E §6.5), and P31's normal Schmitt3 input needs 0.8 EVDD = 4.0 V (datasheet §4.4.1); both are met.
- **Sleep:** it stays powered and sleeps between readings: 0.36 µA typical and 0.75 µA maximum at 25 °C, 14.5 µA maximum from −40 to 125 °C, in trigger-on-demand mode (SNAS817E §6.5). A reading takes at most 170 µA for at most 14.1 ms. TI asks for no more than one reading a second, so it doesn't heat itself.
- **Placement and layout (SNAS817E §8.2.1 and §8.4.1):** away from every heat source, the processor included, ideally with only its bypass capacitor nearby; no copper planes under it, so the inner ground and power planes get a cut-out there; a slot or cut-out around it (TI's example is 6 mm across); and open to the cluster's air. Its temperature reading is then the air in the cluster, the ambient the 105 °C rating is about, beside the thermistor's board reading at the processor. The difference shows how much the board heats itself.

**Firmware (proposed).**
- Awake: the thermistor once a second, the humidity sensor every 10 s.
- Asleep: the interval timer runs in STOP from the 15 kHz low-speed on-chip oscillator (manual chapter 8; WUTMMCK0 = 1) and wakes the processor; about every 5 minutes it reads both sensors and goes back to sleep. Parked in the sun is likely the hottest the dash gets, and the board is asleep then.
- Kept in data flash with the calibration values (NFR-7) and the log (NFR-8), read over the USB port: the highest board temperature, the highest air temperature and the highest humidity ever read, each with whether the key was on and the key-on count at the time (the board has no clock); and how many times the air has reached 90 %RH, counted again only after it has dried below 80 %RH (thresholds proposed).
- A record is rewritten only when a reading beats it by at least 1 °C or 1 %RH. The temperature records then change at most about 165 times in the board's life, against the data flash's 10,000 rewrites (datasheet §4.10).

## 6. Harness connector J1 (Amphenol ATM15-12PA-BM01, decided)

| Pin | Signal | Net (proposed, v0.9) | Notes |
|---|---|---|---|
| 1 | 12 V permanent | `V12_IN` | 5.1 (sheet 1) |
| 2 | GND | `GND` | |
| 3 | Ignition / run | `IGN_12V` | Wake; also feeds the speed-pulse pull-up |
| 4 | Charge wake | `CHGWAKE_12V` | VCU+ high-side output (FR-26) |
| 5 | High beam | `HIBEAM_12V` | |
| 6 | Panel lighting | `PANEL_12V` | Feeds the panel LEDs and the sense stage |
| 7 | CAN H | `CANH` | Side by side with CAN L |
| 8 | CAN L | `CANL` | |
| 9 | Speed pulse | `SPEED_PULSE` | To the Dakota box |
| 10 | Speed-pulse return (GND) | `GND` | Decided (section 8): Dakota advises twisting the pulse wire with a ground |
| 11 | Left front turn signal | `TURN_L_12V` | Left arrow (5.7, FR-37) |
| 12 | Right front turn signal | `TURN_R_12V` | Right arrow (5.7, FR-37) |

The 12 V input nets end in `_12V`; after their input stages the processor's side is `IGN_N`, `CHGWAKE_N`, `HIBEAM_N` and `PANEL_N` (section 4). Pin numbers are logical. Place the pairs (CAN H with CAN L, the speed pulse with its return) on neighbouring cavities on the ATM15-12PA drawing.

**Every pin is used** (the owner kept the speed-pulse return, 2026-12-03). The ATM range stops at 12 pins, so another wire would need a second connector, against the PRD's single-connector rule (NFR-5).

## 7. Parts this draft adds to the PRD's list

All are other makers' parts, because Renesas makes none of them or only obsolete ones; DigiKey stock is still to read:
- the panel and turn-feed TVS diodes (the input TVS and the 15 V Zener are chosen in v0.9: Bourns SMBJ24CA-Q and TI BZX84C15VDBZRQ1, 5.1)
- the pre-biased NPNs
- the 2V7002LT1G (now also used for the buck MODE and lamp drivers)
- the signal diode
- the constant-current regulators (now also for the turn arrows)
- the turn-arrow LEDs (green, owner 2026-12-03) and the cluster-internal 2-pin connectors J4 to J6
- the clicker relay
- the CAN ESD diode, TI ESD2CAN24DBZRQ1, and the CAN choke's footprint, TDK ACT45B-510-2P-TL003, not fitted (5.5)
- the USB-C receptacle
- the VBUS TVS
- the board-temperature thermistor, Vishay NTCS0603E3103FLT (5.9; Renesas makes no thermistors)
- the humidity sensor, TI HDC3021QDEHRQ1 (5.9; Renesas' humidity sensors are all obsolete)

Still to choose from the PRD: the 12 MHz bridge clock and the passives of 5.6 to 5.9 (5.1 to 5.3 and 5.5 are chosen; 5.4 has none).

## 8. Changes to the PRD, and the owner's decisions

The owner decided items 1 to 7 on 2026-12-03, in review of draft v0.3, and the clicker (item 9) earlier that day. For item 8, the owner kept the arrows on pins 11 and 12 (with item 4); wiring them without the MCU stays proposed (PRD FR-37). The PRD records all of this in v0.23.

1. **Speed-pulse pull-up from the ignition feed,** not the permanent 12 V. Parts-list item B4 is changed to match. Reason: about 2.5 mA key-off drain into the unpowered box.
2. **Panel-lighting sense input** to the MCU (no new wire). It lets the firmware know it's night, for example to dim the BRIGHT LIGHTS LED.
3. **BRIGHT LIGHTS with the key off.** The high-beam input wakes the board, which lights the lamp, as on the original, and sleeps again when the high beam goes off (PRD FR-25, FR-26). The input already sits on an interrupt pin, so this is firmware only.
4. **The speed-pulse return wire** (J1 pin 10), a ground twisted with the pulse (Dakota's advice). With the turn arrows on pins 11 and 12, J1 is full (section 6).
5. **Buck mode under MCU control:** forced PWM awake, PFM asleep.
6. **USB-C** for the service port.
7. **CAN termination** footprints fitted but not populated, until the bus layout says where the ends are.
8. **Turn arrows wired straight from the front turn-signal wires** (FR-37, 5.7), not through the MCU, on harness pins 11 and 12. That uses the last two spare pins.
9. **Turn-signal clicker** (FR-38, 5.7): a relay on the board clicks with each flash, run from the two turn inputs through a diode each, not through the MCU. No new harness pin. Decided by the owner, 2026-12-03.
10. **Board sensors** (5.9): a thermistor next to the processor and a humidity sensor that also reads the cluster's air temperature, so the dash keeps its own highest temperatures and humidity (owner, 2026-12-04). No new harness pin. The humidity sensor is TI's, in place of an obsolete Renesas part (owner, 2026-12-04); the thermistor part, the pins and the firmware are proposed. The PRD records the sensors in v0.35 and v0.36 (section 3, NFR-2, NFR-8).

## 9. Power budget

**Awake (+5V rail, worst case):**

| Load | mA |
|---|---|
| X27 × 4, every coil on, 230 Ω minimum | 175 |
| CAN transceiver, dominant (typical bus load, max) | 70 |
| MCU at 24 MHz (IDD1 max) + A/D + 4 ZPD | 22 |
| BRIGHT LIGHTS LED + status LED + input pull-ups + CAN STB pull-up | 14 |
| **Total** | **about 280 mA**, about 0.14 A from 12 V |

The dash only listens on CAN, so the transceiver's average draw is close to its 2.5 mA recessive figure. The panel LEDs (3 × 20 mA), the speed-pulse pull-up (3 mA), the turn arrows (20 mA each) and the clicker coil (about 30–40 mA) run from their own feeds; the arrows and the clicker only while a signal is on.

**Key off, high beam on (FR-25):** the board wakes only to light the lamp. With the needles parked and CAN in standby, that's the MCU, the lamp LED and the input stages, about 35 mA at most from +5V, under 20 mA from 12 V (calculated). That's small next to the headlamps the same switch has on, and it isn't sleep, so FR-29 doesn't apply.

**Asleep (12 V permanent, key off, not charging), against FR-29's 1 mA:**

| Load | Typical µA | Worst µA |
|---|---|---|
| Buck, PFM, no load, AUXVCC on +5V | 180 | 300 (no maximum published; assumed) |
| 12 V divider at 14.4 V | 38 | 38 |
| MCU STOP (0.4 / 120 µA) + CAN standby (12.5 / 22 µA) at 5 V, seen at 12 V through a buck about 50 % efficient at this load | 11 | 118 |
| TVS, Zener and leakage | 1 | 5 |
| Humidity sensor asleep (0.36 / 14.5 µA at 5 V, 5.9), seen at 12 V through the buck | 0.3 | 12 |
| Sensor checks asleep: interval timer and a reading about every 5 minutes (5.9; estimated) | 1 | 1 |
| **Total** | **about 0.23 mA** | **about 0.47 mA** |

To measure on the bench at M3.

## 10. To check before layout

- [x] RL78/D1A User's Manual: Hardware, filed in the Library on 2026-12-02. It settled the motor pin roles and ZPD coil, the aFCAN clock, the CAN and UART pin selection, unused pins, the LVD option byte, the TOOL0 and RESET pull-ups, and programming over the UART.
- [x] The E2 emulator Lite 14-pin numbering for RL78: from R20UT1994 Rev. 9.50, Table 2-2 (5.3, 2026-12-05).
- [x] Buck compensation at our load, on paper (5.2, v0.10): R3 corrected from 20 kΩ to 2.0 kΩ; phase margin 75–80° and gain margin 10.8–18.7 dB from 0.01 to 2 A and 50 to 110 µF.
- [ ] Buck, on the bench (or Renesas' ISL78200 iSim model first): a load step or loop measurement to confirm the margins, and that MODE switches between PFM and forced PWM while running. The output capacitors' DC-bias loss at 5 V from Murata's SimSurfing.
- [x] Buck low-side FET and inductor: DMTH6016LFDFWQ-7R and SRP4020TA-100M (5.2, 2026-12-04).
- [ ] The MCP2200T-E/SS temperature range (PRD), and its 12 MHz clock part.
- [x] Panel lamp count: three (owner, 2026-12-04). Their positions are for the layout.
- [ ] BRIGHT LIGHTS LED and lens colour.
- [ ] Turn arrows: green (owner, 2026-12-03). The LED part and current, and night dimming or not, from a lighting mock-up of one arrow cell. Positions: the upper corners, beside Charge and Battery °C (owner, 2026-12-03). Whether they're cut through the plate or the case there, and the case material (mechanical, later).
- [ ] Clicker relay, on the bench: volume inside the closed case, must-operate voltage when hot, mechanical life, 105 °C rating.
- [ ] CAN bus layout: is the dash at an end? The VCU+ terminates each of its two buses itself (Dynam VCU+ Quick Start Guide, "each CAN bus is terminated at the VCU+"), so the VCU+ is one end of the dash's bus; the other end is still to find. If the dash is the other end, fit the termination's three parts (5.5).
- [ ] Part numbers and DigiKey stock for everything in section 7, Renesas first.
- [ ] Power in (5.1): read DigiKey stock for each part when ordering (digikey.com refuses automated reads, so the counts in 5.1 are search snippets), and choose the bulk capacitor's -P or -V version.
- [ ] Layout for heat (5.7, 5.9): the buck, the three panel-LED regulators and the two turn-arrow regulators away from the processor and from both sensors; the thermistor within a few millimetres of the D1A; the humidity sensor away from every heat source, with no copper planes under it, a slot or cut-out around it, and open to the cluster's air.
- [ ] Assembly note for the board house: peel the HDC3021-Q1's tape after the last assembly step. And how the Class 3 assembler inspects its leadless WSON joints (NFR-9), or the wettable-flank HDC3021DEQRQ1 if DigiKey lists it.
- [ ] Thermistor: the R-T table from Vishay's calculator for the firmware, and a bench check against a thermometer.

## Sources

- Renesas RL78/D1A datasheet R01DS0463EJ0120, Rev. 1.20 (Library excerpt, `Library/Parts/R5F10DMJCLFB_Renesas-RL78-D1A-MCU/`): §1.4.6 pin-out, §2.1 pin functions and supplies, §4.1 absolute maximum ratings, §4.2 supply current, §4.4.1 and §4.4.3 port DC characteristics, §4.5.2 stepper driver, §4.7 A/D, ZPD, POR and LVD, §4.9 REGC.
- Renesas RL78/D1A User's Manual: Hardware R01UH0317EJ0120, Rev. 1.20 (March 2026; `Library/Parts/R5F10DMJCLFB_Renesas-RL78-D1A-MCU/`): Table 2-7 unused pins, Figures 4-75 and 4-76 (STSEL0, STSEL1), Table 14-1 and Figure 14-25 (CAN clock), chapter 15 (stepper controller: Table 15-1, §15.1.3), chapter 25 and Figure 28-2 (LVD option byte), §29.2 and §29.3 (programming and board connections), §30.1 (on-chip debug).
- Renesas ISL78201 datasheet FN8615, Rev. 2.00 (2016-08-15; `Library/Parts/ISL78201_Renesas-Buck-Regulator/`): pin descriptions, electrical specifications, EQ. 1, 13 and 14, the small-signal model and compensation design (Figures 35 and 36, EQ. 20–36), the compensation example (12 V to 5 V, 500 kHz) and the PFM notes.
- Dynam Labs VCU+ Quick Start Guide (`../Docs/Vendor-Docs/`): connector pin-out (CAN1, CAN2, Ethernet) and the wiring notes on CAN termination and the Ethernet calibration port.
- Murata GCM21BR71H105KA03L, GCM21BR71C475KA73L, GCM188R71E105KA64D and GCM32ER71C226KE19L, KEMET C0603C471J5GACAUTO, C0603C151J5GACAUTO and C0603C103K5RACAUTO, onsemi 2V7002LT1G: ratings and DigiKey numbers from distributor search snippets (2026-12-04); their datasheets aren't filed.
- TI TCAN1042-Q1 datasheet SLLSES9D (revised October 2021; package addendum dated 11 November 2026; `Library/Parts/TCAN1042HGVDRQ1_TI-CAN-Transceiver/`): §1 features (EMC without a choke), §6 pin functions, §7.7 supply current, STB and TXD levels, short-circuit currents, §9.3.5 floating terminals, §9.3.6 short-circuit current and termination ratings, §9.3.7 digital inputs, Table 9-3 operating modes, §11 power supply, §12.1 layout, the package addendum.
- TI ESD2CANxx24-Q1 datasheet SLVSFW5D (revised March 2026; `Library/Parts/ESD2CAN24DBZRQ1_TI-CAN-ESD-Diode/`): Table 4-1 pin functions, §5.1 to §5.7 ratings and electrical characteristics, §7.2 typical application, the package addendum.
- TDK ACT45B datasheet (April 2025, [tdk-electronics.tdk.com/inf/30/ds/act45b.pdf](https://www.tdk-electronics.tdk.com/inf/30/ds/act45b.pdf)): ratings, pin configuration, land pattern, ordering codes. Not filed: TDK's notice forbids reproducing it without consent.
- Vishay D/CRCW e3 datasheet, document 20035 (revised 14 April 2026): technical specifications and the derating curve. Not filed.
- TI TCAN1042HGVDRQ1 and ESD2CAN24DBZRQ1, TDK ACT45B-510-2P-TL003 and CGA3E2X7R1H472K080AA, Panasonic ERJ-3GEY0R00V and ERJ-8ENF60R4V, Vishay CRCW120660R4FKEA, Murata GCM188R71H472KA37D, KEMET C0603C472K5RACAUTO: DigiKey numbers, stock and lead times from distributor search snippets (2026-12-05).
- Microchip MCP2200 datasheet DS20002228E: §1.6 power (VUSB capacitor), the oscillator section (12 MHz, ±0.25 %), DC characteristics (D041 VIH, VOH).
- Juken X27 specification SP-X27-e-C: coil pin-out (Figure 7), drive from a microcontroller at 5 V and 20 mA.
- Diodes DMTH6016LFDFWQ datasheet DS40959 Rev. 5-2 (August 2026; `Library/Parts/DMTH6016LFDFWQ_Diodes-60V-N-Channel-MOSFET/`): maximum ratings, electrical characteristics, ordering information.
- Bourns SRP4020TA datasheet, REV. 07/20 (`Library/Parts/SRP4020TA_Bourns-Shielded-Power-Inductor/`): electrical specifications, general specifications, dimensions.
- Vishay NTCS0603E3 datasheet, document 29056, revision 29-Sep-2026 (`Library/Parts/NTCS0603E3_Vishay-NTC-Thermistor/`): quick reference data, electrical data and ordering information.
- TI HDC302x-Q1 datasheet SNAS817E (revised January 2026; `Library/Parts/HDC302x-Q1_TI-Humidity-Temperature-Sensor/`): §6.1, §6.3 and §6.5 ratings and electrical characteristics, Table 5-1 pin functions, §7.3 covers and wettable flanks, §8.2 to §8.4 application, power and layout.
- Renesas end-of-life notice PLC250010 (15 April 2025) and the HS3001–HS3004, HS4001–HS4013 and HS4101–HS4113 product pages, each marked "Obsolete" (read 2026-12-04).
- RL78/D1A datasheet §4.4.2 (pin group 2, ANI pins: 0.1 mA per pin) and §4.10 (data flash rewrites); manual Figure 11-15 (ADPC), chapter 8 (interval timer) and §2.2.4 (P30/P31 N-ch open drain, SCL11/SDA11).
- [`Speedometer-Drive-All-In-One-Parts-List.md`](Speedometer-Drive-All-In-One-Parts-List.md), section B: the speed-pulse stage and rates.
- Renesas R20UT1994EJ0950, E1/E20/E2 Emulator, E2 Emulator Lite Additional Document for User's Manual (Notes on Connection of RL78), Rev. 9.50 (28 October 2026; `Library/Parts/RTE0T0002LKCE00000R_Renesas-E2-Emulator-Lite/`): Table 2-1 recommended connectors, Table 2-2 14-pin assignments, Figures 2-5 and 2-11, §2.5.1 to §2.5.4 (RESET, TOOL0, GND, VDD).
- Rohm CSL0901VT1(C) datasheet, Rev. 007 (March 2025; `Library/Parts/CSL0901VT1C_Rohm-Red-Chip-LED/`): ratings, characteristics, dimensions, derating. Rohm CSL0903UT1(C) Rev. 007 and SML-D12V8WT86(C) Rev. 006 datasheets read for their ratings only, not filed.
- Murata GCM31CR71C106KA64L, TDK CGA3E1X7R1C684K080AC, KEMET C0603C150J5GACAUTO, Panasonic ERJ-3EKF10R0V, 3M N2514-6002-RB: ratings and DigiKey numbers from distributor search snippets (2026-12-05); their datasheets aren't filed.
- Bourns SMBJ-Q datasheet, REV. 10/20 (`Library/Parts/SMBJ-Q_Bourns-Automotive-TVS-Diode/`): electrical characteristics, AEC-Q101 suffix, operating temperature.
- TI BZX84Cx-Q1 datasheet SLVSI70D (revised March 2026; `Library/Parts/BZX84Cx-Q1_TI-Automotive-Zener-Diode/`): Table 5-1 pin functions, §6.1 to §6.4 ratings and electrical characteristics, packaging information.
- Panasonic EEH-ZC1H470P, Murata GCM32ER71H475KA55L and GCM188R71H104KA57D, Panasonic ERJ-3EKF1003V: ratings from distributor and Panasonic product-page search snippets (2026-12-04); their datasheets aren't filed.
