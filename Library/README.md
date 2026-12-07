# Library

Shared parts and house rules used across projects.

## Parts

One folder per purchased part, named `<part number>_<description>`.

| Part | Used by |
|------|---------|
| [91920A046 hex standoff](Parts/91920A046_Female-Threaded-Hex-Standoff) | [06 — DC-DC Converter & Charger](../Projects/Professional-Projects/2007-Porsche-997-EV-Conversion/06-DCDC-Converter-and-Charger) |
| [91020A430 push-in rivet](Parts/91020A430_Click-Lock-Push-In-Rivet) | [02 — Thermal Management System](../Projects/Professional-Projects/2007-Porsche-997-EV-Conversion/02-Thermal-Management-System) |
| [R7FA6E2BB3CFM Renesas RA6E2 microcontroller](Parts/R7FA6E2BB3CFM_Renesas-RA6E2-MCU) | [Renesas sandbox (RA6E2 board)](../Projects/Personal-Builds/00-Sandbox/Renesas) |
| [X27 Juken gauge stepper motor](Parts/X27_Juken-Gauge-Stepper-Motor) (spec SP-X27-e-C, whole X27 series) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [DRV8908-Q1 TI half-bridge motor driver](Parts/DRV8908_TI-Half-Bridge-Motor-Driver) (datasheet SLVSEC9C, Rev. C, covers the DRV8904/06/08/10/12-Q1 family; bench only, as the DRV8908-Q1EVM: since PRD v0.16 the board's processor drives the X27s itself) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [R-78E RECOM switching regulator](Parts/R78E_RECOM-Switching-Regulator) (datasheet REV. 9/2025, whole R-78E-0.5 series; the bench test uses the R-78E5.0-0.5) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [ESP32-S3-WROOM-1 Espressif module](Parts/ESP32-S3-WROOM-1_Espressif-MCU-Module) (datasheet v1.4, covers WROOM-1 and WROOM-1U; the Waveshare ESP32-S3-Relay-6CH board carries the WROOM-1U) | [ESP32-S3-Relay-6CH (Black Moon)](../Projects/Professional-Projects/Wingho-Concordia-II-Black-Moon-EV-Conversion/ESP32-S3-Relay-6CH) |
| [MCP2200 Microchip USB-to-UART bridge](Parts/MCP2200_Microchip-USB-UART-Bridge) (datasheet DS20002228; the board uses the MCP2200T-E/SS for the USB service port, PRD v0.11, kept in v0.18) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [R5F10DMJCLFB Renesas RL78/D1A microcontroller](Parts/R5F10DMJCLFB_Renesas-RL78-D1A-MCU) (datasheet R01DS0463EJ0120, Rev. 1.20, cut to the 47 of 139 pages for our 80-pin, CAN, L-grade part; User's Manual: Hardware R01UH0317EJ0120, Rev. 1.20, cut to the 728 of 1448 pages for the blocks the board uses, with the electrical specs left to the datasheet; bookmarks give each page's original number; the dash board's processor since PRD v0.16) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [ISL78201 Renesas buck regulator](Parts/ISL78201_Renesas-Buck-Regulator) (datasheet FN8615, Rev. 2.00; the dash board's 5 V buck, ISL78201AVEZ-T7A) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [DMTH6016LFDFWQ Diodes 60 V N-channel MOSFET](Parts/DMTH6016LFDFWQ_Diodes-60V-N-Channel-MOSFET) (datasheet DS40959 Rev. 5-2, August 2026; the low-side switch of the dash board's buck, circuit design v0.7) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [SRP4020TA Bourns shielded power inductor](Parts/SRP4020TA_Bourns-Shielded-Power-Inductor) (datasheet REV. 07/20, whole SRP4020TA series; the dash board's buck uses the 10 µH SRP4020TA-100M, circuit design v0.7) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [NTCS0603E3 Vishay NTC thermistor](Parts/NTCS0603E3_Vishay-NTC-Thermistor) (datasheet 29056, revision 29-Sep-2026, whole NTCS0603E3 series; the dash board's temperature sensor is the 10 kΩ ±1 % NTCS0603E3103FLT, circuit design v0.8) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [HDC302x-Q1 TI humidity and temperature sensor](Parts/HDC302x-Q1_TI-Humidity-Temperature-Sensor) (datasheet SNAS817E, revised January 2026, covers the HDC3020-Q1, HDC3021-Q1 and HDC3022-Q1; the dash board uses the HDC3021QDEHRQ1, circuit design v0.8) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [SMBJ-Q Bourns automotive TVS diode](Parts/SMBJ-Q_Bourns-Automotive-TVS-Diode) (datasheet REV. 10/20, whole SMBJ-Q series, AEC-Q101; the dash board's 12 V input TVS is the SMBJ24CA-Q, circuit design v0.9) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [BZX84Cx-Q1 TI automotive Zener diode](Parts/BZX84Cx-Q1_TI-Automotive-Zener-Diode) (datasheet SLVSI70D, revised March 2026, 5.6 to 39 V, AEC-Q101; the dash board's 15 V gate clamp is the BZX84C15VDBZRQ1, circuit design v0.9) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [RTE0T0002LKCE00000R Renesas E2 emulator Lite](Parts/RTE0T0002LKCE00000R_Renesas-E2-Emulator-Lite) (R20UT1994EJ0950, Rev. 9.50, October 2026: notes on connecting the E1, E20, E2 and E2 Lite to RL78 parts, the D1A included; the 14-pin header J3's pins and the reset and TOOL0 wiring, circuit design v0.11) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [CSL0901VT1C Rohm red chip LED](Parts/CSL0901VT1C_Rohm-Red-Chip-LED) (datasheet CSL0901VT1(C), Rev. 007, March 2025, AEC-Q102, −40 to +110 °C; the dash board's status LED, circuit design v0.11) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [TCAN1042-Q1 TI CAN transceiver](Parts/TCAN1042HGVDRQ1_TI-CAN-Transceiver) (datasheet SLLSES9D, revised October 2021, package addendum November 2026, whole TCAN1042-Q1 family; the dash board's CAN transceiver is the TCAN1042HGVDRQ1, circuit design v0.12) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [ESD2CAN24-Q1 TI CAN ESD diode](Parts/ESD2CAN24DBZRQ1_TI-CAN-ESD-Diode) (datasheet SLVSFW5D, revised March 2026, covers the ESD2CAN24, ESD2CANFD24 and ESD2CANXL24-Q1, AEC-Q101; the dash board's CAN ESD diode is the ESD2CAN24DBZRQ1, circuit design v0.12) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |

## Design guides

| Guide | Covers |
|-------|--------|
| [Low-Voltage Wiring Guide](Design-Guides/Low-Voltage-Wiring-Guide.md) | EV 12 V wire colours, CAN, labelling |
| [High-Voltage Wiring Guide](Design-Guides/High-Voltage-Wiring-Guide.md) | EV high-voltage marking, cable, safety |

## Reference

| Item | Covers |
|------|--------|
| [CAN Messages](CAN-Messages) | DBC files for the Dynam VCU+ and Tesla parts (opendbc, model3dbc), sorted by part, plus small copies for the Flipper Zero's CAN Tools app |
