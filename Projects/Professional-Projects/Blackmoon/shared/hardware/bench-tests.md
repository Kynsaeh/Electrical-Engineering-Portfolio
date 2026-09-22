# Bench tests that gate the build

Do these in order. Test 2 decides the architecture. Nothing past Stage 2 gets built until it is answered. Record results here and the raw captures in the stage `output/` folder.

| # | Test | Stage | How | Pass / decision | Result | Date, who |
| --- | --- | --- | --- | --- | --- | --- |
| 1 | Park vs. Neutral | 00 | Sniffer, cycle P R N D, press `g`. Press `d` to see raw bits | `Drive_Mode_State` shows both 0 and 2 → four distinct gears. Also confirms `Start_Safe` = `d[3] & 0x80` | **?** | |
| 2 | Does the VCU hold gear when the node dies? | 02 | Wheels up or motor disconnected. Assert Drive through a relay by bench jumper, confirm `Drive_Mode_State` = 3, cut board power | Gear holds → relays stay. Gear drops → relays out, port keypad emulation, relay board becomes park-brake only | **?** | |
| 3 | Held vs. edge | — | Already done | Drive input must be held, not pulsed | **Held** | prior |
| 4 | Bus load | 00 | Sniffer, press `b` | Under 30% comfortable. Over 60% puts keypad latency at risk if test 2 forces the fallback | **?** | |
| 5 | LED current | 01 | One prewired LED on 3.3 V, meter in series | Under 15 mA wire direct. Over 25 mA add 150 Ω series at the board end | **?** | |

Tools on hand: PEAK CAN, CANdapter. Either can also transmit hand-built `0x2F0A000` frames from a laptop to exercise Stage 2 without the car.
