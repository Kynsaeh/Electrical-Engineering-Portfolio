# MSPM0G3519-Q1 follow-up: LQFP -Q1 availability, 48-pin peripheral subset, USB-UART bridge, debuggers

Research date: 2026-11-18. Follow-up to `texas_instruments.md` in this folder. All DigiKey figures marked "DigiKey page, 2026-11-18" were read from the DigiKey US product page on that date (USD, quantity 1, Cut Tape unless noted). Mouser US was tried once (search for M0G3519QPTRQ1) and timed out after 60 s; it was not retried, so there are no Mouser figures here. TI datasheet facts come from the PDF text of SLASFA2C (MSPM0G3519 catalog, "NOVEMBER 2024 - REVISED SEPTEMBER 2026") and SLASFA6B (MSPM0G3519-Q1, "NOVEMBER 2024 - REVISED OCTOBER 2025"), both downloaded from ti.com and converted with pdftotext. Bridge-chip datasheet facts come from PDF text of the manufacturer document named in each line; where only a distributor mirror could be reached, the mirror is named. Items marked "search snippet" were not opened and are approximate. "Not verified" means I could not reach a source and did not fill the gap from memory.

## Summary

1. LQFP -Q1 parts are buyable in ones today. The earlier "no distributor hits" result came from searching the marketing name; DigiKey lists the automotive parts only under TI's orderable names (M0G3519Q...). On 2026-11-18 DigiKey US had in stock: M0G3519QPTRQ1 LQFP-48 ($4.88, 1,206), M0G3519QPMRQ1 LQFP-64 ($4.82, 1,115), M0G3518QPTRQ1 LQFP-48 ($4.17, 975), M0G3518QPMRQ1 LQFP-64 ($4.65, 653), M0G3507QPMRQ1 LQFP-64 ($3.34, 179), M0G3506QPMRQ1 LQFP-64 ($3.21, 1,000), plus the LQFP-80/100 G3519-Q1 parts. Only M0G3507QPTRQ1 (LQFP-48) is still 0 in stock with a 16-Dec-2027 date. TI.com itself showed "Out of stock" for the three G3519-Q1 orderables I opened.
2. The 48-pin PT (LQFP-48) and RGZ (VQFN-48) parts keep all nine timer instances (TIMA0, TIMA1, TIMG0, TIMG6, TIMG7, TIMG8, TIMG9, TIMG12, TIMG14) with 22 capture/compare channel signals plus 6 complementary outputs on pins, SPI0 and SPI1 each with CS0-CS3 on pins, one CAN-FD (CAN0), 6 UARTs, 2 ADCs / 21 channels, 44 GPIO. Four independent step timers plus a speed-pulse PWM and a lamp PWM use six of nine instances and leave TIMA0 free. The -Q1 datasheet is a separate document (SLASFA6B) whose PT-column pin table parsed identically to the catalog one.
3. No single-channel USB-to-UART bridge that states AEC-Q100 in its own datasheet is stocked in ones. The best fit for a 105 C cabin is Microchip MCP2200T-E/SS: DigiKey lists it at -40 to 125 C, $2.61, 862 in stock, 20-SSOP at 0.65 mm pitch; caveat: the current datasheet (DS20002228E) still lists only the industrial grade, so the 125 C rating is distributor data until Microchip confirms. The AEC-Q100 version MCP2200T-E/MQVAO exists but is 3,300-piece reel only. FTDI FT4232HAQ is the only bridge whose datasheet says "automotive qualified for AEC temperature grade 2" (-40 to 105 C) and it is in stock ($8.30), but it is a quad high-speed part in a 64-pin QFN. ESD: TI TPD2E2U06QDBZRQ1 (SOT-23, -40 to 125 C, AEC-Q101, USB 2.0, $0.74, 143,138 in stock).
4. Debuggers: LP-MSPM0G3519 and LP-MSPM0G3507 are both 0 in stock (restock dates already passed); LP-MSPM0L1306 ($25.70, 103) and LP-MSPM0C1104 ($8.24, 75) are in stock and carry an XDS110-ET; LP-XDS110 ($54.04) is not kept in stock. Segger's supported-device list includes MSPM0G3519; J-Link EDU Mini is $73.92 at DigiKey (560 in stock, marked "Discontinued at DigiKey") and $76.00 at Segger's US shop (snippet), non-commercial use only.

Nothing here changes the MCU choice. If anything, the LQFP-48 -Q1 part being in stock removes the need to accept the VQFN-48.

## Gap 1: LQFP packages of the automotive MSPM0G35xx

### Takeaway
Six of the seven requested LQFP -Q1 orderables were in stock at DigiKey US in single-piece cut tape on 2026-11-18; M0G3507QPTRQ1 was the only one backordered. TI's own store showed the G3519-Q1 orderables out of stock, so DigiKey is the practical source.

### Cited findings
- DigiKey search for "MSPM0G3519-Q1" returns "Sorry, "MSPM0G3519-Q1" did not return any results"; the parts are listed under the orderable names below (DigiKey page, 2026-11-18) — [DigiKey search MSPM0G3519-Q1](https://www.digikey.com/en/products/result?keywords=MSPM0G3519-Q1)
- M0G3519QPMRQ1 (64-LQFP 10x10, 512 KB, Automotive, AEC-Q100, -40 to 125 C TA): $4.82 at 1, $3.658 at 10, $3.192 at 50, $3.0477 at 100, $2.80362 at 500; 1,115 in stock; 26-week lead; Active (DigiKey page, 2026-11-18) — [DigiKey M0G3519QPMRQ1](https://www.digikey.com/en/products/result?keywords=M0G3519QPMRQ1)
- M0G3519QPTRQ1 (48-LQFP 7x7, AEC-Q100, -40 to 125 C): $4.88 at 1, $3.697 at 10, $3.2232 at 50, $3.0764 at 100; 1,206 in stock; 26-week lead; Active (DigiKey page, 2026-11-18) — [DigiKey M0G3519QPTRQ1](https://www.digikey.com/en/products/result?keywords=M0G3519QPTRQ1)
- M0G3518QPMRQ1 (64-LQFP, 256 KB, AEC-Q100, -40 to 125 C): $4.65 at 1, $3.516 at 10, $3.0626 at 50, $2.9219 at 100, $2.5321 at 500; 653 in stock; 26-week lead; Active; no PCN listed (DigiKey page, 2026-11-18) — [DigiKey M0G3518QPMRQ1](https://www.digikey.com/en/products/detail/texas-instruments/M0G3518QPMRQ1/27574091)
- M0G3518QPTRQ1 (48-LQFP 7x7, AEC-Q100, -40 to 125 C): $4.17 at 1, $3.146 at 10, $2.7372 at 50, $2.6105 at 100, $2.39608 at 500; 975 in stock; 26-week lead; Active (DigiKey page, 2026-11-18) — [DigiKey M0G3518QPTRQ1](https://www.digikey.com/en/products/result?keywords=M0G3518QPTRQ1)
- M0G3507QPMRQ1 (64-LQFP, AEC-Q100, -40 to 125 C): $3.34 at 1, $2.502 at 10, $2.1662 at 50, $2.0623 at 100, $1.88622 at 500; 179 in stock; 26-week lead; Active (DigiKey page, 2026-11-18) — [DigiKey M0G3507QPMRQ1](https://www.digikey.com/en/products/result?keywords=M0G3507QPMRQ1)
- M0G3507QPTRQ1 (48-LQFP, AEC-Q100, -40 to 125 C): $3.11 at 1, $2.328 at 10, $2.0122 at 50, $1.9144 at 100, $1.74904 at 500; 0 in stock; "1,000 expected in stock on 16-Dec-2027"; 26-week lead; Active (DigiKey page, 2026-11-18) — [DigiKey M0G3507QPTRQ1](https://www.digikey.com/en/products/detail/texas-instruments/M0G3507QPTRQ1/23331374)
- M0G3506QPMRQ1 (64-LQFP, AEC-Q100, -40 to 125 C): $3.21 at 1, $2.405 at 10, $2.0808 at 50, $1.9802 at 100, $1.81006 at 500; 1,000 in stock; 39-week lead; Active (DigiKey page, 2026-11-18) — [DigiKey M0G3506QPMRQ1](https://www.digikey.com/en/products/result?keywords=M0G3506QPMRQ1)
- Other -Q1 orderables seen at DigiKey the same day: M0G3519QRGZRQ1 48-VQFN $4.87, 2,115 in stock; M0G3518QRGZRQ1 48-VQFN $4.16, 3,489; M0G3519QPNRQ1 80-LQFP 12x12 $5.02, 982; M0G3518QPNRQ1 80-LQFP $4.59, 1,000; M0G3519QPZRQ1 100-LQFP 14x14 $5.33, 1,000; M0G3518QPZRQ1 100-LQFP "not kept in stock", reel of 1,000 at $2.83206 only; M0G3519QRHBRQ1 32-VQFN $4.41, 0 in stock, 5,000 expected 22-Apr-2027; M0G3518QRHBRQ1 32-VQFN $3.97, 4,462; M0G3507QRGZRQ1 48-VQFN $3.29, 274 (DigiKey pages, 2026-11-18) — [M0G3519QRGZRQ1](https://www.digikey.com/en/products/result?keywords=M0G3519QRGZRQ1); [M0G3518QRGZRQ1](https://www.digikey.com/en/products/result?keywords=M0G3518QRGZRQ1); [M0G3519QPNRQ1](https://www.digikey.com/en/products/result?keywords=M0G3519QPNRQ1); [M0G3518QPNRQ1](https://www.digikey.com/en/products/result?keywords=M0G3518QPNRQ1); [M0G3519QPZRQ1](https://www.digikey.com/en/products/result?keywords=M0G3519QPZRQ1); [M0G3518QPZRQ1](https://www.digikey.com/en/products/result?keywords=M0G3518QPZRQ1); [M0G3519QRHBRQ1](https://www.digikey.com/en/products/detail/texas-instruments/M0G3519QRHBRQ1/27574107); [M0G3518QRHBRQ1](https://www.digikey.com/en/products/result?keywords=M0G3518QRHBRQ1); [M0G3507QRGZRQ1](https://www.digikey.com/en/products/result?keywords=M0G3507QRGZRQ1)
- A variant M0G3519AQPMRQ1 (64-LQFP, 512 KB, AEC-Q100) is also listed: $4.82 at 1, 1,000 in stock, 26-week lead, Active; DigiKey's page does not explain the "A" (DigiKey page, 2026-11-18) — [DigiKey M0G3519AQPMRQ1](https://www.digikey.com/en/products/detail/texas-instruments/M0G3519AQPMRQ1/28176530)
- The -Q1 datasheet explains it: Table 5-1 note (6) "M0G3519AQPMRQ1 device variant is configured for faster LFXT start-up timing" — [SLASFA6B, Table 5-1](https://www.ti.com/lit/ds/symlink/mspm0g3519-q1.pdf)
- Complete -Q1 orderable list from the automotive datasheet's device comparison table: M0G3518QPZRQ1, M0G3519QPZRQ1 (100 LQFP), M0G3518QPNRQ1, M0G3519QPNRQ1 (80 LQFP), M0G3518QPMRQ1, M0G3519QPMRQ1, M0G3519AQPMRQ1 (64 LQFP), M0G3518QPTRQ1, M0G3519QPTRQ1 (48 LQFP), M0G3518QRGZRQ1, M0G3519QRGZRQ1 (48 VQFN), M0G3518QRHBRQ1, M0G3519QRHBRQ1 (32 VQFN); all QUAL "Q"; note (5) "32 and 48-pin VQFN packages are available with wettable flanks" — [SLASFA6B, Table 5-1](https://www.ti.com/lit/ds/symlink/mspm0g3519-q1.pdf)
- TI product page: packages LQFP PZ-100 (16x16), PN-80 (14x14), PM-64 (12x12), PT-48 (9x9), VQFN RGZ-48 (7x7, wettable flank), RHB-32 (5x5, wettable flank), all 0.5 mm pitch; "AEC-Q100 Grade 1 (-40C to 125C)"; status ACTIVE; datasheet "MSPM0G351x-Q1 Automotive Mixed-Signal Microcontrollers With CAN-FD Interface datasheet (Rev. B)" dated Oct 28, 2025. The "Ordering & quality" tab rendered empty to my fetch (JavaScript) — [TI MSPM0G3519-Q1](https://www.ti.com/product/MSPM0G3519-Q1)
- TI.com part-details pages (opened anonymously): M0G3519QPTRQ1 "LQFP (PT) | 48", "1,000 | LARGE T&R", ACTIVE, "Out of stock", "Log in to view inventory", empty price table; M0G3519QPMRQ1 "LQFP (PM) | 64", same stock text; M0G3519QRGZRQ1 "VQFN (RGZ) | 48", "4,000 | LARGE T&R", "Out of stock". TI.com inventory for logged-in users was not checked — [TI part details QPTRQ1](https://www.ti.com/product/MSPM0G3519-Q1/part-details/M0G3519QPTRQ1); [QPMRQ1](https://www.ti.com/product/MSPM0G3519-Q1/part-details/M0G3519QPMRQ1); [QRGZRQ1](https://www.ti.com/product/MSPM0G3519-Q1/part-details/M0G3519QRGZRQ1)
- Mouser: one attempt timed out; not verified — [Mouser search](https://www.mouser.com/c/?q=M0G3519QPTRQ1)

## Gap 2: the 48-pin peripheral subset of MSPM0G3519 (PT and RGZ)

### Takeaway
Four independent step timers plus one PWM speed pulse fit easily in the 48-pin package. All nine timer instances reach pins in both PT and RGZ, and two SPI instances each have four hardware chip selects on pins. The 48-pin parts lose the second CAN-FD, one UART, one SPI, 6 ADC channels and 16 GPIO compared with the 64-pin part.

### Cited findings
- Datasheets: the catalog document is SLASFA2C, "MSPM0Gx51x Mixed-Signal Microcontrollers With CAN-FD Interface", covering MSPM0G3519/3518/1519/1518, "NOVEMBER 2024 - REVISED SEPTEMBER 2026". The automotive part has a separate document, SLASFA6B, "MSPM0G351x-Q1 Automotive Mixed-Signal Microcontrollers With CAN-FD Interface", covering MSPM0G3519-Q1/3518-Q1, "NOVEMBER 2024 - REVISED OCTOBER 2025" — [SLASFA2C](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf); [SLASFA6B](https://www.ti.com/lit/ds/symlink/mspm0g3519-q1.pdf)
- Device comparison table, 48-pin rows, identical in both documents: MSPM0G3519SPTR / M0G3519QPTRQ1 (48 LQFP, 0.5 mm, 9x9) and MSPM0G3519SRGZR / M0G3519QRGZRQ1 (48 VQFN, 0.5 mm, 7x7): FLASH/SRAM 512/128 KB, CAN 1, UART/I2C/SPI 6/3/2, ADC/CHAN 2/21, GPIO 44. 64-pin PM: CAN 2, 7/3/3, 2/27, GPIO 60. 80-pin PN: GPIO 74; 100-pin PZ: GPIO 94 — [SLASFA2C, Table 5-1](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf); [SLASFA6B, Table 5-1](https://www.ti.com/lit/ds/symlink/mspm0g3519-q1.pdf)
- Method for the pin-level items below: I parsed Table 6-2 "Pin Attributes" (columns RHB ZAW YCJ RGZ PT PM PN PZ) by column position from the pdftotext output, collecting every signal listed under each GPIO that has a PT (or RGZ) pin number. The parser captured 39 of the 44 PT GPIOs (PA0-PA28, PA31, PB14-PB20, PB24, PC29); five GPIO blocks were not captured, so per-instance channel counts could be slightly undercounted but no instance could be missing that is listed below. Running the same parser on the -Q1 datasheet's Table 6-2 gave an identical PT result — [SLASFA2C, Table 6-2](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf); [SLASFA6B, Table 6-2](https://www.ti.com/lit/ds/symlink/mspm0g3519-q1.pdf)
- Timers on PT pins (same set on RGZ): TIMA0 C0, C1, C2, C3 and C0N, C1N, C2N, C3N; TIMA1 C0, C1, C0N, C1N; TIMG0 C0, C1; TIMG6 C0, C1; TIMG7 C0, C1; TIMG8 C0, C1, IDX; TIMG9 C0, C1, IDX; TIMG12 C0, C1; TIMG14 C0, C1, C2, C3. That is all nine instances, 22 capture/compare channel signals plus 6 complementary outputs = 28 PWM-capable outputs, matching TI's "9 timers / up to 28 PWM" for the full device — [SLASFA2C, Table 6-2](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf)
- Example PT pin options: TIMG0_C0 on PA0(1)/PA5(11)/PA10(18)/PA12(27)/PA19(34)/PA23(43)/PB17(36); TIMG6_C0 PA5(11)/PA21(39); TIMG7_C0 PA3(9)/PA17(32)/PA23(43)/PA26(46)/PA28(3)/PB15(25); TIMG12_C0 PA0(1)/PA10(18)/PA14(29)/PA15(30)/PA17(32)/PB20(41); TIMG8_C0 PA1(2)/PA3(9)/PA5(11)/PA7(13)/PA17(32)/PA21(39)/PA23(43)/PA26(46)/PB15(25); TIMA1_C0 PA10(18)/PA15(30)/PA17(32)/PA28(3)/PB17(36) (pin numbers in parentheses are LQFP-48 pins) — [SLASFA2C, Table 6-2](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf)
- Low-power note: "When using the STANDBY1 policy for STANDBY, only specific peripherals (TIMG0, TIMG8, TIMG9, TIMG14, and RTC) are clocked" — [SLASFA6B, Section 7 footnote](https://www.ti.com/lit/ds/symlink/mspm0g3519-q1.pdf)
- SPI on PT pins: SPI0 PICO PA5(11)/PA9(17)/PA14(29)/PB17(36), POCI PA4(10)/PA7(13)/PA10(18)/PA13(28)/PB19(38), SCK PA6(12)/PA11(19)/PA12(27)/PB18(37), CS0 PA2(8)/PA4(10)/PA8(16)/PA18(33), CS1 PA3(9)/PA12(27)/PA17(32)/PB24(42), CS2 PA7(13)/PA14(29)/PA22(40)/PA24(44)/PB20(41), CS3 PA1(2)/PA3(9)/PA8(16)/PA13(28)/PA21(39)/PA23(43)/PB14(24)/PB24(42). SPI1 PICO PA18(33)/PB15(25), POCI PA16(31)/PA19(34)/PB14(24), SCK PA17(32)/PA20(35)/PB16(26), CS0 PA2(8)/PA13(28)/PA26(46)/PB20(41), CS1 PA12(27)/PA21(39)/PA23(43)/PA27(47)/PB17(36)/PB24(42), CS2 PA14(29)/PA15(30)/PA24(44)/PB18(37), CS3 PA25(45)/PB14(24)/PB19(38). So either SPI0 or SPI1 gives one bus with four hardware chip selects for the four DRV8908-Q1 — [SLASFA2C, Table 6-2](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf)
- SPI2 signals also appear on PT pins in Table 6-2 (SPI2_CS0 PA4, CS1 PA5, CS2 PA6, SCK PA10, POCI PA2) even though Table 5-1 says the 48-pin orderables have 2 SPI. I could not resolve this from the datasheet text; design to SPI0/SPI1 only — [SLASFA2C, Tables 5-1 and 6-2](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf)
- UART on PT pins: UART0, UART1, UART3, UART4, UART5, UART7 have TX and RX on PT pins; UART6 shows only RTS; UART2 is absent (consistent with "6" in Table 5-1). UART0_TX PA0(1)/PA10(18)/PA28(3), UART0_RX PA1(2)/PA11(19) — [SLASFA2C, Table 6-2](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf)
- CAN on PT pins: CAN0_RX on PT pins 28 (PA13) or 47 (PA27); CAN0_TX on 27 (PA12) or 46 (PA26); CAN1 has no PT or RGZ pins (Table 6-7 shows CAN1 only in ZAW/YCJ/PM/PN/PZ columns) — [SLASFA2C, Tables 6-2 and 6-7](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf)
- ADC: 2 ADCs, 21 channels on the 48-pin parts (Table 5-1). The analog channel-to-pin mapping lives in Table 6-3 and was not parsed — [SLASFA2C, Table 5-1](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf)
- GPIO: 44 on PT and RGZ (Table 5-1). 48 pins minus NRST, VDD, VSS, VCORE — [SLASFA2C, Table 5-1](https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf)
- -Q1 nomenclature: "M0 G 351 9 Q PZ R Q1"; "351 = 2x ADC, 3x COMP, 2x CAN-FD"; "8 = 256KB", "9 = 512KB"; "T = Small reel, R = Large reel, No marking = Tube or tray" — [SLASFA6B, Table 10-1](https://www.ti.com/lit/ds/symlink/mspm0g3519-q1.pdf)

## Gap 3: USB-to-UART bridge chip

### Takeaway
Every mainstream single-channel bridge (FTDI X-series and R-series, Silicon Labs CP2102N, Microchip MCP2221A, Infineon CY7C65213) is -40 to 85 C and none states AEC-Q100 in its datasheet. The exceptions found: Microchip's VAO suffix (AEC-Q100) on MCP2221A (industrial temperature only) and MCP2200 (MCP2200T-E/MQVAO, -40 to 125 C, reel-only at DigiKey), the plain MCP2200T-E/SS (-40 to 125 C per DigiKey, in stock, not marked AEC-Q100), and FTDI's FT4232HA (datasheet says AEC temperature grade 2, -40 to 105 C, in stock, but quad-channel high-speed in QFN-64). Every candidate can be bus-powered from VBUS; the FTDI parts and CY7C65213 have a separate VCCIO pin for 3.3 V I/O while running from 5 V, whereas the Microchip parts give 3.3 V I/O only when VDD itself is 3.3 V (so a small VBUS-fed LDO is needed).

### Cited findings

FTDI FT231XS-R
- DigiKey 768-1129-1-ND: $2.34 at 1, $2.27 at 25, $2.20 at 100, $2.15728 at 250; 0 in stock; "2,000 expected 16-Mar-2027"; 50-week lead; Active; 20-SSOP; -40 to 85 C; supply 3.3 to 5 V; no AEC-Q100 attribute (DigiKey page, 2026-11-18) — [DigiKey FT231XS-R](https://www.digikey.com/en/products/detail/ftdi-future-technology-devices-international-ltd/FT231XS-R/3029139)
- Datasheet DS_FT231X v1.4 (FT_000565) Table 5.1: "Storage Temperature -65C to 150C"; "Ambient Operating Temperature (Power Applied) -40C to 85C"; features: "Extended operating temperature range; -40 to 85C"; sections 6.1 "USB Bus Powered Configuration" and 6.2 "Self Powered"; pin 3V3OUT "3V3 output at 50mA. May be used to power VCCIO"; VCCIO is the I/O cell supply; SSOP-20 "0.635 mm pitch", QFN-20 "0.50mm pitch"; the word AEC does not appear (read from a SparkFun-hosted copy; ftdichip.com returned HTTP 403) — [DS_FT231X mirror](https://cdn.sparkfun.com/assets/f/2/a/5/0/COM-27909_DS_FT231X.pdf)

FTDI FT230XS-R
- DigiKey 768-1135-1-ND: $2.26 at 1, $2.19 at 25, $2.12 at 100; 0 in stock, no restock date; 50-week lead; Active; 16-SSOP; -40 to 85 C; 3.3 to 5 V (DigiKey page, 2026-11-18) — [DigiKey FT230XS-R](https://www.digikey.com/en/products/result?keywords=FT230XS-R)
- Datasheet DS_FT230X v1.6 (FT_000566): "Storage Temperature -65C to 150C"; "Ambient Operating Temperature (Power Applied) -40C to 85C"; VCCIO "1V8 - 3V3 supply for the IO cells"; 3V3OUT "3V3 output at 50mA. May be used to power VCCIO"; "USB Bus Powered Configuration" section 6.1; no AEC wording (Farnell-hosted copy) — [DS_FT230X mirror](https://www.farnell.com/datasheets/4499129.pdf)

FTDI FT232RL / FT232RNL / FT232RNQ
- FT232RL-REEL: DigiKey status "Obsolete", "no longer manufactured"; manufacturer-recommended substitute FT232RNL-REEL (DigiKey page, 2026-11-18) — [DigiKey FT232RL-REEL](https://www.digikey.com/en/products/result?keywords=FT232RL-REEL)
- FT232RNL-REEL: $4.80 at 1, $4.35 at 10, $3.95 at 100; 0 in stock, "2,000 expected 16-Mar-2027"; 50-week lead; Active; 28-SSOP; -40 to 85 C; 3.3 to 5.25 V; no AEC attribute (DigiKey page, 2026-11-18) — [DigiKey FT232RNL-REEL](https://www.digikey.com/en/products/result?keywords=FT232RNL-REEL)
- FT232RNQ-TRAY and FT232RNQ-REEL: $4.80 at 1; 0 in stock; 32-QFN 5x5; -40 to 85 C; no AEC attribute (DigiKey page, 2026-11-18). A Newark listing flagging FT232RNQ as AEC-Q100 (search snippet) is contradicted by an RS listing "Automotive Standard: No" (snippet); FTDI's FT232RN datasheet could not be fetched (HTTP 403), so not verified — [DigiKey FT232RNQ](https://www.digikey.com/en/products/result?keywords=FT232RNQ)
- FTDI PCN_FT_053 (2025-04-23): FT232RNL/RNQ lead-frame and packing change, "No functional or characteristic changes" (RS-hosted copy) — [PCN_FT_053](https://docs.rs-online.com/0836/A700000015404103.pdf)

Silicon Labs CP2102N-A02-GQFN24R (and CP2104)
- DigiKey 336-5888-1-ND: $5.15 at 1, $3.906 at 10, $3.5944 at 25, $3.2523 at 100; 0 in stock, "1,500 past due, estimated 06-Nov-2026"; 52-week lead; Active; 24-QFN 4x4; -40 to 85 C; 3 to 3.6 V; no AEC attribute (DigiKey page, 2026-11-18) — [DigiKey CP2102N-A02-GQFN24R](https://www.digikey.com/en/products/result?keywords=CP2102N-A02-GQFN24R)
- CP2102N Data Sheet Rev 1.1: ordering table gives "-40 to +85 C" for QFN28, QFN24 and QFN20; Table 3.10 "Ambient Temperature Under Bias -55 to 125 C", "Storage Temperature -65 to 150 C"; operating VDD 3.0-3.6 V, VIO 1.71 V to VDD, VREGIN 3.0-5.25 V (internal regulator, Figure 2.1 "Bus-Powered"); QFN24 lead pitch 0.50 BSC; no AEC or automotive wording (Farnell-hosted copy; silabs.com returned 403) — [CP2102N datasheet mirror](https://www.farnell.com/datasheets/2245279.pdf)
- A web search for an automotive-grade CP2102N or CP2104 found none; the only temperature grade is "G = -40 to +85 C" (search snippets) — [Silicon Labs CP2104 page](https://www.silabs.com/interface/usb-bridges/classic/device.cp2104)

Microchip MCP2221A
- DigiKey grades carried: MCP2221A-I/ST (14-TSSOP, $2.80 at 1, $2.33 at 25, $2.13 at 100; 3,625 in stock; 18-week lead; -40 to 85 C; 3 to 5.5 V), MCP2221AT-I/ST ($2.80), MCP2221A-I/ML (16-QFN, $2.80); only the "I" suffix appears. "MCP2221A-E/ST" returns no results. MCP2221AT-I/STVAO (DigiKey 8323409) shows "This product is no longer available at DigiKey" (Marketplace); -I/STVAO, -I/MLVAO and AT-I/MLVAO return no results (DigiKey pages, 2026-11-18) — [DigiKey MCP2221A-I/ST](https://www.digikey.com/en/products/result?keywords=MCP2221A-I/ST); [DigiKey MCP2221AT-I/STVAO](https://www.digikey.com/en/products/detail/microchip-technology/MCP2221AT-I-STVAO/8323409)
- Datasheet DS20005565E Product Identification System: "Temperature Range: I = -40C to +85C (Industrial)" is the only grade; "Qualification: (Blank) = Standard Qualification, VAO = AEC-Q100 Automotive Qualification"; example "MCP2221A-I/MLVAO Industrial temperature, 16-Lead 4x4 QFN package, Automotive Qualified". Absolute maximum: "Ambient temperature under bias -40C to +85C", "Storage temperature -65C to +150C". DC spec "3.0V <= VDD <= 5.5V at -40C <= TA <= +85C". For 3.3 V logic levels the datasheet says to run the part from the 3.3 V rail and connect VUSB to it. TSSOP-14 pitch 0.65 BSC, SOIC 1.27 BSC — [MCP2221A DS20005565E](https://ww1.microchip.com/downloads/aemDocuments/documents/APID/ProductDocuments/DataSheets/MCP2221A-Data-Sheet-20005565E.pdf)

Microchip MCP2200
- MCP2200-I/SS: $2.61 at 1, $2.18 at 25, $1.97 at 100; 1,925 in stock; 5-week lead; 20-SSOP; -40 to 85 C; 3 to 5.5 V; qualification not stated (DigiKey page, 2026-11-18) — [DigiKey MCP2200-I/SS](https://www.digikey.com/en/products/result?keywords=MCP2200-I/SS)
- MCP2200T-E/SS: DigiKey 150-MCP2200T-E/SSCT-ND; $2.61 at 1, $2.188 at 25; reel of 1,600 at $1.97001; 862 in stock; 5-week lead; Active; 20-SSOP; "Operating Temperature -40C ~ 125C"; qualification "-"; 3 to 5.5 V (DigiKey page, 2026-11-18) — [DigiKey MCP2200T-E/SS](https://www.digikey.com/en/products/detail/microchip-technology/MCP2200T-E-SS/16623929)
- MCP2200T-E/MQVAO: DigiKey 150-MCP2200T-E/MQVAOTR-ND; Tape & Reel only, 3,300 at $2.541; 0 in stock / "not kept in stock"; 6-week lead; Active; 20-VQFN 5x5; -40 to 125 C; "AEC-Q100", Grade Automotive (DigiKey page, 2026-11-18) — [DigiKey MCP2200T-E/MQVAO](https://www.digikey.com/en/products/result?keywords=MCP2200T-E/MQVAO)
- Datasheet DS20002228E (Revision E, June 2021: "Added information about the automotive qualification status of the device"; "Updated the Product Identification System section with an automotive qualified device"): Product Identification lists only "I = -40C to +85C (Industrial)" and "VAO = AEC-Q100 Automotive Qualification", example "MCP2200T-I/SSVAO"; absolute maximum "Ambient temperature under bias -40C to +85C", "Storage temperature -65C to +150C"; SSOP contact pitch "0.65 BSC"; for 3.3 V logic the VUSB pin is connected to the 3.3 V supply and VDD runs at 3.3 V. The -E (125 C) grade that DigiKey sells is therefore not in this datasheet revision — [MCP2200 DS20002228E](https://ww1.microchip.com/downloads/en/DeviceDoc/MCP2200-USB-2.0-to-UART-Protocol-Converter-with-GPIO-DS20002228E.pdf)
- Microchip's product page returned HTTP 403 to both fetch methods, so Microchip's own statement of the -E range is not verified. A Microchip online-docs product-identification page defining "E = -40C to +125C (Extended)" appeared in search results but I could not confirm it belongs to the MCP2200 (search snippet) — [Microchip MCP2200](https://www.microchip.com/en-us/product/MCP2200)

Infineon (Cypress) CY7C65213-28PVXI
- DigiKey CY7C65213-28PVXI-ND: $4.54 at 1, $3.437 at 10, $3.00872 at 47; 12,049 in stock; 16-week lead; Active; 28-SSOP; -40 to 85 C; 1.71 to 5.5 V; no AEC attribute; DigiKey shows it as the "Similar" substitute for FT232RNL (DigiKey page, 2026-11-18) — [DigiKey CY7C65213-28PVXI](https://www.digikey.com/en/products/detail/infineon-technologies/CY7C65213-28PVXI/4765755)
- Datasheet 001-81011 Rev *M (Aug 9, 2016): "Storage temperature -55 C to +100 C"; "Ambient temperature with power supplied (Industrial) -40 C to +85 C"; VCC 3.15 to 5.25 V, VCCIO 1.71 to 5.50 V; "Supports bus-/self-powered configurations"; ordering code temperature range "I = Industrial" only; no AEC wording (SparkFun-hosted copy; infineon.com product URL returned 404) — [CY7C65213 datasheet mirror](https://cdn.sparkfun.com/datasheets/BreakoutBoards/CY7C65213_USB-UART_LP_Bridge_Controller_Datasheet.pdf)

WCH CH340C and CH343P
- DigiKey "CH340C" returns 5 results, all boards (1 evaluation board, 3 expansion boards, 1 RF evaluation board), no bare IC; "CH343P" returns "did not return any results" (DigiKey pages, 2026-11-18). Temperature and package data for the WCH chips were therefore not pursued — [DigiKey CH340C](https://www.digikey.com/en/products/result?keywords=CH340C); [DigiKey CH343P](https://www.digikey.com/en/products/result?keywords=CH343P)

AEC-Q100 USB-to-UART bridges, any maker
- FTDI FT4232HA datasheet FT_001497 v1.1: "USB 2.0 High Speed (480Mb/s) to UART/MPSSE IC that is automotive qualified for AEC temperature grade 2"; "Extended -40C to 105C automotive grade 2 operating temperature range"; Table 5.1 "Storage Temperature -65C to 150C", "Ambient Operating Temperature (Power Applied) -40C to 105C"; VCCIO "+3.3V input. I/O interface power supply input"; "Supports bus powered, self-powered and high-power bus powered USB configurations"; orderables FT4232HAQ-REEL (2,600/reel) and FT4232HAQ-TRAY (260/tray), QFN-64; the datasheet has an "EEPROM Configuration" chapter (external EEPROM; whether it is mandatory was not checked). A search snippet says the datasheet cites AEC-Q100-002 and -011; I did not find "Q100" in the text, so not verified (Farnell-hosted copy) — [FT4232HA datasheet mirror](https://www.farnell.com/datasheets/3723559.pdf)
- DigiKey FT4232HAQ-TRAY: $8.30 at 1; 2,788 in stock; Active; 64-QFN 9x9; -40 to 105 C; AEC-Q100 not shown as an attribute. FT4232HAQ-REEL: 0 in stock, 2,600 at $8.7164 (DigiKey page, 2026-11-18) — [DigiKey FT4232HAQ](https://www.digikey.com/en/products/result?keywords=FT4232HAQ)
- FTDI's automotive-grade product page could not be fetched (HTTP 403) — [FTDI automotive page](https://ftdichip.com/products/ic/automotive-grade/)
- Microchip VAO parts are the other AEC-Q100 bridges found: MCP2221A-I/MLVAO (industrial temperature, datasheet), MCP2200T-I/SSVAO (datasheet), MCP2200T-E/MQVAO (DigiKey, -40 to 125 C). A Microchip USB7002 hub with a UART bridge endpoint also appears as AEC-Q100 (search snippet, not pursued). Diodes PI7C9X762Q is AEC-Q100 but is I2C/SPI-to-UART, not USB (search snippet) — [Diodes PI7C9X762Q](https://www.diodes.com/part/view/PI7C9X762Q)
- Conclusion: no single-channel, full-speed USB-to-UART bridge that is both AEC-Q100 in its own datasheet and rated above 85 C is purchasable in ones at DigiKey today. MCP2200T-E/MQVAO is the only AEC-Q100 part rated to 125 C and it is reel-only; FT4232HAQ is the only in-stock part with a datasheet automotive-grade statement.

USB ESD protection diode for D+/D-
- TI TPD2E2U06QDBZRQ1 (SOT-23-3): $0.74 at 1, $0.456 at 10, $0.3326 at 50, $0.2926 at 100; 143,138 in stock; 26-week lead; Active; -40 to 125 C TA; DigiKey qualification "AEC-Q101", Grade Automotive; 2 channels; 5.5 V working, 6.5 V min breakdown, 12.4 V clamp (DigiKey page, 2026-11-18) — [DigiKey TPD2E2U06QDBZRQ1](https://www.digikey.com/en/products/result?keywords=TPD2E2U06QDBZRQ1)
- TI TPD2E2U06QDCKRQ1 (SC-70-3): $0.86 at 1, $0.531 at 10; 69,247 in stock; -40 to 125 C TJ; AEC-Q101 (DigiKey page, 2026-11-18) — [DigiKey TPD2E2U06QDCKRQ1](https://www.digikey.com/en/products/result?keywords=TPD2E2U06QDCKRQ1)
- TI product page TPD2E2U06-Q1: "AEC-Q101 qualified", Automotive; -40 to 125 C; 2 uni-directional channels; interfaces listed include USB 2.0; 1.5 pF typical I/O capacitance; IEC 61000-4-2 +/-25 kV contact, ISO 10605 +/-20 kV contact; status ACTIVE; datasheet Rev. E Oct 11, 2022. (AEC-Q101 is the discrete-component counterpart of AEC-Q100.) — [TI TPD2E2U06-Q1](https://www.ti.com/product/TPD2E2U06-Q1)
- TI TPD2E001IDRLRQ1 (SOT-553): $1.45 at 1; 3,360 in stock; DigiKey lists AEC-Q100 but only -40 to 85 C TA; TI page: "Qualified for Automotive Applications", -40 to 85 C, USB 2.0, 1.5 pF. Not suitable for a 105 C cabin — [DigiKey TPD2E001IDRLRQ1](https://www.digikey.com/en/products/result?keywords=TPD2E001IDRLRQ1); [TI TPD2E001-Q1](https://www.ti.com/product/TPD2E001-Q1)

## Debugger availability (DigiKey US, 2026-11-18) and Segger support

- LP-MSPM0G3519: $27.49; 0 in stock; "1 past due; estimated in-stock on 17-Nov-2026"; 12-week lead; Active; limit 10 per 30 days (DigiKey page) — [DigiKey LP-MSPM0G3519](https://www.digikey.com/en/products/result?keywords=LP-MSPM0G3519)
- LP-MSPM0G3507: $25.70; 0 in stock; "1 past due; estimated in-stock on 17-Nov-2026"; 12-week lead; Active (DigiKey page) — [DigiKey LP-MSPM0G3507](https://www.digikey.com/en/products/result?keywords=LP-MSPM0G3507)
- LP-MSPM0L1306: $25.70; 103 in stock; 12-week lead; Active (DigiKey page) — [DigiKey LP-MSPM0L1306](https://www.digikey.com/en/products/result?keywords=LP-MSPM0L1306)
- LP-MSPM0C1104: $8.24; 75 in stock; 12-week lead; Active (DigiKey page) — [DigiKey LP-MSPM0C1104](https://www.digikey.com/en/products/result?keywords=LP-MSPM0C1104)
- LP-XDS110 (296-LP-XDS110-ND, "DSP, MCU LaunchPad Debugger"): $54.04; "This product is not kept in stock at DigiKey"; 12-week lead; Active; one purchase per 30 days (DigiKey page) — [DigiKey LP-XDS110](https://www.digikey.com/en/products/detail/texas-instruments/LP-XDS110/21737551)
- Segger supported devices, Texas Instruments MSPM0G page: 24 devices listed including MSPM0G3519, MSPM0G3518, MSPM0G3507, MSPM0G3506, MSPM0G1519, all "Cortex-M0", all linking to kb.segger.com/TI_MSPM0G; flash/RAM columns empty on the page — [Segger MSPM0G](https://www.segger.com/supported-devices/texas-instruments/mspm0g/)
- J-Link EDU Mini (8.08.91): DigiKey $73.92, 560 in stock, status "Discontinued at DigiKey"; 12-pack 8.08.93 obsolete (DigiKey page). Segger's US shop lists it at $76.00 (search snippet). Segger's product page: "You may use the J-Link EDU Mini for non-profit educational purposes only"; SWD/JTAG over 9-pin 0.05" connector; VIF 1.8 V / 3.3 V; USB-C — [DigiKey J-Link EDU Mini](https://www.digikey.com/en/products/result?keywords=J-Link%20EDU%20Mini); [Segger EDU Mini](https://www.segger.com/products/debug-probes/j-link/models/j-link-edu-mini/); [Segger US shop](https://shop-us.segger.com/product/j-link-edu-mini-8-08-91/)

## Open items

- Confirm MCP2200T-E/SS's -40 to 125 C rating with Microchip (product page or a datasheet revision later than DS20002228E); today it rests on DigiKey's attribute and a TME listing (snippet). If Microchip cannot confirm, the fallbacks are MCP2200T-E/MQVAO (AEC-Q100, 125 C, 3,300 MOQ) or FT4232HAQ-TRAY (grade 2, 105 C, in stock, QFN-64).
- Decide whether 85 C bridges are acceptable given the bridge is unpowered except when a laptop is plugged in; if so FT231XS-R/FT230XS-R are the simplest 3.3 V-I/O bus-powered parts but both are 0 in stock until March 2027, and CY7C65213-28PVXI (12,049 in stock, VCCIO 1.71-5.5 V) is the stocked alternative.
- The datasheet's Table 5-1 says 2 SPI on the 48-pin parts while Table 6-2 shows SPI2 signals on PT pins; ask TI E2E or check SysConfig for the PT package before relying on SPI2.
- ADC channel-to-pin assignment for the PT package (Table 6-3) was not extracted; needed when the analog input pin is chosen.
- Five of the 44 PT GPIO blocks were not captured by my Table 6-2 parse; per-instance channel counts could be slightly higher than listed.
- TI.com inventory is hidden behind login; only the anonymous "Out of stock" text was read.
- Mouser was not reached (one timeout). FTDI (ftdichip.com), Microchip (microchip.com), Silicon Labs (silabs.com) and Infineon product pages refused or 404'd; datasheet facts above come from distributor-hosted mirrors of the manufacturer PDFs.
- Whether FT4232HA requires an external EEPROM for operation was not checked.

## Sources

TI
- https://www.ti.com/product/MSPM0G3519-Q1
- https://www.ti.com/product/MSPM0G3519-Q1/part-details/M0G3519QPTRQ1
- https://www.ti.com/product/MSPM0G3519-Q1/part-details/M0G3519QPMRQ1
- https://www.ti.com/product/MSPM0G3519-Q1/part-details/M0G3519QRGZRQ1
- https://www.ti.com/lit/ds/symlink/mspm0g3519.pdf (SLASFA2C)
- https://www.ti.com/lit/ds/symlink/mspm0g3519-q1.pdf (SLASFA6B)
- https://www.ti.com/product/TPD2E2U06-Q1
- https://www.ti.com/product/TPD2E001-Q1

DigiKey US (all read 2026-11-18)
- https://www.digikey.com/en/products/result?keywords=M0G3519QPMRQ1
- https://www.digikey.com/en/products/result?keywords=M0G3519QPTRQ1
- https://www.digikey.com/en/products/detail/texas-instruments/M0G3518QPMRQ1/27574091
- https://www.digikey.com/en/products/result?keywords=M0G3518QPTRQ1
- https://www.digikey.com/en/products/result?keywords=M0G3507QPMRQ1
- https://www.digikey.com/en/products/detail/texas-instruments/M0G3507QPTRQ1/23331374
- https://www.digikey.com/en/products/result?keywords=M0G3506QPMRQ1
- https://www.digikey.com/en/products/detail/texas-instruments/M0G3519AQPMRQ1/28176530
- https://www.digikey.com/en/products/detail/texas-instruments/M0G3519QRHBRQ1/27574107
- https://www.digikey.com/en/products/result?keywords=M0G3519QRGZRQ1
- https://www.digikey.com/en/products/result?keywords=M0G3518QRGZRQ1
- https://www.digikey.com/en/products/result?keywords=M0G3519QPNRQ1
- https://www.digikey.com/en/products/result?keywords=M0G3518QPNRQ1
- https://www.digikey.com/en/products/result?keywords=M0G3519QPZRQ1
- https://www.digikey.com/en/products/result?keywords=M0G3518QPZRQ1
- https://www.digikey.com/en/products/result?keywords=M0G3518QRHBRQ1
- https://www.digikey.com/en/products/result?keywords=M0G3507QRGZRQ1
- https://www.digikey.com/en/products/detail/ftdi-future-technology-devices-international-ltd/FT231XS-R/3029139
- https://www.digikey.com/en/products/result?keywords=FT230XS-R
- https://www.digikey.com/en/products/result?keywords=FT232RL-REEL
- https://www.digikey.com/en/products/result?keywords=FT232RNL-REEL
- https://www.digikey.com/en/products/result?keywords=FT232RNQ
- https://www.digikey.com/en/products/result?keywords=FT4232HAQ
- https://www.digikey.com/en/products/result?keywords=CP2102N-A02-GQFN24R
- https://www.digikey.com/en/products/result?keywords=MCP2221A-I/ST
- https://www.digikey.com/en/products/result?keywords=MCP2221A-E/ST
- https://www.digikey.com/en/products/detail/microchip-technology/MCP2221AT-I-STVAO/8323409
- https://www.digikey.com/en/products/result?keywords=MCP2200-I/SS
- https://www.digikey.com/en/products/detail/microchip-technology/MCP2200T-E-SS/16623929
- https://www.digikey.com/en/products/result?keywords=MCP2200T-E/MQVAO
- https://www.digikey.com/en/products/detail/infineon-technologies/CY7C65213-28PVXI/4765755
- https://www.digikey.com/en/products/result?keywords=CH340C
- https://www.digikey.com/en/products/result?keywords=CH343P
- https://www.digikey.com/en/products/result?keywords=TPD2E2U06QDBZRQ1
- https://www.digikey.com/en/products/result?keywords=TPD2E2U06QDCKRQ1
- https://www.digikey.com/en/products/result?keywords=TPD2E001IDRLRQ1
- https://www.digikey.com/en/products/result?keywords=LP-MSPM0G3519
- https://www.digikey.com/en/products/result?keywords=LP-MSPM0G3507
- https://www.digikey.com/en/products/result?keywords=LP-MSPM0L1306
- https://www.digikey.com/en/products/result?keywords=LP-MSPM0C1104
- https://www.digikey.com/en/products/detail/texas-instruments/LP-XDS110/21737551
- https://www.digikey.com/en/products/result?keywords=J-Link%20EDU%20Mini

Manufacturer datasheets (PDF text)
- https://cdn.sparkfun.com/assets/f/2/a/5/0/COM-27909_DS_FT231X.pdf (FTDI DS_FT231X v1.4, FT_000565)
- https://www.farnell.com/datasheets/4499129.pdf (FTDI DS_FT230X v1.6, FT_000566)
- https://www.farnell.com/datasheets/3723559.pdf (FTDI DS_FT4232HA v1.1, FT_001497)
- https://docs.rs-online.com/0836/A700000015404103.pdf (FTDI PCN_FT_053)
- https://www.farnell.com/datasheets/2245279.pdf (Silicon Labs CP2102N Data Sheet Rev 1.1)
- https://ww1.microchip.com/downloads/aemDocuments/documents/APID/ProductDocuments/DataSheets/MCP2221A-Data-Sheet-20005565E.pdf
- https://ww1.microchip.com/downloads/en/DeviceDoc/MCP2200-USB-2.0-to-UART-Protocol-Converter-with-GPIO-DS20002228E.pdf
- https://cdn.sparkfun.com/datasheets/BreakoutBoards/CY7C65213_USB-UART_LP_Bridge_Controller_Datasheet.pdf (Cypress 001-81011 Rev *M)

Segger
- https://www.segger.com/supported-devices/texas-instruments/mspm0g/
- https://www.segger.com/products/debug-probes/j-link/models/j-link-edu-mini/
- https://shop-us.segger.com/product/j-link-edu-mini-8-08-91/ (snippet)

Not reached (403/404/timeout)
- https://www.mouser.com/c/?q=M0G3519QPTRQ1 (timeout)
- https://ftdichip.com/wp-content/uploads/2020/08/DS_FT231X.pdf, https://ftdichip.com/products/ic/automotive-grade/ (403)
- https://www.microchip.com/en-us/product/MCP2221A, https://www.microchip.com/en-us/product/MCP2200 (403)
- https://www.silabs.com/interface/usb-bridges/classic/device.cp2102n-a02-gqfn24 (403)
- https://www.infineon.com/cms/en/product/universal-serial-bus/usb-2.0-peripheral-controllers/usb-uart-controller/cy7c65213-28pvxi/ (404)
