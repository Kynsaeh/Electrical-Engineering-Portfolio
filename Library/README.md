# Library

Shared parts and house rules used across projects.

## Parts

One folder per purchased part, named `<part number>_<description>`.

| Part | Used by |
|------|---------|
| [91920A046 hex standoff](Parts/91920A046_Female-Threaded-Hex-Standoff) | [06 — DC-DC Converter & Charger](../Projects/Professional-Projects/2007-Porsche-997-EV-Conversion/06-DCDC-Converter-and-Charger) |
| [91020A430 push-in rivet](Parts/91020A430_Click-Lock-Push-In-Rivet) | [02 — Thermal Management System](../Projects/Professional-Projects/2007-Porsche-997-EV-Conversion/02-Thermal-Management-System) |
| [R7FA6E2BB3CFM Renesas RA6E2 microcontroller](Parts/R7FA6E2BB3CFM_Renesas-RA6E2-MCU) | datasheet only; not yet tied to a project |
| [X27 Juken gauge stepper motor](Parts/X27_Juken-Gauge-Stepper-Motor) (spec SP-X27-e-C, whole X27 series) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [DRV8908-Q1 TI half-bridge motor driver](Parts/DRV8908_TI-Half-Bridge-Motor-Driver) (datasheet SLVSEC9C, Rev. C, covers the DRV8904/06/08/10/12-Q1 family) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [R-78E RECOM switching regulator](Parts/R78E_RECOM-Switching-Regulator) (datasheet REV. 9/2025, whole R-78E-0.5 series; the bench test uses the R-78E5.0-0.5) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [ESP32-S3 Espressif microcontroller chip](Parts/ESP32-S3_Espressif-MCU) (ESP32-S3 Series Datasheet v2.2, covers the whole chip series; was the PRD v0.10 processor pick, DigiKey 1965-ESP32-S3-ND; superseded by the MSPM0G3519-Q1 in PRD v0.11, 2026-11-18) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [ESP32-S3-WROOM-1 Espressif module](Parts/ESP32-S3-WROOM-1_Espressif-MCU-Module) (datasheet v1.4, covers WROOM-1 and WROOM-1U; its module schematic was the reference for the bare ESP32-S3 chip; superseded with it in PRD v0.11) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [MSPM0G3519-Q1 TI microcontroller](Parts/MSPM0G3519-Q1_TI-MCU) (datasheet SLASFA6B, Rev. B, covers the MSPM0G3519-Q1 and MSPM0G3518-Q1; the board uses the 48-pin LQFP, DigiKey M0G3519QPTRQ1, PRD v0.11) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |
| [MCP2200 Microchip USB-to-UART bridge](Parts/MCP2200_Microchip-USB-UART-Bridge) (datasheet DS20002228; the board uses the MCP2200T-E/SS for the USB service port, PRD v0.11) | [01 — Dash (1937 Buick)](../Projects/Professional-Projects/1937-Buick-Special-EV-Conversion/01-Dash) |

## Design Guides

| Guide | Covers |
|-------|--------|
| [Low-Voltage Wiring Guide](Design-Guides/Low-Voltage-Wiring-Guide.md) | EV 12 V wire colors, CAN, labeling |
| [High-Voltage Wiring Guide](Design-Guides/High-Voltage-Wiring-Guide.md) | EV high-voltage marking, cable, safety |

## Reference

| Item | Covers |
|------|--------|
