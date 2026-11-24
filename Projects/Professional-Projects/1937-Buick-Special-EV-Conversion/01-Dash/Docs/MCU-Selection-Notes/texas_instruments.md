# Texas Instruments MCUs for a one-off automotive instrument-cluster board (MSPM0 focus)

Research date: 2026-11-18. All DigiKey prices below marked "DigiKey page, 2026-11-18" were read directly from the DigiKey US product page on that date (USD, quantity 1, Cut Tape). Items marked "search snippet" came from a search-engine summary of a DigiKey or Mouser page and were not opened directly; treat them as approximate. Mouser's own search pages timed out twice, so most Mouser figures are snippets. TI datasheet facts come from the PDF text of SLASEX6C (MSPM0G3507, Rev C, Oct 2025) and SLASFA2C (MSPM0G3519, Rev C, Sep 2026), which I downloaded and converted to text.

## Key question 1: MSPM0 parts with CAN-FD (G3507/G3506, G3519/G3518, and the -Q1 versions) - specs, packages, price, stock

### Takeaway
MSPM0G3507 (1x CAN-FD, 128 KB, 7 timers / 22 PWM, LQFP-48/64 at 0.5 mm, about $3) and MSPM0G3519 (2x CAN-FD in 64-pin and larger, 512 KB plus a 16 KB data-flash bank, 9 timers / 28 PWM, about $5) both meet every stated requirement except on-chip USB; no MSPM0 part I could find combines CAN-FD with USB. Both have AEC-Q100 Grade 1 (-40 to 125 C) -Q1 versions sold in single quantities at DigiKey, but the G3507-Q1 LQFP-48 and VQFN-32 were out of stock with 2027 restock dates, while the G3519-Q1 VQFN-48 had 2,115 in stock.

### Cited Findings

MSPM0G3507 (catalog part)
- Arm Cortex-M0+ up to 80 MHz, 128 KB flash with ECC, 32 KB SRAM with parity, one CAN interface supporting CAN 2.0 A/B and CAN-FD, four UARTs, two I2C, two SPI (one to 32 Mbit/s), -40 to 125 C, 1.62 to 3.6 V supply, status ACTIVE, no USB listed — [TI MSPM0G3507 product page](https://www.ti.com/product/MSPM0G3507)
- Seven timers / up to 22 PWM channels: two 16-bit advanced timers (deadband, complementary outputs, up to 12 PWM), one 16-bit GP timer with QEI, two 16-bit GP timers that run in STANDBY, one 32-bit GP timer; two WWDTs; RTC with alarm/calendar — [TI MSPM0G3507 product page](https://www.ti.com/product/MSPM0G3507)
- Timer instance names from the datasheet pin tables: TIMA0 (4 capture/compare channels C0-C3 with complementary C0N-C3N outputs), TIMA1 (C0, C1 plus C0N, C1N), TIMG0, TIMG6, TIMG7, TIMG8 (QEI index pin), TIMG12 (32-bit), each GP timer with 2 channels — [SLASEX6C datasheet PDF, pin attributes table](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)
- "When using the STANDBY1 policy for STANDBY, only specific peripherals (TIMG0, TIMG8, and RTC) are clocked" — [SLASEX6C datasheet](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)
- Two 12-bit 4 Msps SAR ADCs, up to 17 external channels (11/16/17 by package), 14-bit effective at 250 ksps with hardware averaging; one 12-bit 1 Msps DAC; three comparators; two chopper op-amps; GPAMP; 1.4 V / 2.5 V VREF; temperature sensor — [TI MSPM0G3507 product page](https://www.ti.com/product/MSPM0G3507)
- SPI chip selects: pin mux exposes SPI0_CS0..CS3 and SPI1_CS0..CS3 (four CS per SPI) — [SLASEX6C datasheet, pin attributes](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)
- SPI clock limits: fSPI 16 MHz with >= 32 MHz clock, 24 MHz with >= 48 MHz, 32 MHz with >= 64 MHz — [SLASEX6C datasheet, SPI timing](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)
- Packages, all 0.5 mm pitch: LQFP-64 (PM, 12x12 mm), LQFP-48 (PT, 9x9 mm), VQFN-48 (RGZ, 7x7 mm), VQFN-32 (RHB, 5x5 mm), VSSOP-28 (DGS) — [TI MSPM0G3507 product page](https://www.ti.com/product/MSPM0G3507); [SLASEX6C datasheet](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)
- Datasheet nomenclature: "S = -40 C to 125 C" is the only temperature code; "350 = CAN-FD, 2x ADC, 2x OPA, 3x COMP"; "7 = 128KB" — [SLASEX6C datasheet, Table 10-1](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)
- Flash: 1 kB sectors; "Up to 32 application-chosen sectors from the main flash bank(s) or data bank can be used as high endurance sectors. This enables applications that frequently update flash data such as EEPROM emulation"; memory-map note: "First 32KB flash memory ... has up to 100000 program/erase cycles"; a separate NONMAIN flash region holds boot configuration. The G350x has no separate data-flash bank (the data-bank wording refers to other family members) — [SLASEX6C datasheet](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)
- Datasheet revision history: SLASEX6C "FEBRUARY 2023 - REVISED OCTOBER 2025"; marked PRODUCTION DATA — [SLASEX6C datasheet](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)
- DigiKey MSPM0G3507SPTR (48-LQFP 7x7): $2.82 at 1, $2.10 at 10, $1.81 at 50, $1.72 at 100, $1.57 at 500; 577 in stock; 26-week manufacturer lead time; Active (DigiKey page, 2026-11-18) — [DigiKey MSPM0G3507SPTR](https://www.digikey.com/en/products/detail/texas-instruments/MSPM0G3507SPTR/22106901)
- DigiKey MSPM0G3507SPMR (64-LQFP 10x10): $3.05 at 1, $2.275 at 10, $1.97 at 50, $1.87 at 100; 616 in stock; 26-week lead (DigiKey page, 2026-11-18) — [DigiKey MSPM0G3507SPMR](https://www.digikey.com/en/products/detail/texas-instruments/MSPM0G3507SPMR/22147156)
- Mouser MSPM0G3507SPTR: $2.56 at 1, about 909 in stock (search snippet, not opened) — [Mouser MSPM0G3507 series listing](https://www.mouser.com/c/semiconductors/embedded-processors-controllers/microcontrollers-mcu/arm-microcontrollers-mcu/?series=MSPM0G3507&pop=1dx7)
- DigiKey also lists MSPM0G3507SRHBR (32-VQFN) — [DigiKey MSPM0G3507SRHBR](https://www.digikey.com/en/products/detail/texas-instruments/MSPM0G3507SRHBR/21769329)
- A TI PCN (20251015003.0, dated Oct 23, 2025) is attached to the MSPM0G3507 DigiKey listing; I did not open it, so its subject is unknown — [DigiKey PCN PDF](https://mm.digikey.com/Volume0/opasdata/d220001/medias/docus/7851/PCN20251015003.0.pdf)

MSPM0G3507-Q1 (automotive)
- AEC-Q100 Grade 1, -40 to 125 C, status ACTIVE; same core/memory/peripheral set as G3507 (1 CAN-FD, 7 timers / 22 PWM, 2x 12-bit 4 Msps ADC, 4 UART, 2 I2C, 2 SPI); no USB; packages LQFP-64 PM, LQFP-48 PT, VQFN-48 RGZ, VQFN-32 RHB, VSSOP-32 and VSSOP-28 DGS, all 0.5 mm pitch; datasheet Rev C dated Sep 30, 2025; no introduction date shown — [TI MSPM0G3507-Q1 product page](https://www.ti.com/product/MSPM0G3507-Q1)
- TI describes the -Q1 as "functional-safety compliant, with systematic capability up to ASIL B" (search snippet of the TI product page) — [TI MSPM0G3507-Q1 product page](https://www.ti.com/product/MSPM0G3507-Q1)
- Sibling -Q1 parts exist: MSPM0G3506-Q1 and MSPM0G3505-Q1 — [TI MSPM0G3506-Q1](https://www.ti.com/product/MSPM0G3506-Q1); [TI MSPM0G3505-Q1](https://www.ti.com/product/MSPM0G3505-Q1)
- DigiKey M0G3507QPTRQ1 (48-LQFP 7x7, AEC-Q100): $3.11 at 1, $2.33 at 10, $2.01 at 50, $1.91 at 100, $1.75 at 500; "In-Stock: 0"; "1,000 expected in stock on 16-Dec-2027"; 26-week lead; Active (DigiKey page, 2026-11-18) — [DigiKey M0G3507QPTRQ1](https://www.digikey.com/en/products/detail/texas-instruments/M0G3507QPTRQ1/23331374)
- DigiKey M0G3507QRHBRQ1 (32-VQFN 5x5, AEC-Q100): $2.91 at 1, $2.17 at 10, $1.87 at 50; "In-Stock: 0"; "3,000 expected in stock on 27-May-2027"; Active (DigiKey page, 2026-11-18). A search snippet showed $2.25 for the same part; the page figure is the one to trust. — [DigiKey M0G3507QRHBRQ1](https://www.digikey.com/en/products/detail/texas-instruments/M0G3507QRHBRQ1/24394786)
- Both -Q1 listings offer Cut Tape pricing from quantity 1, so single-unit purchase is allowed when stock exists — [DigiKey M0G3507QPTRQ1](https://www.digikey.com/en/products/detail/texas-instruments/M0G3507QPTRQ1/23331374)

MSPM0G3519 / MSPM0G3518 (catalog)
- Cortex-M0+ 80 MHz; up to 512 KB dual-bank flash with address swap for OTA, ECC; 16 KB data-flash bank with ECC; 128 KB SRAM (Bank 0 64 KB ECC/parity retained to STANDBY, Bank 1 64 KB retained to STOP); 2 CAN-FD controllers; 7 UART, 3 I2C, 3 SPI (one to 32 Mbit/s); 9 timers / up to 28 PWM (2x 16-bit GP with QEI, 4x 16-bit GP STANDBY-capable, 1x 32-bit GP, 2x 16-bit advanced with up to 12 PWM); two WWDT and one IWDT; 2x 12-bit 4 Msps ADC, up to 27 channels; -40 to 125 C; 1.62 to 3.6 V; status Active; USB not listed; feature list says "5-V-tolerant I/Os" and the page names two 5 V-tolerant open-drain IOs — [TI MSPM0G3519 product page](https://www.ti.com/product/MSPM0G3519)
- Packages: VQFN-32 RHB (0.5 mm), VQFN-48 RGZ (0.5), LQFP-48 PT (0.5), LQFP-64 PM (0.5), LQFP-80 PN (0.5), LQFP-100 PZ (0.5), NFBGA-100 ZAW (0.8), DSBGA-42 YCJ (0.35) — [TI MSPM0G3519 product page](https://www.ti.com/product/MSPM0G3519)
- Datasheet title "MSPM0Gx51x Mixed-Signal Microcontrollers With CAN-FD Interface", SLASFA2C "NOVEMBER 2024 - REVISED SEPTEMBER 2026"; the word "USB" does not appear anywhere in the datasheet text — [SLASFA2C datasheet PDF](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf)
- Device comparison table: 64-pin and larger orderables (MSPM0G3519SPMR LQFP-64, SPZR LQFP-80, SZAWR nFBGA-100 and the 100-pin LQFP) list 2 CAN-FD and 7 UART / 3 I2C / 3 SPI, but the 48-pin orderables MSPM0G3519SPTR (LQFP-48) and MSPM0G3519SRGZR (VQFN-48) list only 1 CAN-FD and 6 UART / 3 I2C / 2 SPI — [SLASFA2C datasheet, Table 5-1](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf)
- Timer instances in the G3519 datasheet: TIMA0, TIMA1, TIMG0, TIMG6, TIMG7, TIMG8, TIMG9, TIMG12, TIMG14; "When using the STANDBY1 policy for STANDBY, only specific peripherals (TIMG0, TIMG8, TIMG9, TIMG14, and RTC) are clocked" — [SLASFA2C datasheet](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf)
- SPI chip selects: SPI0, SPI1 and SPI2 each expose CS0..CS3 in the pin mux — [SLASFA2C datasheet](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf)
- Data flash bank: 16 KB, ECC corrected, at 0x41D0.0000-0x41D0.3FFF; "A dual bank of non-volatile flash memory (up to 256kB/512kB total) and a separate data flash bank (16kB)"; "Up to 100,000 program/erase cycles on the 32 selected sectors of the flash memory, with up to 10,000 program/erase cycles on the remaining flash memory"; 1 kB sectors — [SLASFA2C datasheet](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf)
- Nomenclature: "351 = 2x ADC, 3x COMP, 2x CAN-FD"; "8 = 256KB", "9 = 512KB"; "T = Small reel, R = Large reel" — [SLASFA2C datasheet, Table 10-1](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf)
- DigiKey lists MSPM0G3518SPNR (256 KB; snippet called it 64-LQFP, but the datasheet's PN code is the 80-pin LQFP, so the snippet package is suspect) — [DigiKey MSPM0G3518SPNR](https://www.digikey.com/en/products/detail/texas-instruments/MSPM0G3518SPNR/27687176)
- LaunchPad LP-MSPM0G3519: DigiKey $27.49, 0 in stock, 12-week lead (search snippet); Mouser $26.49 (search snippet) — [DigiKey LP-MSPM0G3519](https://www.digikey.com/en/products/detail/texas-instruments/LP-MSPM0G3519/27685909); [Mouser LP-MSPM0G3519](https://www.mouser.com/en/ProductDetail/Texas-Instruments/LP-MSPM0G3519?qs=jcD%2FCkGBYeN%2Bw%2FB757QXjQ%3D%3D)

MSPM0G3519-Q1 / MSPM0G3518-Q1 (automotive)
- AEC-Q100 Grade 1 (-40 to 125 C); 512 KB dual-bank flash + 16 KB data flash, 128 KB SRAM; 2 CAN-FD; 9 timers / 28 PWM; interfaces CAN-FD, I2C, LIN, SPI, UART (no USB); packages LQFP-100 PZ, LQFP-80 PN, LQFP-64 PM, LQFP-48 PT, VQFN-48 RGZ wettable flank, VQFN-32 RHB wettable flank, all 0.5 mm; status ACTIVE; datasheet Rev B dated Oct 28, 2025 — [TI MSPM0G3519-Q1 product page](https://www.ti.com/product/MSPM0G3519-Q1)
- DigiKey M0G3519QRGZRQ1 (48-VQFN 7x7 wettable flank, 512 KB / 128 KB, AEC-Q100): $4.87 at 1, $3.69 at 10, $3.22 at 50, $3.07 at 100, $2.66 at 500; 2,115 in stock; 26-week lead; Active (DigiKey page, 2026-11-18) — [DigiKey M0G3519QRGZRQ1](https://www.digikey.com/en/products/detail/texas-instruments/M0G3519QRGZRQ1/27574131)
- Mouser also lists M0G3519QRGZRQ1 in the "MSPM0G3519-Q1" series, with a PCN dated 2026-05-21 attached (search snippet) — [Mouser M0G3519QRGZRQ1](https://www.mouser.com/ProductDetail/Texas-Instruments/M0G3519QRGZRQ1?qs=PBDs2xEllI9%2F9%2BG%2F9TUuiw%3D%3D)
- DigiKey lists M0G3518QPMRQ1 (64-LQFP 10x10, 256 KB, automotive, Active); price and stock not captured — [DigiKey M0G3518QPMRQ1](https://www.digikey.com/en/products/detail/texas-instruments/M0G3518QPMRQ1/27574091)
- TI's automotive white paper header names MSPM0G3106-Q1, G3107-Q1, G3506-Q1, G3507-Q1, G3518-Q1 and G3519-Q1 as the covered automotive parts — [SPRADP9 HTML view](https://www.ti.com/document-viewer/lit/html/spradp9)

USB on MSPM0 (which parts have it)
- MSPM0G5187: one USB 2.0 full-speed (12 Mbps) device and host, crystal-less device operation, up to 8 bidirectional endpoints; 128 KB dual-bank flash + 8 KB data flash; 32 KB SRAM; four timers / 14 PWM; one 12-bit 1.6 Msps ADC; -40 to 125 C; rating "Catalog" (no -Q1 mentioned); CAN not mentioned anywhere on the page; packages LQFP-64 PM, LQFP-48 PT, VQFN-48 RGZ, VQFN-32 RHB (0.5 mm) and smaller; datasheet Rev B dated Mar 3, 2026 — [TI MSPM0G5187 product page](https://www.ti.com/product/MSPM0G5187)
- TI application note "USB Design with MSPM0 MCUs" (SDAA280, March 2026) exists — [SDAA280](https://www.ti.com/lit/an/sdaa280/sdaa280.pdf)
- DigiKey MSPM0G5187SPMR (64-LQFP): $2.99 at 1, 0 in stock, 1,000 expected 05-Jan-2027, 26-week lead (search snippet) — [DigiKey MSPM0G5187SPMR](https://www.digikey.com/en/products/detail/texas-instruments/MSPM0G5187SPMR/28721540)
- A TI E2E thread titled "MSPM0G5117: USB vendor ID and Product ID" indicates a G5117 USB sibling exists (forum, not verified on a product page) — [TI E2E](https://e2e.ti.com/support/microcontrollers/arm-based-microcontrollers-group/arm-based-microcontrollers/f/arm-based-microcontrollers-forum/1679348/mspm0g5117-usb-vendor-id-and-product-id-for-mspm0-microcontrollers)

### Inferences
- For this board, the MSPM0G3507 LQFP-48 (or -Q1 M0G3507QPTRQ1) covers every peripheral need: one CAN-FD (classic 500 kbit/s is a subset), SPI0 with four hardware chip selects for the DRV8908-Q1 chain plus spares, 22 PWM-capable timer channels (four 2-channel TIMG timers could each own one gauge, or TIMA0's four channels could), a 12-bit ADC for the 12 V divider, and 44 GPIOs. The only miss is USB, so budget a UART-to-USB bridge (see Gaps).
- The MSPM0G3519 is the better pick if you want a dedicated 16 KB data-flash bank for calibration (it keeps calibration out of the code bank and simplifies EEPROM emulation), the extra timers (9 vs 7) for future microstepping of four motors, and the second CAN-FD, but only in the 64-pin LQFP or larger; the 48-pin G3519 packages drop to one CAN-FD and two SPIs per the datasheet comparison table.
- No MSPM0 I could find pairs CAN-FD with USB; the G5187 trades CAN for USB. If on-chip USB is a hard requirement there is no single-MCU MSPM0 answer in November 2026.
- Timer jitter: hardware timers running from the 80 MHz PLL give 12.5 ns resolution; 1800 steps/s per motor is far below any timer limit. Any jitter would come from firmware, not silicon.
- The -Q1 stock situation inverts the obvious choice: the G3507-Q1 LQFP-48 is backordered to Dec 2027, while the G3519-Q1 VQFN-48 is in stock in quantity. If AEC-Q100 is a must, the in-stock paths today are M0G3519QRGZRQ1 (VQFN-48, 1 CAN-FD in that package) or M0G3518QPMRQ1 (LQFP-64, 256 KB, 2 CAN-FD, price not captured). If a catalog part is acceptable (same -40 to 125 C silicon, no AEC paperwork), MSPM0G3507SPTR / SPMR are in stock.
- Flash endurance for calibration: 1 kB sectors and 32 high-endurance (100k-cycle) sectors are ample for calibration data written a few hundred times over the car's life, even without the G3519's data bank.

### Gaps
- I could not open a DigiKey or Mouser product page for the catalog MSPM0G3519SPMR (LQFP-64) or MSPM0G3519SPTR (LQFP-48); searches returned only the LaunchPad and the -Q1 VQFN. Price and stock for the catalog G3519 in LQFP are unconfirmed.
- Price and stock for M0G3518QPMRQ1 (64-LQFP -Q1) and any G3519-Q1 LQFP orderable (M0G3519QPMRQ1 / QPTRQ1) were not found; the latter two returned no distributor hits at all, so they may not be stocked.
- The exact list of SHUTDOWN-wake-capable pins is in the datasheet signal-description table; the text dump flags PA0, PA1, PA10, PA11, PA20, PA23, PB10 and PB17 with "wake up from SHUTDOWN", but verify against the formatted table before pinning the board.
- Whether TI publishes a 105 C-only (cheaper) grade: no, the datasheet nomenclature lists only the "S" -40 to 125 C code, so there is no 105 C variant to choose.

## Key question 2: MSPM0 toolchain for a small shop (SDK, CCS Theia, SysConfig, Arduino, PlatformIO, Zephyr, debugger cost)

### Takeaway
The official path is free: MSPM0 SDK v2.12.0 (Nov 10, 2026) plus CCS v21 (Theia-based, no license fee) plus SysConfig, with the $25.70 LP-MSPM0G3507 LaunchPad doubling as an XDS110 debugger for a custom 3.3 V board. Zephyr is upstream for both LaunchPads with CAN-FD, PWM, SPI and ADC drivers; Arduino support exists only as two tiny community cores (no CAN, one of them AI-generated, zero stars); PlatformIO has no MSPM0 platform at all.

### Cited Findings
- MSPM0 SDK v2.12.0 (build 2.12.0.8) released Nov 10, 2026 for Windows, Linux, macOS; separate MSPM0 Zephyr SDK v1.00.00.02 released Oct 30, 2026 including Zephyr v4.4.0 and OpenOCD v0.12.0; SysConfig GUI configures pins, peripherals, clock tree and NONMAIN flash with code generation for all DriverLib peripherals; FreeRTOS supported; middleware includes EEPROM emulation, a custom bootloader, and motor-control libraries for brushed DC, stepper, sensored/sensorless FOC; MCAN (CAN-FD) code examples included; downloads require a one-minute export approval; no price listed — [TI MSPM0-SDK tool page](https://www.ti.com/tool/MSPM0-SDK)
- TI mirrors the SDK on GitHub as TexasInstruments/mspm0-sdk — [GitHub mspm0-sdk](https://github.com/TexasInstruments/mspm0-sdk)
- Code Composer Studio v21.0.1 released Aug 24, 2026, "based on Theia IDE framework"; installers for Windows, Linux, macOS (native Arm build for macOS); Windows 32-bit not supported — [TI CCSTUDIO tool page](https://www.ti.com/tool/CCSTUDIO)
- CCS licensing: "there is no license fee associated with Code Composer Studio"; users "are free to download and install it without having to purchase a license" — [CCS 20.1 user guide](https://software-dl.ti.com/ccs/esd/documents/users_guide_ccs_20.1.0/ccs_overview.html)
- EEPROM emulation: the SDK ships Type A (large data blocks, SRAM buffer, default flash address 0x1000 using two sectors) and Type B (small variables, 32-bit data with 16-bit identifier) libraries — [MSPM0 EEPROM Emulation Library Overview](https://software-dl.ti.com/msp430/esd/MSPM0-SDK/latest/docs/english/middleware/eeprom/EEPROM_Library_Overview.html); app notes [SLAAE58](https://ti.com/lit/slaae58), [SLAAEN2](https://edgeworker.ti.com/lit/pdf/slaaen2), [SLAAEN3](https://edgeworker.ti.com/lit/pdf/slaaen3)
- Forum report (TI E2E, user post, not TI guidance): the Type B init function formats the flash area by default and can wipe saved data at power-up unless modified — [TI E2E thread](https://e2e.ti.com/support/microcontrollers/msp-low-power-microcontrollers-group/msp430/f/msp-low-power-microcontroller-forum/1652865/mspm0g3519-eeprom-emulation-init-issue)
- Arduino: no TI announcement or official core found. Community core tako0910/arduino-mspm0 installs via a Boards Manager URL, supports LP-MSPM0C1104 and LP-MSPM0G3507, provides GPIO, PWM, UART, controller-only I2C and SPI, no CAN, uploads via OpenOCD over SWD/XDS110, has no releases, 0 stars, and its README says it was "primarily developed by Codex (GPT-5.4)" with other AI models — [GitHub tako0910/arduino-mspm0](https://github.com/tako0910/arduino-mspm0)
- Second community core sckulkarni246/arduino-mspm0 is a self-described work in progress targeting MSPM0G3507 that only builds; upload needs a separate BSL step (search snippet of the repo) — [GitHub sckulkarni246/arduino-mspm0](https://github.com/sckulkarni246/arduino-mspm0)
- PlatformIO: a community forum post asks for MSPM0 support and notes the series is not included — [PlatformIO Community](https://community.platformio.org/t/appreciation-and-inquiry-about-mspm0-series-support/45091); GitHub issue #5040 (Dec 2024 - Jan 2025) concerns a "custom made platform-timspm0" that the reporter confirmed is "not an official public platform"; no repo link given — [platformio-core issue 5040](https://github.com/platformio/platformio-core/issues/5040)
- Zephyr upstream board lp_mspm0g3507 lists on-chip drivers for ADC12, CAN-FD (ti,mspm0-canfd), clock/PLL, comparator, counter, CRC, AES, DAC, DMA, flash controller, GPIO, OPAMP, pinctrl, PWM (ti,mspm0-timer-pwm), VREF, TRNG, RTC, UART, SPI, timers, watchdog; I2C is not in the feature table; flashing via OpenOCD built from the openocd-org repo (west flash --openocd ...) or J-Link; docs built from main with 4.5.0 / 4.4.0 / 3.7.0 LTS also offered — [Zephyr lp_mspm0g3507 board doc](https://docs.zephyrproject.org/latest/boards/ti/lp_mspm0g3507/doc/index.html)
- Zephyr upstream board lp_mspm0g3519 lists ADC, CAN-FD, PWM, SPI, flash controller, UART, DAC, DMA, RTC, watchdogs; I2C again not listed; OpenOCD or J-Link flashing — [Zephyr lp_mspm0g3519 board doc](https://docs.zephyrproject.org/latest/boards/ti/lp_mspm0g3519/doc/index.html)
- TI published application note SLUUDI9 (February 2026) on using Zephyr with MSPM0, including Cortex-Debug in VS Code (search result; TI China mirror) — [SLUUDI9](https://www.ti.com.cn/document-viewer/cn/lit/html/SLUUDI9/GUID-1412D7A7-59F4-4EFD-99D6-32A760CEF3CE)
- TI E2E (forum): a TI engineer described a "piecemeal release of Zephyr support for MSPM0G3507"; a later post says the project moved from msp-ti/zephyr to TexasInstruments/msp-zephyr; one user reported a branch that left the chip inoperable and lacked PWM — [TI E2E Zephyr status thread](https://e2e.ti.com/support/microcontrollers/arm-based-microcontrollers-group/arm-based-microcontrollers/f/arm-based-microcontrollers-forum/1591482/mspm0g3507-zephyr-on-mspm03507-current-status); [TI E2E LP-MSPM0G3507 Zephyr thread](https://e2e.ti.com/support/microcontrollers/msp-low-power-microcontrollers-group/msp430/f/msp-low-power-microcontroller-forum/1406107/lp-mspm0g3507-rtos-zephyr-support)
- LaunchPad as external debugger: "The XDS110-ET debug probe on the LaunchPad development kit can interface to most Arm Cortex-M devices, not just the onboard target"; use the J102 10-pin Cortex-M connector and cable, remove the J101 isolation jumpers (RST, TMS, TCK, TDO, TDI); "The XDS110-ET outputs only 3.3V JTAG signals"; JP102 can source 3.3 V to the target; "EnergyTrace functionality is not available when programming an external target" — [SLAU873 LP-MSPM0G3507 User's Guide, section 2.3.6](https://www.ti.com/lit/pdf/slau873)
- LP-MSPM0G3507 price: $25.70 at DigiKey, 12-week lead (search snippet) — [DigiKey LP-MSPM0G3507](https://www.digikey.com/en/products/detail/texas-instruments/LP-MSPM0G3507/20512419)
- Standalone probes at DigiKey (search snippets): LP-XDS110 $54.04, LP-XDS110ET $74.11, TMDSEMU110-U XDS110 $240.12 — [DigiKey LP-XDS110](https://www.digikey.com/en/products/detail/texas-instruments/LP-XDS110/21737551); [DigiKey TMDSEMU110-U](https://www.digikey.com/en/products/detail/texas-instruments/TMDSEMU110-U/296-46954-ND/7104516)
- TI quick reference: LaunchPads "have embedded XDS-110 circuitry on board and can be used as programmers if needed"; MSPM0 "can take advantage of the broader Arm" ecosystem; SysConfig "can be used as a standalone program with IAR" and Keil — [SLAAE70 MSPM0 Quick Reference Guide](https://www.ti.com/lit/pdf/slaae70)
- Keil/Arm also lists the LP-MSPM0G3507 board (CMSIS pack) — [keil.arm.com board page](https://www.keil.arm.com/boards/texasinstruments-lp-mspm0g3507-8cc9175)

### Inferences
- Porting the Arduino-ESP32 bench firmware will be a rewrite onto TI DriverLib (C) or Zephyr (C), not an Arduino-core port; neither community Arduino core has CAN, which is the heart of this board.
- Zephyr is the most "portable" high-level option: its CAN, SPI, PWM and ADC drivers cover the whole peripheral list, and Zephyr's C API is closer to the Arduino style of thinking than raw DriverLib, but expect to build OpenOCD from source and to track TI's msp-zephyr repo for fixes.
- Debugger cost is effectively the $25.70 LaunchPad; a custom board only needs a 10-pin 0.05-inch Cortex-M SWD header and must run at 3.3 V, which it will.

### Gaps
- Whether CCS v21 officially supports XDS110 is not stated on the tool page (it only excludes XDS510); it is implied by the LaunchPad guides but I did not find an explicit CCS v21 statement.
- The current state of the TexasInstruments/msp-zephyr repo (branch, Zephyr version, PWM status) was not checked directly; the upstream Zephyr docs are the stronger source.
- No MSPM0 USB device stack is listed in the SDK page summary; since the CAN parts lack USB this is moot for this design.

## Key question 3: TI reference designs or app notes for gauge-stepper (X27-type) clusters using DRV8908-Q1 with an MSPM0 or MSP430 host

### Takeaway
I found no TI reference design (TIDA) that drives instrument-cluster gauge steppers with a DRV8908-Q1 and an MSPM0 or MSP430 host; the DRV8908-Q1 product page lists no reference designs at all and targets HVAC flap motors. What does exist is TI's MSPM0 stepper library (DRV8889-Q1 / DRV8411A examples) and an app brief on PWM-driven H-bridge stepping, plus the DRV89xx-Q1EVM whose onboard MSP430G2553 you are already holding in reset.

### Cited Findings
- DRV8908-Q1 product page: "Reference designs: none listed"; EVM description cites "control of heating, ventilation, and airconditioning (HVAC) flap"; datasheet summary says the device can drive "brushed-DC (BDC) motors or stepper motors"; 4.5 to 32 V operating (40 V abs max); 5 MHz 16-bit SPI with daisy-chain; supports 3.3 V logic; 8 half-bridges; HTSSOP-24 (PWP); -40 to 125 C; "AEC-Q100 qualified" without a stated grade; no instrument-cluster application named — [TI DRV8908-Q1 product page](https://www.ti.com/product/DRV8908-Q1)
- DRV89xx-Q1EVM User's Guide (SLVUBM7): covers DRV8912-Q1EVM and DRV8908-Q1EVM; "The major blocks of the DRV89xx-Q1EVMs include the DRV89xx-Q1EVM, the MSP430G2553 microcontroller (MCU), the LM9036QMX-3.3/NOPB 3.3-V LDO regulator, and the USB communication"; "The S1 switch is configured to reset the MSP430G2553 MCU. By moving the J2 jumper to the alternate" position; GUI sends UART commands received by the MSP430G2553; the GUI controls "brushed DC motors; LED or resistor load" — [SLVUBM7 DRV89xx-Q1EVM User's Guide](https://www.ti.com/lit/pdf/slvubm7)
- TI technical article "Moving the Needle on Automotive Clusters": modern clusters are MCU-driven with stepper motors moving the needles and the MCU reading vehicle data over CAN; "The MCU required for both the analog cluster and simpler hybrid cluster typically has integrated CAN interfaces and stepper motor drivers" — [SSZT787](https://www.ti.com/lit/pdf/sszt787)
- TI application brief "Optimized H-Bridge Driver Control for Stepper and ..." (SLAAE97A): contrasts basic PWM-interface drivers (low precision) with STEP-interface drivers with microstepping; notes an MSPM0L13xx "can generate up to eight PWM signals, and as a result, can drive two stepper motors at the same time" — [SLAAE97A](https://www.ti.com/lit/ab/slaae97a/slaae97a.pdf)
- MSPM0 Motor Control application note (SPRAD34B): stepper library with a hardware abstraction layer and motor-driver module layer, DRV8889-Q1 as the example driver; table lists LP-MSPM0G3507 with SPI support — [SPRAD34B](https://www.ti.com/lit/an/sprad34b/sprad34b.pdf)
- MSP-MOTOR-CONTROL: "Complete software and evaluation ecosystem for MSPM0 MCU motor control applications"; stepper support for "DRV84xx integrated drivers for full/half stepping and DRV88xx intelligent drivers for up to 1/256 microstepping" — [TI MSP-MOTOR-CONTROL](https://www.ti.com/tool/MSP-MOTOR-CONTROL)
- DRV8889-Q1EVM page lists MSPM0G3507 as a supported MCU and LP-MSPM0G3507 as supported hardware; the SDK's prebuilt DRV8889-Q1 GUI firmware example is built for LP-MSPM0L1306 and marked "N" for LP-MSPM0G3507 (search snippets of TI pages) — [TI DRV8889-Q1EVM](https://www.ti.com/tool/DRV8889-Q1EVM); [MSPM0 SDK Examples Guide](https://software-dl.ti.com/msp430/esd/MSPM0-SDK/2_04_00_06/docs/english/sdk_users_guide/doc_guide/doc_guide-srcs/examples_guide.html)
- Related but off-topic TI designs: TIDA-01628 is an instrument-cluster power and driver-notification (audio) design with no stepper content — [TIDA-01628](https://ti.com/tool/TIDA-01628); PMP21669 is an instrument-cluster power-supply design (5 V / 3.3 V / 1.2 V) about 2,800 days old — [PMP21669](https://www.ti.com/tool/PMP21669); TIDA-010265 is a 750 W inverter design that happens to list MSPM0G3505-Q1 — [TIDA-010265](https://www.ti.com/tool/TIDA-010265)
- MSP430-hosted stepper designs TI does publish (none for clusters, none with DRV89xx): TIDA-00872 (DRV8711 + MSP430G2553), TIDA-00111 (DRV8818 + MSP430), TIDA-00830 (DRV8880 + MSP430F2617) — [TIDA-00111](https://www.ti.com/tool/TIDA-00111); [TIDA-00830](https://www.ti.com/tool/TIDA-00830); [TIDUBB3](https://ti.com/lit/pdf/tidubb3)
- TI's generic instrument-cluster solution URL returned HTTP 404 — [ti.com/solution/automotive-instrument-cluster](https://www.ti.com/solution/automotive-instrument-cluster)

### Inferences
- The DRV8908-Q1 + MSPM0 pairing is not a TI-published topology, so expect to write the SPI register sequencing for full/half stepping yourself (the bench ESP32 code already does this, and TI's SPI spec of 5 MHz comfortably covers the planned 1 MHz).
- TI's own stepper library targets STEP/DIR drivers (DRV8889-Q1) rather than SPI-register H-bridge arrays like the DRV8908-Q1, so the library's HAL would need a new driver module to be reused.
- The EVM's MSP430G2553 runs at 3.3 V from an onboard LDO, confirming the DRV8908-Q1 SPI side is a 3.3 V domain, which matches MSPM0 I/O directly.

### Gaps
- A search hit titled "MSPM0 Gauge L2 Solution Guide" (SLAAEF5B) appeared; "gauge" in TI's MSPM0 context almost certainly means battery fuel gauging, not instrument gauges, and I did not open it to confirm.
- I did not search TI's TIDA library with a filter for "instrument cluster"; a cluster TIDA with a different driver (for example a dedicated gauge driver IC) may exist and was not found by keyword search.

## Key question 4: Larger TI families (C2000, Sitara AM26x, Hercules TMS570, MSP430) - keep or reject

### Takeaway
All four are poor fits: C2000 F280015x-Q1 has two CANs but no USB, a non-Arm C28x core and 3x the price; Sitara AM263x/AM261x ship only in 256- to 324-ball BGAs; Hercules TMS570LS0432 is a $14 lockstep safety MCU with classic-CAN-only DCAN, LQFP-100 and no USB; MSP430 has no on-chip CAN at all.

### Cited Findings
- C2000 TMS320F2800157-Q1: dual C28x cores in lockstep at 120 MHz, 256 KB ECC flash, 36 KB RAM, "2 total, one DCAN (CAN 2.0) and one MCAN (CAN FD)", USB: No, 14 ePWM channels (4 high-resolution), -40 to 125 C (S/Q) or -40 to 150 C (E), rating Automotive (grade 0 and 1 in title), packages HTQFP-48, LQFP-64, LQFP-80, VQFN-32; price not shown; only "Multiple low-power mode (LPM) support" — [TI TMS320F2800157-Q1](https://www.ti.com/product/TMS320F2800157-Q1)
- DigiKey F2800157QPMQ1 (64-LQFP 10x10): $8.21 at 1, $6.35 at 10, $5.37 at 100; 1,530 in stock; 20-week lead (search snippet) — [DigiKey F2800157QPMQ1](https://www.digikey.com/en/products/detail/texas-instruments/F2800157QPMQ1/22077484); LAUNCHXL-F2800157 $52.43 (search snippet) — [DigiKey LAUNCHXL-F2800157](https://www.digikey.com/en/products/detail/texas-instruments/LAUNCHXL-F2800157/21298458)
- C2000 F28003x prices at DigiKey (search snippets): F280039CSPZ 100-LQFP $12.11; F280039CPZRQ1 (automotive) $13.24; F280039CSPN 80-LQFP $9.78; F280039CPNQ1 $10.45 — [DigiKey F280039CSPZ](https://www.digikey.com/en/products/detail/texas-instruments/F280039CSPZ/16186295); [DigiKey F280039CPNQ1](https://www.digikey.com/en/products/detail/texas-instruments/F280039CPNQ1/22255292)
- Sitara AM2634: 4x MCAN with CAN-FD; one package, NFBGA (ZCZ) 324 pins, 15x15 mm, 0.8 mm pitch; -40 to 105 C; "AEC-Q100 qualified"; price not shown — [TI AM2634](https://www.ti.com/product/AM2634)
- Sitara AM2612 (AM261x): one or two Cortex-R5F at 500 MHz, 1.5 MB RAM, 2x MCAN, USB 2.0 high-speed host/device, -40 to 125 C; packages all NFBGA (324, 304, 256, 293 balls; 0.5 to 0.8 mm pitch); the page says "AEC-Q100 qualified" while the product-details rating says "Catalog" (conflict) — [TI AM2612](https://www.ti.com/product/AM2612)
- Hercules TMS570LS0432: Cortex-R4F dual CPUs in lockstep up to 80 MHz, 384 KB program flash with ECC plus 16 KB flash for emulated EEPROM, 32 KB RAM with ECC, 2 DCAN (32 + 16 mailboxes), USB not listed, N2HET with 19 PWM channels, eQEP, -40 to 125 C, "Auto Q-100", single package 100-pin LQFP (PZ) 16x16 mm, TUV SUD IEC 61508 SIL 3 certificate; Active — [TI TMS570LS0432](https://www.ti.com/product/TMS570LS0432)
- DigiKey TMS5700432BPZQQ1R (100-LQFP 14x14, AEC-Q100): $14.43 at 1, $11.36 at 10, $9.76 at 100; 591 in stock; 26-week lead; Active (DigiKey page, 2026-11-18) — [DigiKey TMS5700432BPZQQ1R](https://www.digikey.com/en/products/detail/texas-instruments/TMS5700432BPZQQ1R/8106098)
- MSP430 and CAN (TI E2E forum answers by TI staff, not a product page): "there isn't 430 with integrated CAN hardware"; "the 430 doesn't have a CAN protocol controller, you need to get an external CAN controller, plus a separate transceiver"; TI recommends TCAN4550-Q1 (SPI CAN-FD controller + transceiver) or an MCP2515 — [TI E2E: does any MSP430 support CAN](https://e2e.ti.com/support/microcontrollers/msp-low-power-microcontrollers-group/msp430/f/msp-low-power-microcontroller-forum/1482603/msp430afe231-does-any-microcontroller-of-msp430-family-support-can-protocol); [TI E2E: MSP430 with CAN where is it](https://e2e.ti.com/support/microcontrollers/msp-low-power-microcontrollers-group/msp430/f/msp-low-power-microcontroller-forum/147830/msp430-with-can-where-is-it)

### Inferences
- One-line verdicts:
  - C2000 F2800157-Q1: reject. LQFP-64 at 0.5 mm is solderable and it has CAN-FD plus CAN 2.0 and Grade 1 parts in stock ($8.21), but there is no USB, the C28x core needs TI's proprietary compiler (no Zephyr, no Arduino), and it costs 2.5 to 3x an MSPM0 for motor-control horsepower this board cannot use.
  - Sitara AM263x / AM261x: reject. BGA-only (256 to 324 balls) violates the no-BGA constraint; AM2634 is also only rated to 105 C.
  - Hercules TMS570LS0432: reject. $14.43, LQFP-100 at 0.5 mm, classic CAN only, no USB, HALCoGen-centric safety toolchain; its lockstep R4F and SIL 3 certificate solve a problem a one-off hobby cluster does not have.
  - MSP430 (any, including FRAM FR parts): reject for this role. No on-chip CAN means adding a TCAN4550-Q1 or MCP2515 SPI controller, which costs more than moving to MSPM0 and adds a second SPI device competing with the DRV8908-Q1 chain. FRAM is attractive for calibration but not worth the CAN penalty.
- If a second TI family were ever justified it would be C2000 (same package class, in stock, automotive), not Hercules or Sitara.

### Gaps
- Non-automotive TMS320F2800157 (catalog) DigiKey price was not found; only the -Q1 (QPMQ1) was priced.
- Catalog TMS570LS0432PZ (non-Q) price not captured; the AEC-Q100 part was priced instead.
- I did not verify AM263x operating-temperature grade variants beyond the AM2634 page (105 C).

## Key question 5: MSPM0 low power - STANDBY and SHUTDOWN currents and GPIO wake

### Takeaway
At 25 C the MSPM0G3507 draws about 1.5 to 2 uA typical in STANDBY with the RTC running and 80 nA typical in SHUTDOWN; at 105 C those rise to about 8 to 9 uA (75 uA max) and 1.7 uA. Any GPIO can wake from STOP or STANDBY, and a subset of "Standard drive with wake" pins can wake from SHUTDOWN, so the MCU is a rounding error in a 1 mA whole-board sleep budget.

### Cited Findings
- MSPM0G3507 headline figures: RUN 101 uA/MHz (CoreMark), SLEEP 40 uA/MHz, STOP 190 uA at 4 MHz, STANDBY 1.5 uA with 32 kHz LFXT and RTC, SRAM, CPU state and registers retained, SHUTDOWN 80 nA with IO retained and IO wake-up — [TI MSPM0G3507 product page](https://www.ti.com/product/MSPM0G3507); [SLASEX6C datasheet features](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)
- MSPM0G3507 STANDBY table (VDD 3.3 V, RTC enabled, LFXT, STOPCLKSTBY=1): typ/max 1.4/3 uA at -40 C, 1.5/4 at 25 C, 4/40 at 85 C, 8/70 at 105 C, 16/100 at 125 C; with STOPCLKSTBY=0: 2/7 at -40, 2/7 at 25, 5/40 at 85, 9/75 at 105, 20/105 at 125 — [SLASEX6C datasheet, section 7.5.2](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)
- MSPM0G3507 SHUTDOWN (3.3 V, core regulator off), typical: 40 nA at -40 C, 80 nA at 25 C, 730 nA at 85 C, 1730 nA at 105 C, 4800 nA at 125 C — [SLASEX6C datasheet, section 7.5.3](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)
- MSPM0G3507 STOP2 (SYSOSC off, ULPCLK = 32 kHz LFCLK) typical 45 uA at -40 C, 47 uA at 25 C, 59 uA at 105 C — [SLASEX6C datasheet, section 7.5.2](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)
- Wake rules: "Peripheral interrupt events can wake the device from SLEEP, STOP, or STANDBY mode to the RUN mode. SHUTDOWN mode completely disables the internal core regulator ... and wake is only possible via" IOMUX wake pins, NRST and SWD; "Standard with Wake allows the I/O to wake up the device from the lowest low-power mode of SHUTDOWN. All I/O can be configured to wakeup the MCU from higher low-power modes. See section GPIO FastWake in the ... Technical Reference Manual" — [SLASEX6C datasheet, Table 6-1 note 2 and section 7.x power modes](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)
- The MCAN peripheral sits in power domain PD1 and is off in STANDBY and SHUTDOWN (listed as "OPT" in STOP, "OFF" in STANDBY), so CAN cannot itself wake the MCU from STANDBY; a transceiver wake output on a GPIO is needed — [SLASEX6C datasheet, peripheral power-domain table](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)
- Wake-up timing from SLEEP0/1/2 to RUN: 1.3 us, 15.2 us, 240 us typical; wake from STANDBY0 to RUN on the G3519 is listed at 11.4 us — [SLASEX6C](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf); [SLASFA2C](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf)
- MSPM0G3519 figures: STANDBY 1.7 uA at 32 kHz with RTC and SRAM retention, SHUTDOWN 92 nA with IO wake-up (product page); datasheet SHUTDOWN typical 57 nA at -40 C, 92 nA at 25 C, 566 nA at 85 C, 1335 nA at 105 C, 3988 nA at 125 C; STANDBY0 (STOPCLKSTBY=0, RTC) typ/max 2/5 uA at -40 C, 2.3/5 at 25 C, 6/40 at 85 C, 11/75 at 105 C, 29/105 at 125 C — [TI MSPM0G3519 product page](https://www.ti.com/product/MSPM0G3519); [SLASFA2C datasheet, sections 7.5.2-7.5.3](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf)
- MSPM0G3519 SRAM bank 0 (64 KB) is retained in STANDBY, bank 1 only to STOP — [TI MSPM0G3519 product page](https://www.ti.com/product/MSPM0G3519)
- LaunchPad EnergyTrace: the J101 3V3 jumper can be replaced by an ammeter to measure target current — [SLAU873](https://www.ti.com/lit/pdf/slau873)

### Inferences
- In the cabin range (-20 to +70 C) the MCU's STANDBY draw will sit between about 1.5 and 4 uA; the board's 1 mA budget will be set by the 12 V regulator quiescent current, the CAN transceiver standby current and the DRV8908-Q1 sleep current, not by the MCU.
- Because CAN wake is not available from STANDBY, plan to wake on a discrete input (ignition) or on the CAN transceiver's RXD/WAKE output routed to a wake-capable GPIO (TCAN1044V-Q1 and TCAN1042V-Q1 both offer a standby mode with remote wake).

### Gaps
- The formatted list of SHUTDOWN-wake-capable pins per package was not extracted cleanly from the PDF text; verify in the datasheet "Signal Descriptions" table (the dump suggests PA0, PA1, PA10, PA11, PA20, PA23, PB10, PB17 on the G3507).
- STANDBY0 vs STANDBY1 wake-time numbers for the G3507 were present in the table but did not extract legibly.

## Key question 6: Longevity - TI's product-longevity statements and the MSPM0-Q1 introduction state

### Takeaway
TI's published policy is 10 to 15 year typical life cycles with a seven-year no-sales test before an automotive part is even eligible for obsolescence, and TI's 2025 automotive white paper cites a 15-plus-year supply expectation for automotive MCUs; MSPM0G350x launched in 2023 and the G351x family in late 2024, so both are young, active products, but TI publishes no formal per-part longevity commitment for MSPM0-Q1.

### Cited Findings
- "TI's product life cycles are typically 10 to 15 years and often extend longer, consistent with many customers' requirements." A standard product is not eligible for obsolescence if "The product has had any sales within the last five years (seven years for automotive or high-reliability products)", or "has been in production for less than 10 years", or "has any current customer demand." No end-of-life notice period or last-time-buy window is stated on the page — [TI product life cycle page](https://www.ti.com/quality-reliability/quality/product-life-cycle.html)
- TI white paper SPRADP9 "MSPM0 MCU Advantages in Automotive Application" (March 2025): "Vehicle development cycles span 3-5 years, requiring chips to maintain 15+ years of stable supply"; "Automotive chips must maintain 10+ years of service with a failure rate below 1 FIT"; shows "TI Lehi Wafer Fab"; positions MSPM0 as "Tailored for medium-to-low-risk scenarios (ASIL A/B)"; development process "certified as compliant to ISO 9001 / IATF 16949 as assessed by Bureau Veritas"; its AEC-Q100 table lists "dashboards" among Grade 1 typical applications — [SPRADP9 PDF](https://www.ti.com/lit/pdf/spradp9)
- TI E2E (forum reply by TI staff): typical product life cycle 10 to 15 years; MSPM0 manufacturing "multi-sourced, leveraging TI's internal manufacturing and external foundries" — [TI E2E MSPM0G1507 longevity thread](https://e2e.ti.com/support/microcontrollers/arm-based-microcontrollers-group/arm-based-microcontrollers/f/arm-based-microcontrollers-forum/1344186/mspm0g1507-need-longevity-data-for-cortex-m0-series-microcontroller)
- Introduction dating: MSPM0G3507 datasheet first issued February 2023 — [SLASEX6C](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf); Mouser's MSPM0G350x / MSPM0G350x-Q1 new-product page shows "Published: 2023-12-28 | Updated: 2025-06-23" (search snippet) — [Mouser MSPM0G350x page](https://www.mouser.com/en/new/texas-instruments/ti-mspm0g350x-mcus/); MSPM0G3519 datasheet first issued November 2024 — [SLASFA2C](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf); MSPM0G3507-Q1 datasheet Rev C Sep 30, 2025 and MSPM0G3519-Q1 datasheet Rev B Oct 28, 2025 — [TI MSPM0G3507-Q1](https://www.ti.com/product/MSPM0G3507-Q1); [TI MSPM0G3519-Q1](https://www.ti.com/product/MSPM0G3519-Q1)
- All four parts show status ACTIVE on TI's product pages as of 2026-11-18 — [TI MSPM0G3507](https://www.ti.com/product/MSPM0G3507); [TI MSPM0G3519](https://www.ti.com/product/MSPM0G3519)
- MSPM0 new releases continue (G5187 datasheet Nov 2025 / Mar 2026; SDK 2.12.0 Nov 2026), indicating an actively invested family — [TI MSPM0G5187](https://www.ti.com/product/MSPM0G5187); [TI MSPM0-SDK](https://www.ti.com/tool/MSPM0-SDK)

### Inferences
- NRND risk for a 2023/2024-introduced automotive-grade family that TI is still expanding is low on TI's own criteria (less than 10 years in production and ongoing sales both block obsolescence). For a one-off board, the realistic risk is distributor stock gaps (already visible on the G3507-Q1), not discontinuation.

### Gaps
- TI does not publish a per-part "longevity program" document for MSPM0-Q1 analogous to some competitors' 10/15-year programs; the 15-year figure is in a marketing white paper, not a contractual statement.
- The exact market-introduction dates for the -Q1 orderables were not found (no press release located).

## Key question 7: 5 V tolerance and CAN-transceiver pairing (TJA1050 at 5 V vs TCAN1042-Q1 / TCAN1044-Q1 at 3.3 V logic)

### Takeaway
MSPM0 I/O is not 5 V tolerant except two open-drain pins (PA0/PA1 on the G3507, rated to 5.5 V), and every other pin is limited to VDD + 0.3 V (4.1 V absolute), so the bench TJA1050's 5 V RXD output needs level translation or replacement. The natural fix is a 3.3 V-logic transceiver: TCAN1042V-Q1 ($2.23) or TCAN1044V/AV-Q1 ($1.12 to $1.97) with a VIO pin that accepts 1.7 to 5.5 V logic.

### Cited Findings
- MSPM0G3507 I/O types: ODIO = 5 V tolerant open drain, SDIO = standard drive, HSIO = high speed, HDIO = high drive; "Two 5V-tolerant open drain IOs" — [SLASEX6C datasheet](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)
- Absolute maximum ratings: "VI Input voltage, Applied to any 5-V tolerant open-drain pins: -0.3 to 5.5 V"; "Applied to any common tolerance pins: -0.3 to VDD + 0.3 (4.1 MAX)"; VDD at the pin -0.3 to 4.1 V — [SLASEX6C datasheet, section 7.1](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)
- ODIO input thresholds: VIH 0.7 x VDD min, 5.5 V max; VIL -0.3 to 0.3 x VDD; the ODIO pins are PA0 and PA1 (LQFP-64 pins 1 and 2), muxed to UART0_TX/RX, I2C0_SDA/SCL, TIMA0_C0/C1 and the default BSL I2C; "For the 5V-tolerant open drain (ODIO), a pullup resistor is required to output high ... as the open drain IO only implement a low-side NMOS driver and no high-side PMOS driver" — [SLASEX6C datasheet, pin attributes and GPIO section](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)
- CAN_TX / CAN_RX on the G3507 are muxed on standard or high-speed pins (for example PA12/PA13 and PA26/PA27), not on the ODIO pins — [SLASEX6C datasheet, pin attributes](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)
- MSPM0G3519 has the same two 5 V-tolerant open-drain IOs and the same "Applied to any 5-V tolerant open-drain pins" abs-max wording — [SLASFA2C datasheet](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf); [TI MSPM0G3519 product page](https://www.ti.com/product/MSPM0G3519)
- DRV8908-Q1 SPI accepts 3.3 V logic (TI page: "supports 3.3 V logic") and the EVM runs its MSP430G2553 from a 3.3 V LDO — [TI DRV8908-Q1](https://www.ti.com/product/DRV8908-Q1); [SLVUBM7](https://www.ti.com/lit/pdf/slvubm7)
- TCAN1044A-Q1 family (page fetched at the TCAN1044V-Q1 URL): VCC 4.5 to 5.5 V; "TCAN1044AV I/O voltage range supports 1.7V to 5.5V" via the VIO pin (the V suffix adds VIO level translation); up to 8 Mbps (5 Mbps recommended for EMC); AEC-Q100 Grade 1; packages SOIC-8 (D), VSON-8 (DRB) 3x3 mm, SOT-23-THN (DDF); low-power standby with remote wake; price not shown — [TI TCAN1044V-Q1 page](https://www.ti.com/product/TCAN1044V-Q1)
- DigiKey prices (search snippets, quantity 1): TCAN1044VDRQ1 SOIC-8 $1.97, 390 in stock; TCAN1042VDRQ1 SOIC-8 $2.23, 2,365 in stock; TCAN1042HDRQ1 $2.33, 2,553 in stock; TCAN1044AVDRBRQ1 VSON-8 $1.12; TCAN1044AVDRQ1 out of stock / backorder — [DigiKey TCAN1044VDRQ1](https://www.digikey.com/en/products/detail/texas-instruments/TCAN1044VDRQ1/11310627); [DigiKey TCAN1042VDRQ1](https://www.digikey.com/en/products/detail/texas-instruments/TCAN1042VDRQ1/6572309); [DigiKey TCAN1042HDRQ1](https://www.digikey.com/en/products/detail/texas-instruments/TCAN1042HDRQ1/6572307); [DigiKey TCAN1044AVDRBRQ1](https://www.digikey.com/en/products/detail/texas-instruments/TCAN1044AVDRBRQ1/14835766)

### Inferences
- The TJA1050's RXD swings to 5 V, which exceeds the MSPM0's VDD + 0.3 V limit on the CAN_RX pin; a resistor divider or a 74LVC1G-type buffer would work, but swapping to a TCAN1042V-Q1 or TCAN1044V-Q1 with VIO tied to 3.3 V is cleaner, cheaper than a level shifter plus the NXP part, and keeps the whole board AEC-Q100. The "V" (VIO) suffix is the one to order; the plain TCAN1044-Q1 without V is a 5 V-logic device per TI's naming.
- The two ODIO pins are useful for a 5 V-domain UART or I2C (for example talking to a 5 V USB-UART bridge) but cannot drive high without a pull-up, so do not plan to use them for the speed-pulse output or LED.
- Twelve-volt discrete inputs must be conditioned to under 3.6 V (divider plus clamp), which the stated design already assumes.

### Gaps
- Mouser prices for the TCAN parts were not captured (DigiKey only).
- The TI page fetched at the TCAN1044V-Q1 URL described the TCAN1044A-Q1 family; the exact VIO range for the older non-A TCAN1044V-Q1 and TCAN1042V-Q1 should be read from their own datasheets (TCAN1042V is a VIO-pin part by TI's naming, but I did not open its datasheet).

## USB fallback cost (cross-cutting note)

### Takeaway
Because no CAN-FD MSPM0 has USB, the configuration/diagnostic port must be a UART plus an external USB bridge; TI does not make a mainstream USB-UART bridge, so this adds a third-party IC and a few passives, or a cheaper alternative is to expose the SWD/UART header and use the LaunchPad's XDS110 back-channel UART as the config port during bench work.

### Cited Findings
- LP-MSPM0G3507's XDS110-ET provides a USB back-channel UART to the target (UART0 with a configurable baud rate) alongside SWD, through the J101 isolation block signals RXD and TXD — [SLAU873](https://www.ti.com/lit/pdf/slau873)
- MSPM0G3507 has four UARTs, one with LIN/IrDA/DALI, three of which run in STANDBY — [SLASEX6C datasheet features](https://www.ti.com/lit/ds/symlink/mspm0g3507.pdf)

### Inferences
- The cost of the fallback is one USB-UART bridge IC (not researched here since TI does not offer one) plus a USB connector and ESD part, roughly in the same price band as the MCU itself, and one extra UART consumed on the MSPM0, which has UARTs to spare.

### Gaps
- Bridge IC pricing (FTDI, Silicon Labs, WCH) was outside the TI-only scope of this note.
