# Open questions

Things a human has to answer before the firmware can. Mark answers with a date and who answered. Anything marked **?** in the rest of this project points here.

## Decide the architecture

- [ ] Does the VCU hold gear when the relay board loses power? **?** Bench test 2. Decides relays vs. keypad emulation.
- [ ] Does `Drive_Mode_State` report Park and Neutral distinctly? **?** Bench test 1.

## Ask the calibration lead (AEMCal)

- [ ] Which VCU pins are assigned to `PrkSw` / `RevSw` / `NtrlSw` / `DrvSw` via `*_InputSelect`, and what polarity? **?** Manual defaults (2026-09-24, VCU275 manual p.13-17, p.79): DrvSw B-19 digital 12 V = on, RevSw A-38 (DG7) digital polarity-selectable, NtrlSw B-43 analog 470k PD (switch 5 V sensor power to it), PrkSw B-45 analog 220k PU (switch sensor ground to it). 12 V on B-43 or B-45 is forbidden by the manual. Harness Rev B is drawn to these defaults; ask for all four on digital inputs (DG2 B-20, DG5 A-71, DG6 A-51, DG8 A-53 are free by default) so every relay switches the same fused 12 V. See `Shared/Hardware/Harness/README.md`.
- [ ] Is `IgnSwSource` set to discrete switch, not keypad? **?**
- [ ] Drive tyre diameter and gear ratio values (they set vehicle speed and the shift gates `SpdLoThr` / `SpdZeroThr`). **?**
- [ ] If keypad fallback is needed: K1–K4 function mapping in the VCU config. **?**

## Park brake

- [ ] Does the park brake controller have its own speed interlock? **?** If not, consider moving it off the gear relays' reset domain.
- [ ] What exactly does CH5's COM feed? **?**

## Vehicle wiring

- [ ] Is brake sensed by pressure (analog) or switches (digital)? **?** Affects how many VCU digital inputs stay free.
- [x] Is the ESP32 module octal-PSRAM (N8R8 etc.)? **No.** Schematic shows ESP32-S3-WROOM-1U (N8 per Waveshare/ESPHome listings) and routes GPIO 35–37 to the header, so they are free. Module is the -1U variant: external antenna via IPEX, needed before WiFi/OTA in stage 3. (2026-09-22, from `Shared/Hardware/ESP32-S3-Relay-6CH-schematic.pdf`)

## Bench

- [ ] Actual prewired LED current on 3.3 V. **?** Bench test 5.
- [ ] Bus load. **?** Bench test 4.
- [x] Do the blink rates and reverse hold feel right behind the real faceplate? Answered 2026-09-22: 150 ms fast blink kept; reverse hold removed, R uses the same 150 ms press hold as the other gears (`Shared/Decisions/2026-09-22-reverse-hold-same-as-other-gears.md`).

## Stage 2 and 3

- [ ] Should a read-only version of the stage 1 Wi-Fi state page (physical inputs, truth, panel, log, no presses) carry into stage 2 and 3 for in-car diagnosis? Stage 3 adds Wi-Fi for OTA anyway. The press endpoints must never reach relay-driving firmware (rule 5). **?**

## Dash (separate project, same bus)

- [ ] Which Raspberry Pi to buy. **?**
- [ ] Does the VCU275 support dual Mini BMS Masters? **?** Ask AEM.
