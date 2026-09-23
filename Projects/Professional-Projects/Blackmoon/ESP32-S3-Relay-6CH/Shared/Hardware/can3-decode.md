# CAN3 decode

CAN3 runs at **500 kbps**, internally terminated at the VCU. The shifter node reads one frame for truth and one for digital input states. It never transmits.

## `0x2F0A000` (M100, 100 ms), 29-bit extended, big-endian

Bit mapping: within byte N, mask = `1 << (startbit − 8N)`. Confirmed on-vehicle by Build A's working `Start_Safe` read.

| Field | Start bit, length | Decode | Values |
| --- | --- | --- | --- |
| `Run_Mode_State` | 8, 2 | `d[1] & 0x03` | 0 Standby, 1 Indirect, 2 Direct |
| `Drive_Mode_State` | 10, 4 | `(d[1] >> 2) & 0x0F` | **0 Park, 1 Reverse, 2 Neutral, 3 Drive** |
| `OPState` | 18, 6 | `(d[2] >> 2) & 0x3F` | see table below |
| `MC1Enable` | 30, 1 | `(d[3] >> 6) & 1` | inverter PWM enable. **Not a gear field** |
| `Start_Safe` | 31, 1 | `(d[3] >> 7) & 1` | 1 = transition to Drive or Reverse allowed |

`OPState`: 0 VCU Off · 1 Waiting for Ign Sw · 2 Waiting for PreCharge · 3 PreCharge · 4 HV Increase Check · 5 Main Closed · 6 PreCharge Complete · 7 Discharge · 8 PreCharge Fault · 9 Contactors Open.

## `0x2F0A048`

Byte 0 = DG1–DG8 digital input states, DG1 in bit 7 down to DG8 in bit 0.

## `0x2F0A020`

Carries `Vehicle_Speed`. Used by the dash. The shifter will need it for the park-brake speed gate in Stage 3. Speed unknown means the gate does nothing.

## The numbering trap

VCU native is **0=P 1=R 2=N 3=D**. Build A's mesh used its own codes (1=P 2=N 3=D 4=R). They do not map by offset. Read raw frames with Build A's numbering in your head and Park reads as Reverse.

## Why Build A's decode is wrong here

`decodeGearFromM100()` reads one bit, `d[1] & 0x08`, behind an `MC1Enable` gate. That bit is set for Neutral and Drive, clear for Park and Reverse. It only worked because the gate filtered P and N first, which is why Build A concluded the VCU cannot tell Park from Neutral. Read the full 4-bit field instead. Bench test 1 confirms it.

## Refusals

The VCU's PRND gates are `SpdLoThr` (max speed for N/D/R transitions) and `SpdZeroThr` (max speed to enter Park). Those plus `Start_Safe` explain nearly every refusal. No refusal-reason code is broadcast. Refusal reasons belong on the dash as text; the faceplate only says what gear.

## Keypad fallback, only if bench test 2 fails

AEM keypad 30-8400 is a Blink Marine PKP-2400. Keypad broadcast `0x18EFFF21` means "button pressed", not confirmed gear. Cadence 10 Hz is load-bearing. LED and latch frame `0x18EF2100`. See the project reference, section 7.
