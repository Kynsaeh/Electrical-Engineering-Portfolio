/*
 * aem_node_v1_9_9.ino
 * ==================
 * AEM VCU275 CAN3 decode node for SKI EV conversion
 *
 * Hardware: ESP32-S3 Zero + Waveshare SN65HVD230 CAN board
 *   CAN TX → GPIO 4  → SN65HVD230 TXD
 *   CAN RX → GPIO 5  ← SN65HVD230 RXD
 *
 * Web UI (connect to aem-node AP → http://192.168.4.1):
 *   /              — live status dashboard, auto-refresh every 500ms
 *   /decoded       — JSON dump of full AemStatusMsg struct
 *   /can/raw       — JSON array of raw trace buffer (download)
 *   /can/poll      — incremental JSON for live trace tail
 *   /can/clear     — POST to clear trace buffer
 *   /hb/on         — POST: enable CAN heartbeat tx (0x7FF)
 *   /hb/off        — POST: disable CAN heartbeat tx
 *   /hb/status     — GET: {"hbEnabled":true/false}
 *   /aemkp/on      — POST: enable AEM keypad emulator (requires NORMAL mode)
 *   /aemkp/off     — POST: disable AEM keypad emulator
 *   /aemkp/status  — GET: {"enabled":bool,"mask":int,"normalMode":bool}
 *   /aemkp/key     — POST ?key=1..8 : momentary 200ms press (press+release events)
 *   /aemkp/hold    — POST ?key=1..8&state=1|0 : explicit hold/release (latch)
 *   /dm/mode       — POST ?m=sport|eco|limp : alias onto DM_LEVEL_*
 *   /dm/level      — POST ?n=0..3 : walk K6 ring to absolute performance level
 *   /dm/sync       — POST ?n=0..3 : set assumed current level (no K6 pulse)
 *   /dm/readback   — POST ?src=none|m100|latch : select auto-sync readback source
 *   /dm/status     — GET: level/target/pulses/sync + readback candidates
 *   /gear/select   — POST ?g=p|n|d|r|off : latch gear-select GPIO outputs
 *   /gear/status   — GET: commanded vs actual gear, interlock counters, pins
 *   /update        — ElegantOTA browser firmware update (since v1.9.4)
 *
 * Changes from v1.9.8:
 *   - v1.9.9: GEAR SELECT BY CAN KEYPAD EMULATION.
 *       WHY: the VCU275's discrete selector inputs are HIGH-SIDE. An ESP32
 *       GPIO cannot drive them, so the v1.9.8 low-side scheme cannot work on
 *       this car. The AEM VCU DBCs define only VCU *transmit* messages — there
 *       is no factory gear-command frame to send. But the PKP keypad emulator
 *       already TXes on 0x18EFFF21 and the VCU listens to it, so gear is now
 *       commanded as momentary keypad presses: K1=P K2=R K3=N K4=D.
 *       (K6 remains the drive-mode ring — no collision.)
 *       • GEARSEL_MODE switches KEYPAD/GPIO. The GPIO path is compiled out,
 *         not deleted — one line reverts to v1.9.8 behaviour.
 *       • No break-before-make: a keypress is momentary, the VCU latches the
 *         gear itself. CAN's link-layer retransmit makes one press reliable.
 *       • NO BOOT PRESS. v1.9.8 asserted PARK at boot so wires never floated;
 *         that reasoning doesn't carry to a momentary request. Pressing PARK
 *         on every reset would COMMAND A SHIFT on a brownout while driving.
 *         A reset now leaves the VCU in whatever gear it already had.
 *       • D<->R interlock preserved, and now falls back to driveState when
 *         g_gearCmd is still 0xFF (no boot assert = no reference otherwise).
 *       • A press that cannot be sent (keypad disabled / LISTEN_ONLY) does
 *         NOT update gearCmd — the mesh never shows a gear we didn't send.
 *       • WIRE CONTRACT UNCHANGED: AemStatusMsg still 93 bytes, gearCmd @92,
 *         knob still sends [0xD3,gear]. Knob / info node / EAS: NO reflash.
 *
 * Changes from v1.9.7:
 *   - v1.9.8: GEAR SELECT BY WIRE. The shifter knob node commands the gear over
 *     ESP-NOW ([0xD3, gear] — gear uses the existing GEAR_* codes 1=P 2=N 3=D
 *     4=R, 0xFF releases all) or via POST /gear/select. This node latches ONE
 *     constant output per gear on GPIO 7(P) / 8(R) / 9(N) / 10(D), driving
 *     low-side switches (ULN2803 / N-MOSFET / relay) that ground the VCU's
 *     discrete selector wires — replacing the Rover column selector.
 *       • Outputs are LATCHED (constant), break-before-make (25ms all-off gap).
 *       • Boot state = PARK, asserted first thing in setup() so the selector
 *         wires are never floating during boot.
 *       • D<->R interlock: a commanded direction flip is rejected above
 *         5 km/h (GEARSEL_MAX_DIRCHG_KPHX100; 0 disables).
 *       • Pin writes only ever happen in loop()'s sequencer — ESP-NOW cb and
 *         web handlers just queue a request (same pattern as the DM ring).
 *       • AemStatusMsg += gearCmd @92 (commanded gear echo, closed loop for
 *         the knob). sizeof 92 -> 93. INFO NODE + KNOB MUST MATCH (v2.7.5+).
 *       • GEAROUT_ACTIVE_HIGH: 1 for ULN2803/MOSFET (pin HIGH = wire grounded),
 *         0 for typical active-low relay boards.
 *
 * Changes from v1.9.6:
 *   - v1.9.7: MOTOR SPEED DECODE (two independent sources).
 *       • M168_CustomerAppData01 (0x2F0A068) -> vcuMotorRpm. VCU-reported
 *         motor speed, MotorSpeed : 15|16@0+ (Motorola BE, UNSIGNED, 1 rpm/bit).
 *         Lives on the AEMnet/CAN3 bus we tap. MAY NOT be present on this bus:
 *         if the VCU doesn't republish CustomerAppData01 on CAN3, this frame
 *         never arrives and vcuMotorRpm stays 0. That is expected, not a bug.
 *         We'll know from /can/raw whether 0x2F0A068 shows up.
 *       • i1_Motor_Position_Info (0x0A5, 11-bit) -> invMotorRpm. Tesla LDU
 *         control-board measured speed, i1_Motor_Speed : 16|16@1- (Intel LE,
 *         SIGNED, 1 rpm/bit — negative = reverse/regen). This is the ground
 *         truth, but it lives on the LDU inverter bus, NOT AEMnet. It will
 *         only populate if that bus is bridged to this node. Inert (0) here
 *         otherwise. Kept in the struct so a future bridge lights it up with
 *         no struct change.
 *       • Both decoded with direct byte reads, NOT mot_u(): mot_u walks
 *         consecutive descending linear bits and does not reproduce standard
 *         Vector-DBC Motorola byte order for multi-byte signals (it would pull
 *         d[0] instead of d[2] as the low byte of a BE16). Direct reads match
 *         how Vehicle_Speed / coolant / torqueCmdRaw are already handled.
 *   - v1.9.7: M116 DriveShaft_Speed byte-offset FIX. DBC DriveShaft_Speed :
 *         23|16@0+ maps to bytes 2-3 (b0=BrakeVac, b1=Vehicle_Speed, b2-3=
 *         DriveShaft). v1.9.6 read (d[3]<<8)|d[4] — one byte high, OR-ing the
 *         driveshaft low byte with CoolantFlow2. Now (d[2]<<8)|d[3]. Tagged
 *         VERIFY — confirm against a moving-vehicle trace; revert one line if
 *         the old offset was in fact trace-correct on this VCU firmware.
 *   - v1.9.7: AemStatusMsg += vcuMotorRpm(@88,u16), invMotorRpm(@90,i16).
 *         sizeof 88 -> 92. INFO NODE MUST BE v2.7.4+ OR THE TAIL ALIASES.
 *         Flash both. static_assert updated to 92.
 *
 * Changes from v1.9.4:
 *   - v1.9.5: PRND / GEAR DECODE VERIFIED + NEUTRAL BUG FIXED.
 *     Confirmed against three PCAN captures on the SKI Range Rover:
 *       rover_dnrndnrnd1.trc    (full P/R/N/D cycling, ~20s)
 *       rover_reverse_only2.trc (two long Reverse holds)
 *       rover_drive_only3.trc   (two long Drive holds)
 *     M108 (0x2F0A008) byte1 discrete selector contacts — DBC bit positions in
 *     decodeDriveState() were ALREADY CORRECT and are now trace-verified:
 *       bit5 (sb=13) 0x20 = PARK
 *       bit4 (sb=12) 0x10 = NEUTRAL  ← NOT WIRED on this vehicle, never asserts
 *       bit3 (sb=11) 0x08 = DRIVE
 *       bit2 (sb=10) 0x04 = REVERSE
 *     BUG: this car uses a 3-wire discrete selector (P, R, D wires; Neutral =
 *     no contact asserted). The explicit Neutral bit is never set, so
 *     decodeDriveState() fell through to 0 (INIT/unknown) whenever the car was
 *     in Neutral — the dashboard never showed NEUTRAL. Fallthrough now returns
 *     2 (NEUTRAL). The explicit sb=12 test is retained for other vehicles.
 *   - v1.9.5: M108 gear now debounced (GEAR_DEBOUNCE_MS=100). Trace 1 shows a
 *     240ms window where PARK+REVERSE are asserted together (0x24) during a
 *     P<->R shift — normal make-before-break contact overlap. Without debounce
 *     that flashes PARK on the display mid-shift.
 *   - v1.9.5: independent gear cross-check from M100 (0x2F0A000), also
 *     trace-verified:
 *       byte3 bit6 (0x40) = motion gear engaged (set in D and R only)
 *       byte1 bit3 (0x08) = DRIVE when engaged (byte1&0x3F: 0x0E=D, 0x06=R)
 *       (mask byte1 & 0x3F — top two bits are a rolling counter)
 *     Decoded into g_aem.gearXchk and compared to the M108 result; a mismatch
 *     lights gearAgree=0 on the dashboard. Agreed on every frame of all three
 *     traces. M108 remains the authoritative source; the cross-check is
 *     diagnostic only.
 *   - v1.9.6: PARK BRAKE. THIS POWERTRAIN HAS NO PARK PAWL.
 *       • Selector-P (M108 bit5, 0x20) NO LONGER maps to PARK. It maps to
 *         NEUTRAL, because without a pawl the selector's P position does not
 *         hold the car — it only means "no drive direction selected".
 *       • PARK now comes from the PARK BRAKE (GPIO 6, active LOW, low-side
 *         relay to chassis GND) and from nothing else. It is the only thing on
 *         this vehicle that actually holds it.
 *       • Composition: D/R contact wins outright. PARK only when NO drive
 *         direction is selected AND the brake is set. Brake set while still in
 *         D still shows D — with no pawl the VCU will still deliver torque, and
 *         showing P there would be the display lying about whether it can move.
 *       • BEHAVIOUR CHANGE: selector in P with brake OFF now reads NEUTRAL. The
 *         car can roll and the display says so. v1.9.5 showed PARK. That was
 *         wrong on this powertrain.
 *       • decodeDriveState() -> decodeSelector() (dir only) + updateDriveState()
 *         (folds in the brake). Selector and brake are debounced SEPARATELY.
 *       • AemStatusMsg += parkBrake @87. sizeof == 88, hard static_assert added.
 *         INFO NODE MUST BE v2.7.3+ OR THE TAIL ALIASES. Flash both.
 *   - v1.9.5: AemStatusMsg += gearRaw, gearXchk, gearAgree (appended at END —
 *     existing consumers decoding by byte offset are unaffected). Struct grows
 *     by 3 bytes.
 *
 * Changes from v1.9.2:
 *   - v1.9.3: drive-mode ring re-mapped from real-car testing (ring stays 4,
 *     wraps L3->L0). New aliases: COMFORT/ECO=L3, LIMP=L2, SPORT=L0 (L1 is the
 *     remaining unnamed position). NOTE: SPORT lands on L0 because on the car
 *     the 4th K6 step wraps back to position 0. [0xD1,mode] alias path
 *     (0=eco,1=sport,2=limp) now targets L3/L0/L2 respectively.
 *   - v1.9.3: DM_BOOT_LEVEL changed -1 (NVS restore) -> 1. The node now cold-
 *     starts assuming L1, matching the VCU's power-on default, so it no longer
 *     desyncs after a power cycle. A forced boot level is marked synced.
 *
 * Changes from v1.9.1:
 *   - v1.9.2: added LIMP mode alias -> DM_LEVEL_LIMP (level 3). Manual red LIMP
 *     button on the dashboard alongside ECO/SPORT; /dm/mode?m=limp; ESP-NOW
 *     [0xD1,2]. Automatic triggers TBD — this is the manual test hook for now.
 *
 * Changes from v1.9:
 *   - v1.9.1: eco/sport alias mapping set from the bench — DM_LEVEL_ECO=2,
 *     DM_LEVEL_SPORT=1 (ring index L0..L3 confirmed working). The ECO/SPORT
 *     buttons and ESP-NOW [0xD1,mode] now target levels 2 and 1 respectively.
 *
 * Changes from v1.8:
 *   - v1.9: K6 is an UP-ONLY INCREMENT through a 4-level performance ring, NOT a
 *     2-state sport/eco toggle (bench-confirmed: every mode select just indexes
 *     the VCU up one). Coordinator rewritten as an index ring:
 *       • Dead-reckoning: the emulated keypad is the only thing pressing K6, so
 *         firmware owns the current level by counting its own pulses. To reach a
 *         target it pulses K6 (target-current+N)%N times (N=DM_LEVELS=4, wraps).
 *       • No CAN readback required to function. /dm/sync sets the assumed level
 *         without pulsing (drift correction); pointing g_dmReadback at a real
 *         byte (M100 byte7 or K6 latch) auto-syncs the level = true closed-loop.
 *       • M100 byte7 captured as a candidate level readback (g_m100b7); both it
 *         and the K6 latch byte4 are shown live on the dashboard so you can find
 *         which one tracks the level, then enable it via /dm/readback.
 *       • Boot seed: DM_BOOT_LEVEL (-1 = restore NVS "lvl"; 0..3 = fixed assume).
 *       • Web: /dm/level, /dm/mode (eco/sport alias -> DM_LEVEL_*), /dm/sync,
 *         /dm/readback; dashboard now has L0..L3 + ECO/SPORT + sync + readback.
 *       • ESP-NOW in: [0xD1,mode] (eco/sport alias, EAS contract) and
 *         [0xD2,level] (absolute 0..3).
 *       • AemStatusMsg.driveMode now carries the LEVEL (0..N-1); driveModeConfirmed
 *         = level synced to a readback (else dead-reckoned).
 *     ⚠ STILL TO MAP: whether the ring wraps (DM_WRAP=1, near-certain) and
 *       whether a readback byte (M100 b7 / K6 latch) tracks the level.
 *       (eco/sport level mapping resolved in v1.9.1.)
 *
 * Changes from v1.7:
 *   - v1.8: K6 DRIVE-MODE COORDINATOR (superseded by v1.9 index ring above).
 *     Original 2-state toggle/latch model — kept in history for reference.
 *

 *     on ID 0x18EFFF21 (ext, src 0x21). Two frame types reproduced exactly:
 *       STATUS  04 1B F9 <ctr++> <keymask> 00 FF 21   @ 100ms, free-running ctr
 *       EVENT   04 1B 01 <key1-8> <01|00>  21 FF FF   on each press/release
 *     keymask: key N held → bit (N-1). Manual per-key control on web UI.
 *   - Removed prior Blink Marine emulator (superseded by real-device capture)
 *   - DEFAULTS CHANGED: boots in NORMAL (TX) mode with keypad emulator ENABLED,
 *     so status heartbeat 0x18EFFF21 is live on power-up. Set g_normalMode=false
 *     and/or g_aemkpEnabled=false to revert. ⚠ NORMAL mode TXes — confirm wiring.
 *   - v1.7a: keypad emulator moved to its own FreeRTOS task (aemkpTask). Running
 *     the 10Hz status heartbeat from loop() failed — a blocked web handler stalls
 *     loop() ~1.5s/iter, dropping the heartbeat to ~0.6Hz so the VCU saw no live
 *     keypad. Task ticks every 10ms independent of loop; web handlers post
 *     press/hold/release requests via queue. Task is sole owner of mask/ctr/TX.
 *     NOTE: the same loop stall also starves CAN RX + ESP-NOW — consider moving
 *     drainCan() to a task next.
 *   - v1.7b: full dual-core split. CAN RX + TWAI lifecycle → canTask (core 1,
 *     continuous drain so a busy bus never overflows RX). HTTP server → webTask
 *     (core 0, so a slow client can't stall anything). loop() now only runs OTA
 *     + ESP-NOW broadcast. Mode switches request a restart via flag (g_canRestartReq)
 *     serviced by canTask; g_canBusy gates all TX during restart/OTA. Fixes the
 *     20-30s button lag caused by everything sharing one loop on one radio.
 *
 * Changes from v1.4 (trace-derived signals — all new fields tagged VERIFY):
 *   - AemStatusMsg: added vcuOpState, vcuSubState, appRaw, app2Raw, brakeStatus,
 *     speedRaw, torqueCmdRaw, torqueEnableFlags, regenInhibit
 *   - Decode M100 byte0 upper nibble → vcuOpState, lower nibble → vcuSubState
 *   - Decode M106 bytes 0/1/2 → appRaw/app2Raw (raw 0-255), byte4 → brakeStatus
 *   - Decode M114 byte0 → speedRaw (VERIFY scale — may be kph×0.1 or state)
 *   - Decode M122 bytes 1-2 Motorola BE → torqueCmdRaw, bytes 6/7 → torqueEnableFlags
 *   - Decode M102 byte3 bit4 → regenInhibit flag
 *   - Added new ID defines for M102/M104/M122
 *   - JSON /decoded updated with all new fields
 *   - Boot message updated to v1.5
 *
 * Changes from v1.3:
 *   - TWAI mode switched to NORMAL (was LISTEN_ONLY) to allow heartbeat tx
 *   - CAN heartbeat frame: ID=0x7FF, DLC=4, Data=[0xAE,0x01,uptime_lo,uptime_hi]
 *     Toggle via pill button in web UI or POST /hb/on /hb/off
 *     0x7FF = lowest priority standard ID — loses arbitration to everything
 *   - Fixed tab switching bug: pass element ref instead of relying on event.target
 *   - Added /hb/status endpoint for pill state sync on page load
 *
 * Changes from v1.2:
 *   - Fixed ESP-NOW broadcast peer ifidx (WIFI_IF_AP)
 *
 * Build:
 *   Board:  ESP32S3 Dev Module
 *   Flash:  4MB, OTA partition scheme
 *   Libs:   WebServer, ArduinoOTA (built into arduino-esp32 core 3.x)
 */

#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include <WebServer.h>
#include <driver/twai.h>
#include <ArduinoOTA.h>
#include <ElegantOTA.h>    // v1.9.4 — browser-based /update page (customer OTA)
#include <Preferences.h>   // NVS — drive-mode persistence (v1.8)

// ── Feature flags ─────────────────────────────────────────────────
#define AEM_OTA_ENABLED   1
#define AEM_WEB_ENABLED   1
#define AEM_TRACE_DEPTH   200   // ring buffer depth (frames)

// ── Pin assignments ───────────────────────────────────────────────
// GPIO 4/5 confirmed working on this hardware (matches HypercraftSierra.ino)
#define CAN_TX_PIN  4     // → SN65HVD230 TXD
#define CAN_RX_PIN  5     // ← SN65HVD230 RXD

// ── ESP-NOW config ────────────────────────────────────────────────
#define AEM_ESPNOW_CHANNEL   1
#define AEM_ESPNOW_TX_MS   200
#define AEM_STALE_MS      1000

static const uint8_t BCAST_ADDR[6] = {0xFF,0xFF,0xFF,0xFF,0xFF,0xFF};

#define AEM_PROTO_VER  1
#define AEM_MSG_TYPE   0xAE

// ── CAN message IDs (CONFIRMED — AEM VCU CAN Transmit Rev D) ─────
// All extended 29-bit frames, 500kbps, Motorola byte order
#define AEM_M100_VCU_STATES1      0x2F0A000   // OPState, MC1Enable, HVIL — 100ms
#define AEM_M102_VCU_STATES2      0x2F0A002   // Contactors, IMD, pump/fan, regenInhibit — 100ms
#define AEM_M104_VCU_STATES3      0x2F0A004   // Torque limit flags, frame counter — 20ms
#define AEM_M106_DRIVER_INPUTS1   0x2F0A006   // AccelPedal, Brake, Regen — 20ms
#define AEM_M108_DRIVER_INPUTS2   0x2F0A008   // Drive/Park/Neutral/Reverse switches — 20ms (VERIFIED v1.9.5)
#define AEM_M112_VEHICLE_INPUTS1  0x2F0A012   // Brake_Pressure — 20ms
#define AEM_M114_VEHICLE_INPUTS2  0x2F0A014   // Coolant_Temp1/2, speed_raw — 20ms
#define AEM_M116_VEHICLE_INPUTS3  0x2F0A016   // Vehicle_Speed(mph), DriveShaft_Speed(rpm) — 20ms
#define AEM_M118_VEHICLE_INPUTS4  0x2F0A018   // Vehicle_Odometer — 20ms
#define AEM_M120_MOTOR_TORQUE1    0x2F0A020   // Motor1_Torque_Request — 20ms
#define AEM_M122_MOTOR_TORQUE2    0x2F0A022   // Motor1_CreepTorque, RegenBrake, torqueCmdRaw — 20ms
#define AEM_M136_MOTOR_SPEED1     0x2F0A036   // IdleTarget/StartRamp speeds — 20ms
#define AEM_M138_MOTOR_SPEED2     0x2F0A038   // Motor_TargetSpeed, PID — 20ms
#define AEM_M144_VCU_FAULTS1      0x2F0A044   // Full fault bitfield — 100ms
// Inverter frames (not in AEM VCU spec — PM100DX or similar)
#define AEM_INV_STATUS            0x1DD1800
#define AEM_INV_STATUS2           0x18EF2100
#define AEM_M168_CUSTOMER_APP1    0x2F0A068   // MotorSpeed(VCU rpt), SOC_ChargeTarget — may be absent on CAN3
#define INV_I1_MOTOR_POSITION     0x0A5       // Tesla LDU 11-bit — i1_Motor_Position_Info (inverter bus)

// ── AEM status struct (ESP-NOW payload) ──────────────────────────
#pragma pack(push, 1)
typedef struct {
  uint8_t  msgType;
  uint8_t  protoVer;
  uint32_t uptimeS;
  uint32_t seq;
  int16_t  rpm;
  int16_t  torqueActualX10;
  int16_t  torqueCmdX10;
  int16_t  powerKwX100;
  int16_t  dcAX10;
  uint16_t dcVX10;
  uint8_t  throttlePctX2;
  uint8_t  regenPctX2;
  int16_t  motorTempX10;
  int16_t  invTempX10;
  int16_t  coolantTempX10;
  uint8_t  opState;
  uint8_t  faultLevel;
  uint8_t  contactorState;
  uint8_t  hvilState;
  uint8_t  imdState;
  uint8_t  chargeState;
  uint8_t  driveState;
  uint8_t  invState;
  uint16_t speedKphX100;
  uint16_t odomKm;
  uint16_t packVX10;
  int16_t  packIX10;
  int16_t  packPowerKwX100;
  uint16_t socX100;
  uint16_t dclX10;
  uint16_t cclX10;
  int16_t  coolant1TempX10;
  uint8_t  fault0;
  uint8_t  fault1;
  uint8_t  fault2;
  uint8_t  faultAny;
  int16_t  m2rpm;
  int16_t  m2torqueActualX10;
  int16_t  m2powerKwX100;
  int16_t  m2motorTempX10;
  int16_t  m2invTempX10;
  uint8_t  canActive;
  // ── v1.5 trace-derived fields (all VERIFY) ──────────────────────
  uint8_t  vcuOpState;        // M100 byte0 upper nibble: 4=enabling 5=precharge 6=ready 7=running
  uint8_t  vcuSubState;       // M100 byte0 lower nibble: rolling sub-state counter
  uint8_t  appRaw;            // M106 byte0: raw APP1 0-255 (0=rest, 255=WOT) VERIFY
  uint8_t  app2Raw;           // M106 byte1: raw APP2 redundancy track VERIFY
  uint8_t  brakeStatus;       // M106 byte4: 0xE6 constant at rest — VERIFY meaning
  uint8_t  speedRaw;          // M114 byte0: VERIFY — may be kph×0.1 or state byte
  int16_t  torqueCmdRaw;      // M122 bytes1-2 Motorola BE: commanded torque raw VERIFY scale
  uint8_t  torqueEnableFlags; // M122 byte6: 0x01 at WOT — torque enable VERIFY
  uint8_t  regenInhibit;      // M102 byte3 bit4: clears at WOT — regen inhibit VERIFY
  // ── v1.8/v1.9 drive-mode fields (appended at END — do NOT reorder; existing
  //     consumers decode earlier fields by byte offset) ──
  uint8_t  driveMode;         // v1.9: current performance LEVEL 0..DM_LEVELS-1 (0xFF unknown)
  uint8_t  driveModeConfirmed;// 1 = level synced to a CAN readback, 0 = dead-reckoned
  uint8_t  k6Latch;           // last raw K6 LED-latch byte4 (0xFF = never seen) — VERIFY aid
  // ── v1.9.5 gear fields (appended at END — do NOT reorder) ──
  uint8_t  gearRaw;           // M108 byte1 & GEAR_MASK — raw selector contacts
  uint8_t  gearXchk;          // gear derived independently from M100 (same 0..4 codes)
  uint8_t  gearAgree;         // 1 = M108 and M100 agree, 0 = mismatch (diagnostic)
  // ── v1.9.6 park brake (appended at END — do NOT reorder) ──
  //  MIRROR THIS ON EVERY CONSUMER. Info node must be v2.7.4+ (sizeof == 92 as of v1.9.7).
  uint8_t  parkBrake;         // @87  1 = park brake SET (sole source of PARK)
  // ── v1.9.7 motor speed (appended at END — do NOT reorder) ──
  //  MIRROR ON INFO NODE (v2.7.4+). sizeof == 92.
  uint16_t vcuMotorRpm;       // @88  M168 MotorSpeed — VCU-reported, unsigned rpm (0 if not on CAN3)
  int16_t  invMotorRpm;       // @90  inverter i1_Motor_Speed — signed rpm, dir-aware (0 if inv bus absent)
  // ── v1.9.9 gear-select command echo (appended at END — do NOT reorder) ──
  //  MIRROR ON INFO NODE + SHIFTER KNOB (v2.7.5+). sizeof == 93.
  //  This is the COMMANDED gear (what the GPIO outputs are asserting), using the
  //  same GEAR_* codes as driveState. The knob compares this against its last
  //  sent [0xD3,gear] for closed-loop confirmation, and against driveState to
  //  see what the VCU actually did with it. 0xFF = outputs released / not init.
  uint8_t  gearCmd;           // @92  commanded gear 1=P 2=N 3=D 4=R, 0xFF=released
} AemStatusMsg;
#pragma pack(pop)

static_assert(sizeof(AemStatusMsg) <= 250, "AemStatusMsg exceeds ESP-NOW 250-byte limit");
// EXACT size assert. The <=250 check above cannot catch a layout drift between
// nodes — and a silent layout drift is exactly how the byte-84 gearRaw/gear
// collision happened. Bump this AND the info node together, never one alone.
static_assert(sizeof(AemStatusMsg) == 93, "AemStatusMsg must be 93 bytes — info node + shifter knob v2.7.5+ must match");

// ── CAN trace ring buffer ─────────────────────────────────────────
struct TraceFrame {
  uint32_t tsMs;        // millis() at rx
  uint32_t id;
  uint8_t  dlc;
  uint8_t  extd;        // 1=extended 29-bit, 0=standard 11-bit
  uint8_t  data[8];
};

static TraceFrame  g_trace[AEM_TRACE_DEPTH];
static volatile int g_traceHead = 0;   // next write index
static volatile int g_traceCount = 0;  // total frames logged (capped at depth)
static portMUX_TYPE g_traceMux = portMUX_INITIALIZER_UNLOCKED;

void tracePush(const twai_message_t &msg) {
  portENTER_CRITICAL(&g_traceMux);
  int idx = g_traceHead % AEM_TRACE_DEPTH;
  g_trace[idx].tsMs = millis();
  g_trace[idx].id   = msg.identifier;
  g_trace[idx].dlc  = msg.data_length_code;
  g_trace[idx].extd = msg.extd ? 1 : 0;
  memcpy(g_trace[idx].data, msg.data, msg.data_length_code);
  g_traceHead++;
  if (g_traceCount < AEM_TRACE_DEPTH) g_traceCount++;
  portEXIT_CRITICAL(&g_traceMux);
}

// ── Runtime state ─────────────────────────────────────────────────
static AemStatusMsg  g_aem = {};
static unsigned long g_lastCanRxMs = 0;
static unsigned long g_lastTxMs    = 0;
static uint32_t      g_seq         = 0;
static bool          g_espNowReady = false;

// ── CAN heartbeat (diagnostic TX) ────────────────────────────────
#define AEM_HB_ID       0x7FF
#define AEM_HB_MS       1000
static bool          g_hbEnabled  = false;
static unsigned long g_lastHbMs   = 0;

// ── CAN mode (runtime switchable) ────────────────────────────────
// false = LISTEN_ONLY (safe — no TX, can't cause BUS_OFF)
// true  = NORMAL (enables TX — keypad/heartbeat — needs confirmed wiring)
// Toggle via web UI pill or POST /can/mode/normal /can/mode/listen
// Switching mode requires TWAI driver restart — brief RX gap (~50ms)
// DEFAULT: NORMAL — boots transmitting so the keypad emulator is live on power-up
static volatile bool g_normalMode = true;

// ── Task coordination (v1.7b dual-core) ──────────────────────────
// CAN RX + all TWAI lifecycle (install/uninstall/restart/recovery) live in
// canTask. The web server lives in webTask. loop() is now nearly empty.
// TWAI driver lifecycle ops must be exclusive: web handlers don't restart the
// driver themselves — they set g_normalMode + raise g_canRestartReq, and
// canTask performs the restart. g_canBusy gates ALL transmitters (keypad task,
// heartbeat) so nothing TXes into a driver that's mid-uninstall.
static volatile bool g_canRestartReq = false;
static volatile bool g_canBusy       = false;

// ── K6 Drive-mode coordinator (v1.9 — INDEX RING) ────────────────
// K6 is an UP-ONLY increment through the VCU performance-level ring (NOT a
// 2-state toggle — that was wrong in v1.8). Each K6 press advances the level
// by one and wraps at the top. Since the emulated keypad is the ONLY thing
// pressing K6, this firmware is the authoritative owner of the current level
// by dead-reckoning (counting its own pulses). To reach a target level it
// pulses K6 (target-current+N)%N times. No CAN readback is required to work;
// a manual /dm/sync corrects drift, and pointing g_dmReadback at a real byte
// upgrades it to true closed-loop.
#define DM_K6_KEY_IDX     5     // K6 = drive-mode increment key (0-based; 1-based 6)
#define DM_LEVELS         4     // ring size (confirmed: 4 performance levels, wraps L3->L0)
#define DM_WRAP           1     // 1 = ring wraps 3->0 (confirmed); 0 = saturate
#define DM_LEVEL_ECO      3     // v1.9.3 remap: COMFORT/ECO alias -> L3 (was 2)
#define DM_LEVEL_SPORT    0     // v1.9.3 remap: SPORT alias -> L0 (was 1) [user "mode 4" wraps to L0]
#define DM_LEVEL_LIMP     2     // v1.9.3 remap: LIMP alias -> L2 (was 3)
#define DM_BOOT_LEVEL     1     // v1.9.3: boot-assume L1 to match the VCU's power-on default
                                //   (was -1 = restore-from-NVS, which desynced after a power cycle
                                //    because the VCU always cold-starts at L1, not the last level)
#define DM_STEP_GAP_MS    160   // gap after a press releases before the next press
#define DM_STEP_PERIOD_MS (AEMKP_PULSE_MS + DM_STEP_GAP_MS)  // per-increment period

// Optional CAN readback source for auto-sync (verify a candidate first, then set):
enum DmReadback { DM_RB_NONE = 0, DM_RB_M100B7, DM_RB_LATCH };
static volatile uint8_t g_dmReadback = DM_RB_NONE;   // default: dead-reckoning only

enum DmState { DM_IDLE = 0, DM_STEP };

// Target-level request (set by ESP-NOW recv cb / web handler; consumed in aemkpTask)
static volatile bool    g_dmReqPending = false;
static volatile uint8_t g_dmTargetReq  = 0;          // requested level 0..DM_LEVELS-1

// Manual sync request ("you are now at level N" without pulsing)
static volatile bool    g_dmSyncReq    = false;
static volatile uint8_t g_dmSyncLevel  = 0;

// Coordinator state (owned by aemkpTask)
static uint8_t       g_dmLevel        = 0;       // authoritative current level 0..N-1
static int8_t        g_dmTarget       = -1;      // active target (-1 idle, else 0..N-1)
static DmState       g_dmState        = DM_IDLE;
static uint8_t       g_dmPulsesRem    = 0;       // increments left in current sequence
static unsigned long g_dmStepMs       = 0;       // last pulse fire time
static bool          g_dmSynced       = false;   // true = level confirmed via readback
static unsigned long g_dmLastResultMs = 0;

// Readback candidates (decoded in decodeAemFrame; shown on dashboard so you can
// spot which one actually tracks the level as you tap K6)
static volatile uint8_t       g_m100b7      = 0;     // M100 byte7 — candidate level readback
static volatile unsigned long g_m100b7Ms    = 0;
static volatile uint8_t       g_keyLatch[8] = {0};   // last byte4 per key (latch/color)
static volatile uint8_t       g_k6Latch     = 0xFF;  // last K6 latch byte4
static volatile bool          g_k6LatchSeen = false; // ever decoded a K6 latch frame
static volatile unsigned long g_k6LatchMs   = 0;
static volatile uint8_t       g_ledLastFrame[8] = {0};
static volatile unsigned long g_ledLastMs   = 0;

void dmService(unsigned long now);               // defined after keypad block



// ── AEM Keypad emulator ───────────────────────────────────────────
// Faithful replay of the captured AEM keypad (aem_8_button.trc).
// Device: ID 0x18EFFF21 ext, src 0x21. Two distinct frame types —
//
//   STATUS heartbeat (every 100ms, free-running counter):
//     04 1B F9 <ctr++> <keymask> 00 FF 21
//       byte2 = 0xF9  status-frame marker
//       byte3 = rolling counter, +1 each heartbeat, wraps 0xFF→0x00
//       byte4 = keymask of held keys: key N → bit (N-1)
//               K1=0x01 K2=0x02 K3=0x04 K4=0x08 K5=0x10 K6=0x20 K7=0x40 K8=0x80
//       byte7 = 0x21  source address
//
//   EVENT frame (sent once on each press AND release transition):
//     04 1B 01 <keynum 1..8> <01=press|00=release> 21 FF FF
//       byte2 = 0x01  event-frame marker
//       byte3 = key number, 1-based
//       byte4 = 0x01 press / 0x00 release
//       byte5 = 0x21  source address
//
// Trace timing: status @ ~100ms steady; events slotted in async between them;
// keys held ~160-200ms in the capture → 200ms momentary pulse matches.
//
// ── ARCHITECTURE (v1.7a): runs in its own FreeRTOS task ──────────
// The status heartbeat MUST go out at a steady 10Hz or the VCU decides no
// keypad is present and ignores presses. Running it from loop() failed: a
// blocked g_web.handleClient() stalls loop() ~1.5s/iteration, starving the
// heartbeat (observed on bus: 0.6Hz instead of 10Hz). So all keypad TX +
// timing lives in aemkpTask() on its own core, independent of loop jitter.
// Web handlers never touch state/TX directly — they post requests to a queue
// and the task is the sole owner of g_aemkpMask / g_aemkpCtr / release timers.
#define AEMKP_CAN_ID       0x18EFFF21UL
#define AEMKP_STATUS_MS    100        // free-running status heartbeat rate (10Hz)
#define AEMKP_PULSE_MS     200        // momentary press auto-release duration
#define AEMKP_TICK_MS      10         // task tick granularity
#define AEMKP_TX_TIMEOUT_MS 20        // twai_transmit timeout (bus is busy; task can afford it)
#define AEMKP_TASK_CORE    1          // pin opposite to WiFi where possible
#define AEMKP_TASK_PRIO    2          // above loopTask (prio 1) so it preempts a stalled loop

static volatile bool g_aemkpEnabled  = true;   // DEFAULT enabled — heartbeat live on boot (needs NORMAL mode)
static uint8_t       g_aemkpMask      = 0x00;   // currently-held keys (byte4) — task-owned
static uint8_t       g_aemkpCtr       = 0x00;   // free-running status counter (byte3) — task-owned
static unsigned long g_aemkpLastTxMs  = 0;      // task-owned
// Per-key auto-release timers (0 = held / no pending release) — task-owned
static unsigned long g_aemkpReleaseMs[8] = {0,0,0,0,0,0,0,0};

// Requests posted from web handlers (loopTask context) → consumed by aemkpTask
enum { AEMKP_REQ_PRESS=0, AEMKP_REQ_HOLD, AEMKP_REQ_RELEASE, AEMKP_REQ_ENABLE, AEMKP_REQ_DISABLE };
typedef struct { uint8_t action; uint8_t key; } AemkpReq;   // key = 0-based 0..7
static QueueHandle_t g_aemkpQueue = nullptr;
static TaskHandle_t  g_aemkpTaskH = nullptr;

// Emit one STATUS heartbeat: 04 1B F9 <ctr++> <mask> 00 FF 21
void aemkpSendStatus() {
  if (!g_normalMode) return;   // can't TX in listen-only
  twai_message_t f = {};
  f.identifier       = AEMKP_CAN_ID;
  f.extd             = 1;
  f.rtr              = 0;
  f.data_length_code = 8;
  f.data[0] = 0x04;
  f.data[1] = 0x1B;
  f.data[2] = 0xF9;
  f.data[3] = g_aemkpCtr++;     // free-running, wraps at 256 naturally
  f.data[4] = g_aemkpMask;
  f.data[5] = 0x00;
  f.data[6] = 0xFF;
  f.data[7] = 0x21;
  twai_transmit(&f, pdMS_TO_TICKS(AEMKP_TX_TIMEOUT_MS));
}

// Emit one EVENT frame on a press/release transition:
// 04 1B 01 <keyNum1> <01|00> 21 FF FF   (keyNum1 is 1-based)
void aemkpSendEvent(uint8_t keyNum1, bool pressed) {
  if (!g_normalMode) return;
  twai_message_t f = {};
  f.identifier       = AEMKP_CAN_ID;
  f.extd             = 1;
  f.rtr              = 0;
  f.data_length_code = 8;
  f.data[0] = 0x04;
  f.data[1] = 0x1B;
  f.data[2] = 0x01;
  f.data[3] = keyNum1;
  f.data[4] = pressed ? 0x01 : 0x00;
  f.data[5] = 0x21;
  f.data[6] = 0xFF;
  f.data[7] = 0xFF;
  twai_transmit(&f, pdMS_TO_TICKS(AEMKP_TX_TIMEOUT_MS));
}

// Momentary press (0-based idx): event on transition, set bit, schedule release.
// Status frame is NOT sent here — the free-running 100ms cadence carries the
// new mask within one beat, exactly as the captured device behaves.
void aemkpPressKey(uint8_t keyIdx) {
  if (keyIdx > 7) return;
  bool wasHeld = g_aemkpMask & (1 << keyIdx);
  g_aemkpMask |= (1 << keyIdx);
  g_aemkpReleaseMs[keyIdx] = millis() + AEMKP_PULSE_MS;
  if (!wasHeld) aemkpSendEvent(keyIdx + 1, true);   // event only on transition
  Serial.printf("[AEMKP] key%u press (mask=0x%02X)\n", keyIdx + 1, g_aemkpMask);
}

// Explicit hold / release (0-based idx) — no auto-release timer.
void aemkpSetKey(uint8_t keyIdx, bool pressed) {
  if (keyIdx > 7) return;
  bool wasHeld = g_aemkpMask & (1 << keyIdx);
  if (pressed) { g_aemkpMask |=  (1 << keyIdx); }
  else         { g_aemkpMask &= ~(1 << keyIdx); }
  g_aemkpReleaseMs[keyIdx] = 0;
  if (pressed != wasHeld) aemkpSendEvent(keyIdx + 1, pressed); // transition only
  Serial.printf("[AEMKP] key%u %s (mask=0x%02X)\n",
    keyIdx + 1, pressed ? "hold" : "release", g_aemkpMask);
}

// Post a request from web-handler (loopTask) context to the keypad task.
// Non-blocking; safe to call before the task/queue exist (silently drops).
static void aemkpPost(uint8_t action, uint8_t key) {
  if (!g_aemkpQueue) return;
  AemkpReq r = { action, key };
  xQueueSend(g_aemkpQueue, &r, 0);
}

// Dedicated task — sole owner of keypad state + all keypad CAN TX.
// Ticks every AEMKP_TICK_MS regardless of loop()/web/OTA/ESP-NOW jitter,
// so the 10Hz status heartbeat the VCU requires is rock-steady.
void aemkpTask(void *arg) {
  AemkpReq r;
  for (;;) {
    // 1) Drain incoming web requests
    while (xQueueReceive(g_aemkpQueue, &r, 0) == pdTRUE) {
      switch (r.action) {
        case AEMKP_REQ_PRESS:
          if (g_aemkpEnabled && g_normalMode && r.key < 8) aemkpPressKey(r.key);
          break;
        case AEMKP_REQ_HOLD:
          if (g_aemkpEnabled && g_normalMode && r.key < 8) aemkpSetKey(r.key, true);
          break;
        case AEMKP_REQ_RELEASE:
          if (g_aemkpEnabled && g_normalMode && r.key < 8) aemkpSetKey(r.key, false);
          break;
        case AEMKP_REQ_ENABLE:
          g_aemkpEnabled  = true;
          g_aemkpMask     = 0x00;
          g_aemkpCtr      = 0x00;
          g_aemkpLastTxMs = 0;
          memset(g_aemkpReleaseMs, 0, sizeof(g_aemkpReleaseMs));
          break;
        case AEMKP_REQ_DISABLE:
          g_aemkpEnabled = false;
          g_aemkpMask    = 0x00;
          memset(g_aemkpReleaseMs, 0, sizeof(g_aemkpReleaseMs));
          break;
      }
    }

    // 2) Service timers + heartbeat (only when live + bus writable + not restarting)
    if (g_aemkpEnabled && g_normalMode && !g_canBusy) {
      unsigned long now = millis();

      // Auto-release expired momentary presses (release event on transition)
      for (int i = 0; i < 8; i++) {
        if (g_aemkpReleaseMs[i] && now >= g_aemkpReleaseMs[i]) {
          g_aemkpMask &= ~(1 << i);
          g_aemkpReleaseMs[i] = 0;
          aemkpSendEvent(i + 1, false);
          Serial.printf("[AEMKP] key%u auto-release (mask=0x%02X)\n", i + 1, g_aemkpMask);
        }
      }

      // Steady 10Hz status heartbeat
      if (now - g_aemkpLastTxMs >= AEMKP_STATUS_MS) {
        g_aemkpLastTxMs = now;
        aemkpSendStatus();
      }

      // K6 drive-mode coordinator tick (index ring)
      dmService(now);
    }

    vTaskDelay(pdMS_TO_TICKS(AEMKP_TICK_MS));
  }
}

// Create the queue + task. Call once from setup() after initCan().
void aemkpStart() {
  g_aemkpQueue = xQueueCreate(16, sizeof(AemkpReq));
  if (!g_aemkpQueue) { Serial.println("[AEMKP] queue create FAILED"); return; }
  BaseType_t ok = xTaskCreatePinnedToCore(
    aemkpTask, "aemkp", 4096, nullptr, AEMKP_TASK_PRIO, &g_aemkpTaskH, AEMKP_TASK_CORE);
  Serial.printf("[AEMKP] task %s (core %d prio %d)\n",
    ok == pdPASS ? "started" : "FAILED", AEMKP_TASK_CORE, AEMKP_TASK_PRIO);
}

// ── K6 Drive-mode coordinator implementation (v1.9 — INDEX RING) ──
// Read the level from the selected CAN readback source. Returns -1 if the
// source is NONE or has no fresh value.
static int8_t dmReadbackLevel() {
  switch (g_dmReadback) {
    case DM_RB_M100B7:
      if (g_m100b7Ms && (millis() - g_m100b7Ms) < AEM_STALE_MS &&
          g_m100b7 < DM_LEVELS) return (int8_t)g_m100b7;
      return -1;
    case DM_RB_LATCH:
      if (g_k6LatchSeen && g_k6Latch < DM_LEVELS) return (int8_t)g_k6Latch;
      return -1;
    default: return -1;
  }
}

// Persist current level to NVS (namespace "aem").
static void dmPersistLevel(uint8_t lvl) {
  Preferences p;
  if (p.begin("aem", false)) { p.putUChar("lvl", lvl); p.end(); }
}

// Pulses needed to walk the ring from cur to target (up-only).
static uint8_t dmStepsTo(uint8_t cur, uint8_t target) {
#if DM_WRAP
  return (uint8_t)((target + DM_LEVELS - cur) % DM_LEVELS);
#else
  return (target > cur) ? (uint8_t)(target - cur) : 0;   // saturating: can't go down
#endif
}

static void dmFinish(unsigned long now) {
  g_dmState        = DM_IDLE;
  g_dmTarget       = -1;
  g_dmPulsesRem    = 0;
  g_dmLastResultMs = now;
  dmPersistLevel(g_dmLevel);
  Serial.printf("[DM] settled at level %u (%s)\n",
    g_dmLevel, g_dmSynced ? "synced" : "dead-reckoned");
}

// Coordinator tick. Called from aemkpTask ONLY when keypad is enabled, the bus
// is writable (NORMAL) and not mid-restart — so it's safe to pulse K6 here.
void dmService(unsigned long now) {
  // (a) Manual sync — "you are now at level N" (no pulsing). Aborts any sequence.
  if (g_dmSyncReq) {
    g_dmSyncReq = false;
    if (g_dmSyncLevel < DM_LEVELS) {
      g_dmLevel  = g_dmSyncLevel;
      g_dmSynced = true;
      g_dmState  = DM_IDLE;
      g_dmTarget = -1;
      g_dmPulsesRem = 0;
      dmPersistLevel(g_dmLevel);
      Serial.printf("[DM] manual sync -> level %u\n", g_dmLevel);
    }
  }

  // (b) Auto-sync from a readback source when idle (don't fight an active walk).
  if (g_dmState == DM_IDLE && g_dmReadback != DM_RB_NONE) {
    int8_t rb = dmReadbackLevel();
    if (rb >= 0) {
      if ((uint8_t)rb != g_dmLevel)
        Serial.printf("[DM] readback resync %u -> %u\n", g_dmLevel, (uint8_t)rb);
      g_dmLevel  = (uint8_t)rb;
      g_dmSynced = true;
    }
  }

  // (c) New target request — compute the walk. Newest request wins.
  if (g_dmReqPending) {
    g_dmReqPending = false;
    if (g_dmTargetReq < DM_LEVELS) {
      g_dmTarget    = (int8_t)g_dmTargetReq;
      g_dmPulsesRem = dmStepsTo(g_dmLevel, g_dmTargetReq);
      Serial.printf("[DM] request level %u (cur %u -> %u pulses)\n",
        g_dmTargetReq, g_dmLevel, g_dmPulsesRem);
      if (g_dmPulsesRem == 0) { dmFinish(now); }     // already there (idempotent)
      else { g_dmStepMs = now - DM_STEP_PERIOD_MS; g_dmState = DM_STEP; } // fire 1st now
    }
  }

  // (d) Walk the ring, one K6 pulse per DM_STEP_PERIOD_MS.
  if (g_dmState == DM_STEP) {
    if (now - g_dmStepMs >= DM_STEP_PERIOD_MS) {
      if (g_dmPulsesRem > 0) {
        aemkpPressKey(DM_K6_KEY_IDX);                // momentary K6 (same task = safe)
        g_dmLevel = (uint8_t)((g_dmLevel + 1) % DM_LEVELS);
        g_dmPulsesRem--;
        g_dmStepMs = now;
        Serial.printf("[DM] K6 pulse -> level %u (%u left)\n", g_dmLevel, g_dmPulsesRem);
      }
      if (g_dmPulsesRem == 0) dmFinish(now);
    }
  }
}

// ── CAN mode (runtime switchable) — declared above keypad block ───


#if AEM_WEB_ENABLED
WebServer g_web(80);
#endif

// ── Motorola (big-endian) bit extraction ─────────────────────────
// AEM VCU275 uses Motorola byte order throughout (AEM VCU CAN Transmit Rev D)
// startbit = MSB position in Motorola convention
static uint32_t mot_u(const uint8_t *d, int startbit, int len) {
  uint32_t result = 0;
  for (int i = 0; i < len; i++) {
    int bitpos = startbit - i;
    int bytenum = bitpos / 8;
    int bitnum  = bitpos % 8;
    if (bytenum < 0 || bytenum > 7) continue;
    result = (result << 1) | ((d[bytenum] >> bitnum) & 1);
  }
  return result;
}
static int32_t mot_s(const uint8_t *d, int startbit, int len) {
  uint32_t raw = mot_u(d, startbit, len);
  if (raw & (1u << (len - 1))) raw |= ~((1u << len) - 1);
  return (int32_t)raw;
}

// ── Gear decode (v1.9.5 — trace-verified) ────────────────────────
// driveState codes (unchanged, matches dashboard DR[] table):
//   0=INIT/UNKNOWN  1=PARK  2=NEUTRAL  3=DRIVE  4=REVERSE
#define GEAR_UNKNOWN  0
#define GEAR_PARK     1
#define GEAR_NEUTRAL  2
#define GEAR_DRIVE    3
#define GEAR_REVERSE  4

// M108 (0x2F0A008) byte1 discrete selector contacts — verified against
// rover_dnrndnrnd1 / rover_reverse_only2 / rover_drive_only3:
//   bit5 0x20 = PARK      (Motorola sb=13)
//   bit4 0x10 = NEUTRAL   (Motorola sb=12)  ← NOT WIRED on this car
//   bit3 0x08 = DRIVE     (Motorola sb=11)
//   bit2 0x04 = REVERSE   (Motorola sb=10)
#define GEAR_BIT_PARK     0x20
#define GEAR_BIT_NEUTRAL  0x10
#define GEAR_BIT_DRIVE    0x08
#define GEAR_BIT_REVERSE  0x04
#define GEAR_MASK         (GEAR_BIT_PARK | GEAR_BIT_NEUTRAL | GEAR_BIT_DRIVE | GEAR_BIT_REVERSE)  // 0x3C

// ── PARK BRAKE (v1.9.6) ─────────────────────────────────────────────────
//  THIS POWERTRAIN HAS NO PARK PAWL.
//
//  The selector still has a physical P position and it still asserts M108 bit5
//  — but behind that position there is NOTHING holding the driveline. Selector-P
//  does not stop the car rolling. It only means "no drive direction selected",
//  which is exactly what NEUTRAL means.
//
//  So as of v1.9.6:
//    • Selector-P (GEAR_BIT_PARK) NO LONGER maps to PARK. It maps to NEUTRAL.
//    • PARK comes from the PARK BRAKE, and nothing else. It is the only thing
//      on this vehicle that actually holds it.
//
//  Consequence, stated plainly because it is the whole point: selector in P with
//  the brake OFF now reads NEUTRAL. The car can roll, and the display says so.
//  The old behaviour showed PARK there, which was a lie.
//
//  Wiring: low-side relay contact, closes to chassis GND when the brake is SET.
//    3V3 ─[10k]─┬─[1k]─ GPIO 6      external pullup: the internal ~45k is far
//               │                    too soft for a 30-year-old Rover harness
//            [100nF]                 RC filter with the 1k (~100us)
//               │
//              GND, via relay contact (closed = brake SET)
//
//  Fail-safe: broken wire / dead relay -> pin floats HIGH -> reads RELEASED ->
//  PARK never displays. It fails toward NOT claiming park. That is the correct
//  direction to fail, and it is deliberate.
#define PARKBRAKE_PIN         6      // ESP32-S3 Zero: free, no strap/USB/flash/PSRAM
#define PARKBRAKE_ACTIVE_LOW  1      // relay pulls to GND when the brake is SET
#define PARKBRAKE_DEBOUNCE_MS 150    // mechanical switch bounce + harness noise

// Selector-derived direction, BEFORE the park brake is folded in.
// Only ever NEUTRAL / DRIVE / REVERSE — never PARK.
static uint8_t       g_selState      = GEAR_UNKNOWN;   // 0 until first M108
static bool          g_parkBrakeSet  = false;
static bool          g_pbPend        = false;
static unsigned long g_pbPendMs      = 0;

// Contact overlap during a shift (e.g. 0x24 = PARK+REVERSE, seen for ~240ms in
// trace 1 on a P<->R move) must not flash a bogus gear on the display.
#define GEAR_DEBOUNCE_MS  100

// Decode the SELECTOR DIRECTION from the M108 gear switches.
// Returns only NEUTRAL / DRIVE / REVERSE. Never PARK — see the park-brake notes
// above. This vehicle uses a 3-wire discrete selector (P / R / D wires) and
// NEUTRAL is encoded as *no contact asserted*.
//
// Overlap priority now matters more than it did. During a P<->R move, trace 1
// showed 0x24 (PARK+REVERSE) held for ~240ms. With selector-P no longer winning
// that overlap, 0x24 resolves to REVERSE — and GEAR_DEBOUNCE_MS is what stops
// that from flashing on the display mid-shift. Do not remove the debounce.
static uint8_t decodeSelector(const uint8_t *d) {
  const uint8_t g = d[1] & GEAR_MASK;
  if (g & GEAR_BIT_DRIVE)   return GEAR_DRIVE;
  if (g & GEAR_BIT_REVERSE) return GEAR_REVERSE;
  // GEAR_BIT_PARK and GEAR_BIT_NEUTRAL both land here: no drive direction.
  // Selector-P is NOT park on this car — there is no pawl behind it.
  return GEAR_NEUTRAL;
}

// Fold the park brake into the selector direction to produce the published gear.
// PARK is claimed ONLY when no drive direction is selected AND the brake is set.
//
// A live drive direction ALWAYS outranks the park brake. If someone sets the
// brake while still in D, the display stays D — because with no pawl, the VCU
// will still deliver torque. Showing P there would be the display lying about
// whether the car can move, which is the one thing it exists not to do.
static void updateDriveState() {
  if (g_selState == GEAR_UNKNOWN) {   // no M108 seen yet — do not guess
    g_aem.driveState = GEAR_UNKNOWN;
    return;
  }
  if (g_selState == GEAR_NEUTRAL && g_parkBrakeSet) g_aem.driveState = GEAR_PARK;
  else                                              g_aem.driveState = g_selState;
}

// Poll the park-brake input. Debounced, because it is a mechanical switch on a
// long harness run. Called from loop().
static void pollParkBrake() {
  int raw = digitalRead(PARKBRAKE_PIN);
#if PARKBRAKE_ACTIVE_LOW
  bool set = (raw == LOW);
#else
  bool set = (raw == HIGH);
#endif
  if (set != g_parkBrakeSet) {
    if (set != g_pbPend) { g_pbPend = set; g_pbPendMs = millis(); }
    else if (millis() - g_pbPendMs >= PARKBRAKE_DEBOUNCE_MS) {
      g_parkBrakeSet   = set;
      g_aem.parkBrake  = set ? 1 : 0;
      updateDriveState();          // brake changed -> gear may change
      Serial.printf("[PBRK] park brake %s\n", set ? "SET" : "RELEASED");
    }
  } else {
    g_pbPend = set;
  }
}

// Independent gear cross-check from M100 (0x2F0A000) — diagnostic only.
//   byte3 bit6 (0x40) = motion gear engaged (D or R)
//   byte1 bit3 (0x08) = DRIVE when engaged   (byte1 & 0x3F: 0x0E=D, 0x06=R)
// M100 cannot distinguish PARK from NEUTRAL (both clear), so it returns
// GEAR_UNKNOWN for the non-motion case and the comparison is skipped there.
static uint8_t decodeGearFromM100(const uint8_t *d) {
  if (!(d[3] & 0x40)) return GEAR_UNKNOWN;         // not in a motion gear (P or N)
  return (d[1] & 0x08) ? GEAR_DRIVE : GEAR_REVERSE;
}

// ── GEAR-SELECT GPIO OUTPUTS (v1.9.8) ────────────────────────────
//  The shifter knob node commands a gear over ESP-NOW ([0xD3,gear]) or via the
//  web (/gear/select). This node then asserts ONE latched output per gear —
//  the "constant ground" the VCU's discrete selector inputs expect, replacing
//  the Rover column selector's P/R/D wires.
//
//  ⚠ HARDWARE — a bare ESP32 pin is NOT a ground. It's a 3.3V push-pull output
//  good for ~20-40mA. To make a real chassis-ground output, each pin drives a
//  LOW-SIDE SWITCH:
//      GPIO ──► ULN2003/ULN2803 input   (output sinks the selector wire to GND)
//   or GPIO ──► logic-level N-MOSFET gate (AO3400 etc.), source to chassis GND
//   or GPIO ──► 4-ch relay board IN pin  (most boards are ACTIVE-LOW — set
//               GEAROUT_ACTIVE_HIGH 0 for those)
//  With ACTIVE_HIGH=1 (ULN/MOSFET): pin HIGH = wire grounded = gear selected.
//
//  Pin picks (ESP32-S3 Zero header): 4/5=CAN, 6=park brake, 0=BOOT, 21=RGB LED,
//  43/44=UART0 serial log, GPIO33-37 not broken out, GPIO3 is a strap pin.
//  7/8/9/10 are plain IO with no boot/strap/flash duties → gear outputs.
//  Still free for later: 1, 2, 11, 12, 13 (and 3 if you must).
#define GEAROUT_P_PIN        7
#define GEAROUT_R_PIN        8
#define GEAROUT_N_PIN        9      // this car's selector is 3-wire (N = nothing
                                    // asserted) — pin still driven, just leave
                                    // it unconnected, or set GEAROUT_HAS_NEUTRAL 0
#define GEAROUT_D_PIN        10
#define GEAROUT_ACTIVE_HIGH  1      // 1 = ULN2803/N-MOSFET low-side driver
                                    // 0 = active-low relay board inputs
#define GEAROUT_HAS_NEUTRAL  1      // 0 = never assert the N output (3-wire mode:
                                    //     N is commanded by releasing P/R/D)
#define GEARSEL_BBM_MS       25     // break-before-make: all-released gap on a change
#define GEARSEL_BOOT   GEAR_PARK    // asserted at power-up before anything else runs
// D<->R interlock: refuse a direction flip above this speed (VCU may also guard
// this, but the selector should not even ask). speedKphX100 units → 500 = 5km/h.
// Set 0 to disable. P/N are always allowed.
#define GEARSEL_MAX_DIRCHG_KPHX100  500

// ── v1.9.9 GEAR SELECT MODE ──────────────────────────────────────
// The VCU275's discrete selector inputs turned out to be HIGH-SIDE — an ESP32
// GPIO can't drive them, and no low-side switch is going to either. So gear is
// now commanded over CAN by emulating Blink Marine PKP keypad presses, which is
// a path the VCU already listens to (it's the same emulator that drives the K6
// performance ring). No new CAN frame had to be invented: the AEM VCU DBCs
// contain only VCU *transmit* messages, with no factory gear-command input.
//
//   GEARSEL_MODE_GPIO   — v1.9.8 behaviour: latch one low-side output per gear.
//   GEARSEL_MODE_KEYPAD — send one momentary keypad press per gear over CAN.
//
// The GPIO path is left intact and fully compiled-out rather than deleted, so a
// one-line change reverts to known-good behaviour if the keypad mapping doesn't
// take in the VCU config.
#define GEARSEL_MODE_GPIO    0
#define GEARSEL_MODE_KEYPAD  1
#define GEARSEL_MODE         GEARSEL_MODE_KEYPAD

// Keypad key per gear, 0-BASED (K1=0 ... K8=7). Must match the button->gear
// mapping configured in the AEM software. K6 (idx 5) is already taken by the
// drive-mode ring (DM_K6_KEY_IDX) — do not reuse it here.
#define GEARKEY_P_IDX   0     // K1 = PARK
#define GEARKEY_R_IDX   1     // K2 = REVERSE
#define GEARKEY_N_IDX   2     // K3 = NEUTRAL
#define GEARKEY_D_IDX   3     // K4 = DRIVE

static volatile uint8_t g_gearCmd    = 0xFF;   // currently asserted gear (0xFF none)
static volatile uint8_t g_gearReq    = 0xFF;   // pending request from ESP-NOW/web
static volatile bool    g_gearReqPend = false;
static uint8_t          g_gearBbmNext = 0xFF;  // gear waiting out the BBM gap
static unsigned long    g_gearBbmMs   = 0;
static uint32_t         g_gearSelCnt  = 0;     // accepted selects (diagnostic)
static uint32_t         g_gearRejCnt  = 0;     // interlock rejections (diagnostic)
static unsigned long    g_gearLastMs  = 0;     // millis() of last accepted select

static inline void gearPinWrite(uint8_t pin, bool asserted) {
#if GEAROUT_ACTIVE_HIGH
  digitalWrite(pin, asserted ? HIGH : LOW);
#else
  digitalWrite(pin, asserted ? LOW : HIGH);
#endif
}

// Drive the four outputs to match a gear code. Exactly one asserted (or none
// for 0xFF / neutral-in-3-wire-mode). Latched — stays until the next change.
static void applyGearOutputs(uint8_t gear) {
  gearPinWrite(GEAROUT_P_PIN, gear == GEAR_PARK);
  gearPinWrite(GEAROUT_R_PIN, gear == GEAR_REVERSE);
#if GEAROUT_HAS_NEUTRAL
  gearPinWrite(GEAROUT_N_PIN, gear == GEAR_NEUTRAL);
#else
  gearPinWrite(GEAROUT_N_PIN, false);
#endif
  gearPinWrite(GEAROUT_D_PIN, gear == GEAR_DRIVE);
  g_gearCmd     = gear;
  g_aem.gearCmd = gear;
}

// Validate + queue a gear request. Safe from any context (ESP-NOW recv cb,
// web handler) — it only sets flags; the sequencer in loop() touches the pins.
// Returns false if rejected by the interlock.
// v1.9.9: command a gear by emulating a momentary keypad press over CAN.
// Returns false (and commands nothing) if the emulator can't transmit, so the
// caller never records a gear it didn't actually send.
static bool applyGearKeypad(uint8_t gear) {
  if (!g_aemkpEnabled) { Serial.println("[GEAR] keypad DISABLED - no press sent"); return false; }
  if (!g_normalMode)   { Serial.println("[GEAR] LISTEN_ONLY - no press sent");     return false; }
  uint8_t idx;
  switch (gear) {
    case GEAR_PARK:    idx = GEARKEY_P_IDX; break;
    case GEAR_REVERSE: idx = GEARKEY_R_IDX; break;
    case GEAR_NEUTRAL: idx = GEARKEY_N_IDX; break;
    case GEAR_DRIVE:   idx = GEARKEY_D_IDX; break;
    // 0xFF ("release all") is meaningless for momentary keys — there is nothing
    // held to release. Accepted as a no-op so the web RELEASE ALL button and the
    // knob's 0xFF don't error out.
    case 0xFF:         Serial.println("[GEAR] release-all: no-op in KEYPAD mode"); return true;
    default: return false;
  }
  aemkpPost(AEMKP_REQ_PRESS, idx);      // queued; keypad task does the TX
  Serial.printf("[GEAR] keypad press K%u -> gear %u\n", idx + 1, gear);
  return true;
}

static bool requestGearSelect(uint8_t gear) {
  if (gear != GEAR_PARK && gear != GEAR_NEUTRAL &&
      gear != GEAR_DRIVE && gear != GEAR_REVERSE && gear != 0xFF) return false;
#if (GEARSEL_MAX_DIRCHG_KPHX100 > 0)
  // Block a commanded D<->R flip while moving. Compare against the LAST COMMAND
  // (not driveState — that echo lags the debounce and would race a fast shifter).
  // v1.9.9: KEYPAD mode does not assert a gear at boot, so g_gearCmd can be
  // 0xFF (never commanded) — which would silently disable the interlock on the
  // first shift after a reset. Fall back to the VCU's own driveState in that
  // case. driveState uses the same 1=P 2=N 3=D 4=R coding as GEAR_*.
  uint8_t ref = g_gearCmd;
  if (ref == 0xFF || ref == 0) {
    uint8_t ds = g_aem.driveState;
    if (ds >= 1 && ds <= 4) ref = ds;
  }
  if ((gear == GEAR_DRIVE   && ref == GEAR_REVERSE) ||
      (gear == GEAR_REVERSE && ref == GEAR_DRIVE)) {
    if (g_aem.speedKphX100 > GEARSEL_MAX_DIRCHG_KPHX100) {
      g_gearRejCnt++;
      Serial.printf("[GEAR] REJECT %u->%u: moving (%u kph x100)\n",
                    ref, gear, g_aem.speedKphX100);
      return false;
    }
  }
#endif
  g_gearReq     = gear;
  g_gearReqPend = true;
  return true;
}

// Sequencer — called from loop() every ~5ms. Handles the break-before-make gap
// without blocking: on a change, release everything, wait GEARSEL_BBM_MS, then
// assert the new output. Same-gear requests are a no-op (outputs are latched).
static void pollGearSelect() {
#if (GEARSEL_MODE == GEARSEL_MODE_KEYPAD)
  // KEYPAD MODE: one momentary CAN keypress per shift. No break-before-make —
  // there are no contacts to break, and the VCU latches the gear internally on
  // receiving the button event. CAN's link-layer ACK/retransmit makes a single
  // press reliable, unlike the ESP-NOW broadcast that carried the request here.
  if (g_gearReqPend) {
    uint8_t req = g_gearReq;
    g_gearReqPend = false;
    if (req != g_gearCmd) {
      if (applyGearKeypad(req)) {
        if (req != 0xFF) {          // 0xFF is a no-op here; don't record it
          g_gearCmd     = req;
          g_aem.gearCmd = req;
        }
        g_gearSelCnt++;
        g_gearLastMs = millis();
      } else {
        // Could not transmit (keypad disabled / LISTEN_ONLY). Deliberately do
        // NOT update g_gearCmd — the mesh must not show a gear we never sent.
        g_gearRejCnt++;
      }
    }
  }
#else
  // GPIO MODE (v1.9.8, unchanged): latch one low-side output, break-before-make.
  if (g_gearReqPend) {
    uint8_t req = g_gearReq;
    g_gearReqPend = false;
    if (req != g_gearCmd) {
      applyGearOutputs(0xFF);        // break
      g_gearBbmNext = req;
      g_gearBbmMs   = millis();
      Serial.printf("[GEAR] select -> %u (BBM)\n", req);
    }
  }
  if (g_gearBbmNext != 0xFF && millis() - g_gearBbmMs >= GEARSEL_BBM_MS) {
    uint8_t next = g_gearBbmNext;    // make
    g_gearBbmNext = 0xFF;
    if (next != 0xFF) applyGearOutputs(next);
    g_gearSelCnt++;
    g_gearLastMs = millis();
    Serial.printf("[GEAR] asserted %u  P=%d R=%d N=%d D=%d\n", next,
      next==GEAR_PARK, next==GEAR_REVERSE, next==GEAR_NEUTRAL, next==GEAR_DRIVE);
  }
#endif
}

// Pins to outputs + safe boot gear. Called FIRST in setup() — before WiFi, CAN,
// or anything that can stall — so the selector wires are never left floating.
static void initGearOutputs() {
#if (GEARSEL_MODE == GEARSEL_MODE_KEYPAD)
  // v1.9.9: KEYPAD mode deliberately commands NOTHING at boot, and leaves the
  // four GPIOs untouched (not even configured as outputs).
  //
  // The GPIO build asserted PARK here because floating selector wires are
  // dangerous. That reasoning does not carry over: a keypress is a momentary
  // request, not a held state, so there is nothing to hold — the VCU owns the
  // latched gear. Pressing PARK on every reset would mean an aem_node brownout
  // or watchdog reset COMMANDS A SHIFT TO PARK while driving. Staying silent is
  // strictly safer: a reset leaves the VCU in whatever gear it already had.
  // g_gearCmd stays 0xFF (never commanded); the D<->R interlock falls back to
  // driveState until the first real command (see requestGearSelect).
  Serial.printf("[GEAR] KEYPAD mode: no boot press. keys K%u=P K%u=R K%u=N K%u=D\n",
    GEARKEY_P_IDX + 1, GEARKEY_R_IDX + 1, GEARKEY_N_IDX + 1, GEARKEY_D_IDX + 1);
  return;
#else
  pinMode(GEAROUT_P_PIN, OUTPUT);
  pinMode(GEAROUT_R_PIN, OUTPUT);
  pinMode(GEAROUT_N_PIN, OUTPUT);
  pinMode(GEAROUT_D_PIN, OUTPUT);
  applyGearOutputs(GEARSEL_BOOT);
  Serial.printf("[GEAR] outputs init, boot gear=%u (P=%d R=%d N=%d D=%d, %s)\n",
    (unsigned)GEARSEL_BOOT, GEAROUT_P_PIN, GEAROUT_R_PIN, GEAROUT_N_PIN,
    GEAROUT_D_PIN, GEAROUT_ACTIVE_HIGH ? "active-HIGH" : "active-LOW");
#endif
}

// ── CAN decode — AEM VCU CAN Transmit Rev D ──────────────────────
void decodeAemFrame(uint32_t id, const uint8_t *d, uint8_t dlc) {
  g_lastCanRxMs = millis();
  switch (id) {

    case AEM_M100_VCU_STATES1:     // OPState, MC1Enable, HVIL, Run/Drive mode
      if (dlc < 8) break;
      g_aem.opState        = (uint8_t)mot_u(d, 18, 6);  // OPState sb=18 len=6
      g_aem.invState       = (uint8_t)mot_u(d, 30, 1);  // MC1Enable sb=30 len=1
      g_aem.hvilState      = (uint8_t)mot_u(d, 37, 1);  // HVIL_Main sb=37 len=1
      g_aem.contactorState = (uint8_t)mot_u(d, 34, 1);  // MC1ContEnable sb=34
      // VERIFY — trace shows byte0 upper nibble walking 4→5→6→7 during startup
      g_aem.vcuOpState  = (d[0] >> 4) & 0x0F;  // upper nibble: rough op state
      g_aem.vcuSubState = (d[0]) & 0x0F;         // lower nibble: rolling sub-state
      // v1.9 — candidate drive-mode/performance-level readback (your earlier note
      // put drive-map decode on M100 byte7). Captured raw; watch it on the
      // dashboard as you tap K6 to confirm it tracks the level, then set
      // g_dmReadback = DM_RB_M100B7 to enable auto-sync.
      g_m100b7   = d[7];
      g_m100b7Ms = millis();
      // v1.9.5 — independent gear cross-check (diagnostic; M108 stays authoritative)
      g_aem.gearXchk = decodeGearFromM100(d);
      g_aem.gearAgree = (g_aem.gearXchk == GEAR_UNKNOWN ||
                         g_aem.gearXchk == g_aem.driveState) ? 1 : 0;
      break;

    case AEM_M102_VCU_STATES2:     // Contactors enabled, IMD state
      if (dlc < 8) break;
      g_aem.imdState       = (uint8_t)mot_u(d, 52, 1);  // IMDState sb=52 len=1
      // Only update contactor if already decoded from M100
      if (mot_u(d, 56, 1)) g_aem.contactorState = 1;    // Contactors_Enabled sb=56
      // VERIFY — trace shows byte3 bit4 set at rest, clears at WOT → regen inhibit?
      g_aem.regenInhibit = (d[3] >> 4) & 0x01;
      break;

    case AEM_M106_DRIVER_INPUTS1:  // AccelPedal, Manual_Regen
      if (dlc < 8) break;
      // Direct byte reads — mot_u with Motorola sb=0 walks into negative byte indices
      // for byte-aligned signals. Trace confirms: byte0=0x00 rest, 0xFF WOT. Correct.
      // Factor 0.392157% means raw/255*100 = pct. ×2 for fixed-point storage.
      g_aem.appRaw        = d[0];  // APP1 raw 0-255, confirmed from trace
      g_aem.app2Raw       = d[1];  // APP2 raw mirrors APP1
      g_aem.throttlePctX2 = (uint8_t)((uint16_t)d[0] * 200 / 255); // 0-200 (= 0-100% ×2)
      // Manual_Regen: byte5 per Motorola sb=40→byte5 when startbit is LSB-of-byte convention
      // Use d[5] directly — same byte-alignment issue as APP
      g_aem.regenPctX2    = (uint8_t)((uint16_t)d[5] * 200 / 255);
      // VERIFY — byte4 = 0xE6 constant in all trace frames, meaning unknown
      g_aem.brakeStatus   = d[4];
      break;

    case AEM_M108_DRIVER_INPUTS2: {  // Gear switches → selector dir (v1.9.6)
      if (dlc < 8) break;
      g_aem.gearRaw = d[1] & GEAR_MASK;
      const uint8_t sel = decodeSelector(d);
      // Debounce the SELECTOR, not the final gear. The park brake is debounced
      // separately in pollParkBrake(); mixing the two here would let a brake
      // event restart the selector's debounce timer and vice versa.
      static uint8_t       gPend   = 0xFF;
      static unsigned long gPendMs = 0;
      if (sel != g_selState) {
        if (sel != gPend) { gPend = sel; gPendMs = millis(); }
        else if (millis() - gPendMs >= GEAR_DEBOUNCE_MS) {
          g_selState = sel;
          updateDriveState();          // selector changed -> recompose gear
        }
      } else {
        gPend = sel;
      }
      break;
    }

    case AEM_M114_VEHICLE_INPUTS2: // Coolant temps, speed_raw
      if (dlc < 4) break;
      // Motorola byte-aligned: MSB of byte N is at startbit (N×8)+7
      // Coolant_Temp1: byte1 → sb=15 len=8 signed °C
      g_aem.coolantTempX10  = (int16_t)((int8_t)d[1] * 10);
      // Coolant_Temp2: byte2 → sb=23 len=8 signed °C
      g_aem.coolant1TempX10 = (int16_t)((int8_t)d[2] * 10);
      // VERIFY — byte0 toggles 0x1E(30)↔0xC8(200) in trace during activity
      // Hypothesis: vehicle speed kph×0.1 (3.0 vs 20.0 kph) — needs load confirm
      g_aem.speedRaw = d[0];
      break;

    case AEM_M116_VEHICLE_INPUTS3: // Vehicle speed (mph), driveshaft RPM
      if (dlc < 5) break;
      // Vehicle_Speed: byte1 direct, mph unsigned
      {
        uint8_t mph = d[1];
        g_aem.speedKphX100 = (uint16_t)(mph * 160.934f + 0.5f);
      }
      // DriveShaft_Speed: bytes 3-4 big-endian uint16 rpm
      // v1.9.7 FIX (VERIFY): DBC sb=23 => bytes 2-3, not 3-4. Old: (d[3]<<8)|d[4]
      g_aem.rpm = (int16_t)((d[2] << 8) | d[3]);
      break;

    case AEM_M120_MOTOR_TORQUE1:   // Motor1 torque request & limit
      if (dlc < 8) break;
      // Motor1_Torque_Request: sb=12 len=12 signed factor=0.5 Nm
      g_aem.torqueActualX10 = (int16_t)(mot_s(d, 12, 12) * 5); // 0.5×10=5
      // Motor1_TqLimHi: sb=16 len=12 unsigned factor=0.5 Nm
      g_aem.torqueCmdX10    = (int16_t)(mot_u(d, 16, 12) * 5);
      break;

    case AEM_M122_MOTOR_TORQUE2:   // Motor1 creep torque, regen brake, trace-derived signals
      if (dlc < 8) break;
      // VERIFY — bytes 1-2 Motorola BE change with throttle: 0x71B8(idle)→0x77D0(WOT)
      // Scale unknown without RPM/torque reference — raw value stored for correlation
      g_aem.torqueCmdRaw = (int16_t)((d[1] << 8) | d[2]);
      // VERIFY — bytes 6+7 both go 0x01 at WOT, 0x00 at rest — torque enable flags
      g_aem.torqueEnableFlags = d[6];  // byte7 mirrors byte6
      break;

    case AEM_M144_VCU_FAULTS1:     // Full 56-bit VCU fault bitfield
      if (dlc < 7) break;
      g_aem.fault0   = d[0];
      g_aem.fault1   = d[1];
      g_aem.fault2   = d[2];
      g_aem.faultAny = ((d[0]|d[1]|d[2]|d[3]|d[4]|d[5]|d[6]) != 0) ? 1 : 0;
      g_aem.faultLevel = g_aem.faultAny ? 1 : 0;
      break;

    case AEM_M168_CUSTOMER_APP1:   // VCU-reported motor speed (Motorola BE, unsigned)
      if (dlc < 3) break;
      // MotorSpeed : 15|16@0+ (1,0) rpm — byte0=SOC_ChargeTarget, bytes1-2 BE
      g_aem.vcuMotorRpm = (uint16_t)((d[1] << 8) | d[2]);
      break;

    case INV_I1_MOTOR_POSITION:    // Tesla LDU measured motor speed (Intel LE, SIGNED)
      if (dlc < 4) break;
      // i1_Motor_Speed : 16|16@1- (1,0) rpm — bytes 2-3 little-endian, signed
      //   (bytes 0-1 = i1_Motor_Angle_Electrical, not decoded here)
      g_aem.invMotorRpm = (int16_t)(d[2] | (d[3] << 8));
      break;

    // Inverter frame — not in AEM VCU spec, decode pending inverter CAN doc
    case AEM_INV_STATUS:
      break;

    // 0x18EF2100 — CONTESTED ID. Keypad-trace evidence says this is the
    // VCU->keypad LED-latch feedback (src 0x00, dst 0x21), mirroring the keypad
    // EVENT frame layout: 04 1B 01 <key 1-8> <byte4=latch/color> <b5> FF FF.
    // (Older annotation called it inverter STATUS2 — unverified.) Decode ONLY
    // when the 04 1B 01 signature + valid key range match, so a genuine
    // inverter frame on this ID can't be misread as a latch. The K6 byte4 is a
    // candidate level readback — watch /dm/status "k6Latch" as you tap K6; if it
    // tracks the 4-level ring, enable it via /dm/readback?src=latch.
    case AEM_INV_STATUS2:
      if (dlc >= 5 && d[0] == 0x04 && d[1] == 0x1B && d[2] == 0x01 &&
          d[3] >= 1 && d[3] <= 8) {
        uint8_t k = d[3] - 1;                  // 0-based key
        g_keyLatch[k] = d[4];                  // per-key latch/color byte
        for (int i = 0; i < 8 && i < dlc; i++) g_ledLastFrame[i] = d[i];
        g_ledLastMs = millis();
        if (k == DM_K6_KEY_IDX) {              // K6 = drive-mode key
          g_k6Latch     = d[4];
          g_k6LatchSeen = true;
          g_k6LatchMs   = millis();
        }
      }
      break;

    default: break;
  }
}

// ── TWAI init / restart ───────────────────────────────────────────
// Restartable at runtime — called from setup() and from /can/mode/* handlers.
// LISTEN_ONLY is the safe default: TX pin is ignored, can't cause BUS_OFF.
// NORMAL is needed for heartbeat TX — only enable once wiring is confirmed.
bool initCan() {
  twai_mode_t mode = g_normalMode ? TWAI_MODE_NORMAL : TWAI_MODE_LISTEN_ONLY;
  twai_general_config_t gcfg = TWAI_GENERAL_CONFIG_DEFAULT(
    (gpio_num_t)CAN_TX_PIN, (gpio_num_t)CAN_RX_PIN, mode);
  gcfg.rx_queue_len = 64;   // continuous drain in canTask; deep enough for bursts + restart gap
  gcfg.tx_queue_len = 4;
  twai_timing_config_t tcfg = TWAI_TIMING_CONFIG_500KBITS();
  twai_filter_config_t fcfg = TWAI_FILTER_CONFIG_ACCEPT_ALL();
  if (twai_driver_install(&gcfg, &tcfg, &fcfg) != ESP_OK) {
    Serial.println("[CAN] driver install FAILED"); return false;
  }
  if (twai_start() != ESP_OK) {
    Serial.println("[CAN] start FAILED"); return false;
  }
  Serial.printf("[CAN] Bus B 500kbps ready (%s)\n",
    g_normalMode ? "NORMAL — HB TX enabled" : "LISTEN_ONLY — passive");
  return true;
}

// Tear down and restart TWAI with new mode — ~50ms gap in RX
void restartCan() {
  twai_stop();
  twai_driver_uninstall();
  delay(50);
  initCan();
}

// ── ESP-NOW ───────────────────────────────────────────────────────
// NOTE: arduino-esp32 3.3.8 uses wifi_tx_info_t* (not uint8_t*) for send CB
void onEspNowSent(const wifi_tx_info_t *tx_info, esp_now_send_status_t status) {
  static uint32_t failCnt = 0;
  if (status != ESP_NOW_SEND_SUCCESS && ++failCnt % 10 == 0)
    Serial.printf("[ESPNOW] tx fail count: %lu\n", failCnt);
}

// Drive-mode command in. Two forms (both set a target-level request consumed
// by the coordinator in aemkpTask; this runs in WiFi task context so it must
// NOT touch the keypad/TWAI directly):
//   [0xD1, mode ]  mode 0 -> DM_LEVEL_ECO, else -> DM_LEVEL_SPORT  (EAS contract)
//   [0xD2, level]  absolute performance level 0..DM_LEVELS-1
// arduino-esp32 3.3.8 recv cb signature: (const esp_now_recv_info_t*, ...).
void onEspNowRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
  (void)info;
  if (len < 2) return;
  if (data[0] == 0xD1) {                       // mode alias: 0=eco 1=sport 2=limp
    uint8_t lvl;
    switch (data[1]) {
      case 0:  lvl = DM_LEVEL_ECO;   break;
      case 1:  lvl = DM_LEVEL_SPORT; break;
      case 2:  lvl = DM_LEVEL_LIMP;  break;
      default: lvl = DM_LEVEL_SPORT; break;    // legacy: any nonzero -> sport
    }
    g_dmTargetReq  = lvl;
    g_dmReqPending = true;
  } else if (data[0] == 0xD2) {                // absolute level
    if (data[1] < DM_LEVELS) { g_dmTargetReq = data[1]; g_dmReqPending = true; }
  } else if (data[0] == 0xD3) {                // v1.9.8 GEAR SELECT from knob
    // [0xD3, gear] gear = GEAR_* codes: 1=P 2=N 3=D 4=R (0xFF = release all).
    // requestGearSelect() only sets flags — pin writes happen in loop()'s
    // sequencer, never in this WiFi-task callback. The knob confirms by
    // watching gearCmd (@92) in the broadcast status, and sees what the VCU
    // actually engaged in driveState.
    if (!requestGearSelect(data[1]))
      Serial.printf("[GEAR] ESP-NOW select %u rejected\n", data[1]);
  }
}

bool initEspNow() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP("aem-node", "aem12345", AEM_ESPNOW_CHANNEL);
  Serial.printf("[ESPNOW] AP MAC: %s  ch=%u\n",
    WiFi.softAPmacAddress().c_str(), AEM_ESPNOW_CHANNEL);
  if (esp_now_init() != ESP_OK) {
    Serial.println("[ESPNOW] init FAILED"); return false;
  }
  esp_now_register_send_cb(onEspNowSent);
  esp_now_register_recv_cb(onEspNowRecv);   // drive-mode command in ([0xD1,mode])
  esp_now_peer_info_t bp = {};
  memcpy(bp.peer_addr, BCAST_ADDR, 6);
  bp.channel = AEM_ESPNOW_CHANNEL;
  bp.ifidx   = WIFI_IF_AP;   // MUST match WiFi.mode(WIFI_AP) — fixes silent tx fail
  bp.encrypt = false;
  if (!esp_now_is_peer_exist(BCAST_ADDR)) esp_now_add_peer(&bp);
  Serial.println("[ESPNOW] ready");
  return true;
}

// ── OTA ───────────────────────────────────────────────────────────
#if AEM_OTA_ENABLED
void initOta() {
  ArduinoOTA.setHostname("aem-node");
  ArduinoOTA.setPassword("ski12345");
  ArduinoOTA.onStart([]() { g_canBusy = true; twai_stop(); Serial.println("[OTA] start"); });
  ArduinoOTA.onEnd([]()   { Serial.println("[OTA] done"); });
  ArduinoOTA.onError([](ota_error_t e) { Serial.printf("[OTA] err %u\n", e); twai_start(); g_canBusy = false; });
  ArduinoOTA.begin();
  Serial.println("[OTA] ready — aem-node");
}
#endif

// ── CAN drain ─────────────────────────────────────────────────────
void drainCan() {
  // Diagnostic: print TWAI bus state every 5s to serial
  // state: 1=RUNNING 2=BUS_OFF 3=RECOVERING 4=STOPPED
  // If rx_error_counter is climbing, baud rate is wrong or wiring is bad.
  // If state=BUS_OFF, TX/RX pins may be swapped, or no termination.
  static unsigned long lastStatMs = 0;
  if (millis() - lastStatMs > 5000) {
    lastStatMs = millis();
    twai_status_info_t s;
    if (twai_get_status_info(&s) == ESP_OK) {
      Serial.printf("[CAN] state=%d rxq=%lu rxerr=%lu txerr=%lu arblost=%lu buserr=%lu\n",
        (int)s.state, s.msgs_to_rx,
        s.rx_error_counter, s.tx_error_counter,
        s.arb_lost_count, s.bus_error_count);
    }
  }

  twai_message_t msg;
  int count = 0;
  while (count < 50 && twai_receive(&msg, 0) == ESP_OK) {
    tracePush(msg);
    decodeAemFrame(msg.identifier, msg.data, msg.data_length_code); // accept all frame types
    count++;
  }
}

// ── ESP-NOW broadcast ─────────────────────────────────────────────
void broadcastStatus() {
  g_aem.msgType   = AEM_MSG_TYPE;
  g_aem.protoVer  = AEM_PROTO_VER;
  g_aem.uptimeS   = millis() / 1000;
  g_aem.seq       = ++g_seq;
  g_aem.canActive = ((millis() - g_lastCanRxMs) < AEM_STALE_MS) ? 1 : 0;
  // v1.9 confirmed-level publication — EAS/infotainment subscribe to these.
  // driveMode now carries the performance LEVEL (0..DM_LEVELS-1); consumers map
  // level->ride-height etc. driveModeConfirmed = level synced to a readback.
  g_aem.driveMode          = g_dmLevel;                       // 0..N-1
  g_aem.driveModeConfirmed = g_dmSynced ? 1 : 0;
  g_aem.k6Latch            = g_k6LatchSeen ? g_k6Latch : 0xFF;
  esp_now_send(BCAST_ADDR, (uint8_t*)&g_aem, sizeof(g_aem));
}

// ── CAN heartbeat TX ──────────────────────────────────────────────
// Sends a single low-priority frame so the node appears in PCAN traces.
// 0x7FF is the highest numbered (lowest priority) standard 11-bit ID.
// Frame: [0xAE, 0x01, uptime_lo, uptime_hi]
//   0xAE = AEM node marker byte
//   0x01 = proto version
//   uptime bytes increment every second — confirms live node in trace
void sendHeartbeat() {
  if (!g_hbEnabled) return;
  if (g_canBusy) return;   // don't TX while TWAI is mid-restart
  unsigned long now = millis();
  if (now - g_lastHbMs < AEM_HB_MS) return;
  g_lastHbMs = now;

  uint32_t up = now / 1000;
  twai_message_t hb = {};
  hb.identifier        = AEM_HB_ID;
  hb.extd              = 0;
  hb.rtr               = 0;
  hb.data_length_code  = 4;
  hb.data[0]           = 0xAE;
  hb.data[1]           = 0x01;
  hb.data[2]           = (uint8_t)(up & 0xFF);
  hb.data[3]           = (uint8_t)((up >> 8) & 0xFF);

  esp_err_t err = twai_transmit(&hb, pdMS_TO_TICKS(5));  // 5ms timeout — don't block
  if (err != ESP_OK && err != ESP_ERR_TIMEOUT) {
    Serial.printf("[HB] tx err 0x%x\n", err);
  }
}

// ─────────────────────────────────────────────────────────────────
// Web server handlers
// ─────────────────────────────────────────────────────────────────
#if AEM_WEB_ENABLED

// ── /decoded — JSON ───────────────────────────────────────────────
void handleDecoded() {
  bool active = (millis() - g_lastCanRxMs) < AEM_STALE_MS;
  char buf[1500];   // v1.9.7 — grew for motor-speed fields
  snprintf(buf, sizeof(buf),
    "{"
    "\"canActive\":%u,\"uptimeS\":%lu,\"seq\":%lu,"
    "\"rpm\":%d,\"torqueActual\":%.1f,\"torqueCmd\":%.1f,"
    "\"powerKw\":%.2f,\"dcA\":%.1f,\"dcV\":%.1f,"
    "\"throttlePct\":%.1f,\"regenPct\":%.1f,"
    "\"motorTempC\":%.1f,\"invTempC\":%.1f,\"coolantTempC\":%.1f,"
    "\"opState\":%u,\"faultLevel\":%u,\"contactorState\":%u,"
    "\"hvilState\":%u,\"imdState\":%u,\"chargeState\":%u,"
    "\"driveState\":%u,\"invState\":%u,"
    "\"speedKph\":%.2f,\"odomKm\":%u,"
    "\"packV\":%.1f,\"packI\":%.1f,\"packPowerKw\":%.2f,"
    "\"soc\":%.2f,\"dcl\":%.1f,\"ccl\":%.1f,"
    "\"coolant1TempC\":%.1f,"
    "\"fault0\":\"0x%02X\",\"fault1\":\"0x%02X\",\"fault2\":\"0x%02X\",\"faultAny\":%u,"
    "\"m2rpm\":%d,\"m2torqueActual\":%.1f,\"m2powerKw\":%.2f,"
    "\"m2motorTempC\":%.1f,\"m2invTempC\":%.1f,"
    "\"vcuOpState\":%u,\"vcuSubState\":%u,"
    "\"appRaw\":%u,\"app2Raw\":%u,\"brakeStatus\":\"0x%02X\","
    "\"speedRaw\":%u,"
    "\"torqueCmdRaw\":%d,\"torqueEnableFlags\":%u,"
    "\"regenInhibit\":%u,"
    "\"driveLevel\":%u,\"driveLevelSynced\":%u,\"driveReadback\":%d,"
    "\"m100b7\":%u,\"k6Latch\":\"0x%02X\",\"k6LatchSeen\":%s,"
    "\"gearRaw\":\"0x%02X\",\"gearXchk\":%u,\"gearAgree\":%u,"
    "\"parkBrake\":%u,\"selState\":%u,"
    "\"vcuMotorRpm\":%u,\"invMotorRpm\":%d"
    "}",
    active ? 1 : 0,
    g_aem.uptimeS, g_aem.seq,
    g_aem.rpm,
    g_aem.torqueActualX10  * 0.1f,
    g_aem.torqueCmdX10     * 0.1f,
    g_aem.powerKwX100      * 0.01f,
    g_aem.dcAX10           * 0.1f,
    g_aem.dcVX10           * 0.1f,
    g_aem.throttlePctX2    * 0.5f,
    g_aem.regenPctX2       * 0.5f,
    g_aem.motorTempX10     * 0.1f,
    g_aem.invTempX10       * 0.1f,
    g_aem.coolantTempX10   * 0.1f,
    g_aem.opState, g_aem.faultLevel, g_aem.contactorState,
    g_aem.hvilState, g_aem.imdState, g_aem.chargeState,
    g_aem.driveState, g_aem.invState,
    g_aem.speedKphX100     * 0.01f,
    g_aem.odomKm,
    g_aem.packVX10         * 0.1f,
    g_aem.packIX10         * 0.1f,
    g_aem.packPowerKwX100  * 0.01f,
    g_aem.socX100          * 0.01f,
    g_aem.dclX10           * 0.1f,
    g_aem.cclX10           * 0.1f,
    g_aem.coolant1TempX10  * 0.1f,
    g_aem.fault0, g_aem.fault1, g_aem.fault2, g_aem.faultAny,
    g_aem.m2rpm,
    g_aem.m2torqueActualX10 * 0.1f,
    g_aem.m2powerKwX100     * 0.01f,
    g_aem.m2motorTempX10    * 0.1f,
    g_aem.m2invTempX10      * 0.1f,
    g_aem.vcuOpState, g_aem.vcuSubState,
    g_aem.appRaw, g_aem.app2Raw, g_aem.brakeStatus,
    g_aem.speedRaw,
    g_aem.torqueCmdRaw, g_aem.torqueEnableFlags,
    g_aem.regenInhibit,
    g_dmLevel, (g_dmSynced ? 1 : 0), (int)g_dmReadback,
    g_m100b7, (g_k6LatchSeen ? g_k6Latch : 0xFF), (g_k6LatchSeen ? "true" : "false"),
    g_aem.gearRaw, g_aem.gearXchk, g_aem.gearAgree,
    g_aem.parkBrake, g_selState,
    g_aem.vcuMotorRpm, g_aem.invMotorRpm
  );
  g_web.sendHeader("Access-Control-Allow-Origin", "*");
  g_web.send(200, "application/json", buf);
}

// ── /can/raw — JSON trace buffer ──────────────────────────────────
void handleCanRaw() {
  // Snapshot under lock
  portENTER_CRITICAL(&g_traceMux);
  int count = g_traceCount;
  int head  = g_traceHead;
  TraceFrame snap[AEM_TRACE_DEPTH];
  memcpy(snap, g_trace, sizeof(g_trace));
  portEXIT_CRITICAL(&g_traceMux);

  g_web.setContentLength(CONTENT_LENGTH_UNKNOWN);
  g_web.sendHeader("Access-Control-Allow-Origin", "*");
  g_web.sendHeader("Content-Disposition", "attachment; filename=\"aem_can_trace.json\"");
  g_web.send(200, "application/json", "");

  g_web.sendContent("[");
  int start = (count < AEM_TRACE_DEPTH) ? 0 : (head % AEM_TRACE_DEPTH);
  bool first = true;
  for (int i = 0; i < count; i++) {
    int idx = (start + i) % AEM_TRACE_DEPTH;
    char row[160];
    char bytes[32] = "";
    for (int b = 0; b < snap[idx].dlc && b < 8; b++) {
      char tmp[6];
      snprintf(tmp, sizeof(tmp), "%s%02X", b ? " " : "", snap[idx].data[b]);
      strncat(bytes, tmp, sizeof(bytes) - strlen(bytes) - 1);
    }
    snprintf(row, sizeof(row),
      "%s{\"ts\":%lu,\"id\":\"0x%03lX\",\"extd\":%u,\"dlc\":%u,\"data\":\"%s\"}",
      first ? "" : ",",
      snap[idx].tsMs, snap[idx].id, snap[idx].extd, snap[idx].dlc, bytes);
    g_web.sendContent(row);
    first = false;
  }
  g_web.sendContent("]");
  g_web.sendContent("");
}

// ── /can/clear ────────────────────────────────────────────────────
void handleCanClear() {
  portENTER_CRITICAL(&g_traceMux);
  g_traceHead  = 0;
  g_traceCount = 0;
  memset(g_trace, 0, sizeof(g_trace));
  portEXIT_CRITICAL(&g_traceMux);
  g_web.sendHeader("Access-Control-Allow-Origin", "*");
  g_web.send(200, "text/plain", "ok");
}

// ── /can/poll — lightweight JSON for live trace tail ─────────────
// Returns only the last N rows (browser tracks seq to avoid full reload)
void handleCanPoll() {
  int sinceSeq = 0;
  if (g_web.hasArg("since")) sinceSeq = g_web.arg("since").toInt();

  portENTER_CRITICAL(&g_traceMux);
  int count = g_traceCount;
  int head  = g_traceHead;
  TraceFrame snap[AEM_TRACE_DEPTH];
  memcpy(snap, g_trace, sizeof(g_trace));
  portEXIT_CRITICAL(&g_traceMux);

  g_web.setContentLength(CONTENT_LENGTH_UNKNOWN);
  g_web.sendHeader("Access-Control-Allow-Origin", "*");
  g_web.send(200, "application/json", "");

  char hdr[48];
  snprintf(hdr, sizeof(hdr), "{\"total\":%d,\"frames\":[", head);
  g_web.sendContent(hdr);

  int start = (count < AEM_TRACE_DEPTH) ? 0 : (head % AEM_TRACE_DEPTH);
  bool first = true;
  for (int i = 0; i < count; i++) {
    int globalSeq = (head - count) + i;
    if (globalSeq <= sinceSeq) continue;
    int idx = (start + i) % AEM_TRACE_DEPTH;
    char row[160];
    char bytes[32] = "";
    for (int b = 0; b < snap[idx].dlc && b < 8; b++) {
      char tmp[6];
      snprintf(tmp, sizeof(tmp), "%s%02X", b ? " " : "", snap[idx].data[b]);
      strncat(bytes, tmp, sizeof(bytes) - strlen(bytes) - 1);
    }
    snprintf(row, sizeof(row),
      "%s{\"seq\":%d,\"ts\":%lu,\"id\":\"0x%03lX\",\"extd\":%u,\"dlc\":%u,\"data\":\"%s\"}",
      first ? "" : ",",
      globalSeq, snap[idx].tsMs, snap[idx].id, snap[idx].extd, snap[idx].dlc, bytes);
    g_web.sendContent(row);
    first = false;
  }
  g_web.sendContent("]}");
  g_web.sendContent("");
}

// ── / — status dashboard (single scrolling page, no tabs) ─────────
void handleRoot() {
  static const char PAGE[] PROGMEM = R"rawhtml(
<!DOCTYPE html><html lang="en"><head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>AEM NODE</title>
<style>
  @import url('https://fonts.googleapis.com/css2?family=Share+Tech+Mono&family=Barlow+Condensed:wght@300;600;800&display=swap');
  :root{
    --bg:#0a0c0f;--panel:#111318;--border:#1e2228;--accent:#e8a020;
    --green:#39ff14;--red:#ff3030;--dim:#4a5060;--text:#c8cdd8;
    --font-mono:'Share Tech Mono',monospace;
    --font-ui:'Barlow Condensed',sans-serif;
  }
  *{box-sizing:border-box;margin:0;padding:0}
  body{background:var(--bg);color:var(--text);font-family:var(--font-ui);font-size:14px;min-height:100vh;padding:12px}
  .hdr{display:flex;align-items:center;gap:12px;padding:8px 0 14px;border-bottom:1px solid var(--border);margin-bottom:16px;flex-wrap:wrap}
  .hdr h1{font-size:26px;font-weight:800;letter-spacing:3px;color:var(--accent);text-transform:uppercase}
  .hdr .sub{font-size:11px;color:var(--dim);letter-spacing:2px;text-transform:uppercase}
  .hdr-right{margin-left:auto;display:flex;gap:8px;align-items:center;flex-wrap:wrap}
  .pill{font-family:var(--font-mono);font-size:11px;padding:2px 8px;border-radius:2px;border:1px solid;white-space:nowrap}
  .pill.ok{color:var(--green);border-color:var(--green)}
  .pill.err{color:var(--red);border-color:var(--red)}
  .pill.dim{color:var(--dim);border-color:var(--dim)}
  .pill.hb-on{color:var(--accent);border-color:var(--accent);cursor:pointer;background:rgba(232,160,32,0.08)}
  .pill.hb-off{color:var(--dim);border-color:var(--dim);cursor:pointer}
  /* section headers */
  .sec{margin-bottom:20px}
  .sec-title{font-size:10px;font-weight:600;letter-spacing:3px;text-transform:uppercase;
    color:var(--accent);margin-bottom:8px;padding-bottom:4px;border-bottom:1px solid var(--border)}
  /* field grids */
  .grid{display:grid;grid-template-columns:repeat(auto-fill,minmax(160px,1fr));gap:6px}
  .field{background:var(--panel);border:1px solid var(--border);padding:8px 10px;border-radius:2px}
  .field .lbl{font-size:9px;letter-spacing:1.5px;text-transform:uppercase;color:var(--dim);margin-bottom:2px}
  .field .val{font-family:var(--font-mono);font-size:20px;color:var(--text)}
  .field .unit{font-size:10px;color:var(--dim);margin-left:3px}
  .field .val.grn{color:var(--green)}
  .field .val.red{color:var(--red)}
  .field .val.amb{color:var(--accent)}
  /* state badges row */
  .badges{display:flex;flex-wrap:wrap;gap:6px;margin-bottom:14px}
  .badge{padding:5px 10px;border:1px solid var(--border);background:var(--panel);
    border-radius:2px;font-family:var(--font-mono);font-size:11px}
  .badge .bl{color:var(--dim);font-size:9px;display:block;letter-spacing:1px;text-transform:uppercase}
  .badge .bv{color:var(--text)}
  /* fault strip */
  .fstrip{background:var(--panel);border:1px solid var(--border);padding:8px 12px;
    font-family:var(--font-mono);font-size:12px;display:flex;gap:20px;
    align-items:center;margin-bottom:14px;border-radius:2px;flex-wrap:wrap}
  .fstrip .fl{color:var(--dim);font-size:9px;letter-spacing:1px;text-transform:uppercase;display:block}
  .fok{color:var(--green)}.ferr{color:var(--red);font-weight:bold}
  /* CAN trace */
  .trace-bar{display:flex;gap:8px;align-items:center;margin-bottom:8px;flex-wrap:wrap}
  .trace-bar input{background:var(--panel);border:1px solid var(--border);color:var(--text);
    font-family:var(--font-mono);font-size:12px;padding:4px 8px;border-radius:2px;width:130px}
  .btn{background:transparent;border:1px solid var(--border);color:var(--text);
    font-family:var(--font-mono);font-size:11px;letter-spacing:1px;text-transform:uppercase;
    padding:4px 12px;cursor:pointer;border-radius:2px;transition:all .15s}
  .btn:hover{border-color:var(--accent);color:var(--accent)}
  .btn.live{border-color:var(--green);color:var(--green)}
  .tstats{font-family:var(--font-mono);font-size:11px;color:var(--dim);margin-left:auto}
  .ttable-wrap{height:380px;overflow-y:auto;border:1px solid var(--border);
    background:var(--panel);border-radius:2px;margin-bottom:14px}
  table{width:100%;border-collapse:collapse;font-family:var(--font-mono);font-size:12px}
  thead th{position:sticky;top:0;background:#0d1014;color:var(--dim);font-weight:400;
    letter-spacing:1px;text-transform:uppercase;padding:5px 8px;text-align:left;
    border-bottom:1px solid var(--border)}
  tbody tr{border-bottom:1px solid #15181e}
  tbody tr:hover{background:#181c22}
  tbody td{padding:3px 8px;white-space:nowrap}
  .idk{color:var(--accent)}.idu{color:var(--text)}
  .eb{font-size:9px;padding:1px 4px;border-radius:2px;background:#1a1e26;border:1px solid #223}
  .ee{color:#8898cc}.es{color:#445}
  .bc{letter-spacing:1px;color:#7a8898}
  /* JSON out */
  .json-out{font-family:var(--font-mono);font-size:12px;background:var(--panel);
    border:1px solid var(--border);padding:12px;border-radius:2px;overflow:auto;
    max-height:400px;color:var(--text);white-space:pre-wrap;word-break:break-all;
    margin-bottom:14px}
  .divider{border:none;border-top:1px solid var(--border);margin:20px 0}
  .meta{font-family:var(--font-mono);font-size:10px;color:var(--dim);
    display:flex;gap:20px;flex-wrap:wrap;margin-top:4px}
</style>
</head>
<body>

<div class="hdr">
  <h1>AEM NODE <span style="color:var(--green);font-size:18px;vertical-align:middle">v1.9.8</span></h1>
  <span class="sub">VCU275 CAN3 · SKI · GEAR-BY-WIRE</span>
  <div class="hdr-right">
    <a class="pill hb-on" href="/update" style="text-decoration:none" title="ElegantOTA firmware update — CAN TX pauses during flash, node reboots after">⬆ OTA</a>
    <span class="pill hb-off" id="pill-hb" onclick="toggleHb()" title="Toggle CAN heartbeat 0x7FF — only works in NORMAL mode">HB OFF</span>
    <span class="pill hb-off" id="pill-mode" onclick="toggleMode()" title="Toggle LISTEN-ONLY vs NORMAL mode (NORMAL needed for HB TX)">LISTEN</span>
    <span class="pill dim" id="pill-can">CAN —</span>
    <span class="pill dim" id="pill-uptime">0s</span>
  </div>
</div>

<!-- ── STATE BADGES ── -->
<div class="badges">
  <div class="badge"><span class="bl">Op State</span><span class="bv" id="s-op">—</span></div>
  <div class="badge"><span class="bl">Drive</span><span class="bv" id="s-drv">—</span></div>
  <div class="badge"><span class="bl">Gear Raw</span><span class="bv" id="s-graw">—</span></div>
  <div class="badge"><span class="bl">Inverter</span><span class="bv" id="s-inv">—</span></div>
  <div class="badge"><span class="bl">Charge</span><span class="bv" id="s-chg">—</span></div>
  <div class="badge"><span class="bl">Contactor</span><span class="bv" id="s-con">—</span></div>
  <div class="badge"><span class="bl">HVIL</span><span class="bv" id="s-hv">—</span></div>
  <div class="badge"><span class="bl">IMD</span><span class="bv" id="s-imd">—</span></div>
  <div class="badge"><span class="bl">Fault Level</span><span class="bv" id="s-flvl">—</span></div>
</div>

<!-- ── FAULT STRIP ── -->
<div class="fstrip">
  <div><span class="fl">Faults</span><span id="f-any" class="fok">CLEAR</span></div>
  <div><span class="fl">F0</span><span id="f-0" class="fok">0x00</span></div>
  <div><span class="fl">F1</span><span id="f-1" class="fok">0x00</span></div>
  <div><span class="fl">F2</span><span id="f-2" class="fok">0x00</span></div>
</div>

<!-- ── MOTOR 1 ── -->
<div class="sec">
  <div class="sec-title">Motor 1</div>
  <div class="grid">
    <div class="field"><div class="lbl">RPM</div><div class="val amb" id="d-rpm">—<span class="unit">rpm</span></div></div>
    <div class="field"><div class="lbl">Torque Actual</div><div class="val" id="d-trqA">—<span class="unit">Nm</span></div></div>
    <div class="field"><div class="lbl">Torque Cmd</div><div class="val" id="d-trqC">—<span class="unit">Nm</span></div></div>
    <div class="field"><div class="lbl">Power</div><div class="val" id="d-pwr">—<span class="unit">kW</span></div></div>
    <div class="field"><div class="lbl">DC Current</div><div class="val" id="d-dcA">—<span class="unit">A</span></div></div>
    <div class="field"><div class="lbl">DC Voltage</div><div class="val" id="d-dcV">—<span class="unit">V</span></div></div>
    <div class="field"><div class="lbl">Throttle</div><div class="val" id="d-thr">—<span class="unit">%</span></div></div>
    <div class="field"><div class="lbl">Regen</div><div class="val" id="d-rgn">—<span class="unit">%</span></div></div>
  </div>
</div>

<!-- ── TEMPS ── -->
<div class="sec">
  <div class="sec-title">Temps</div>
  <div class="grid">
    <div class="field"><div class="lbl">Motor</div><div class="val" id="d-mT">—<span class="unit">°C</span></div></div>
    <div class="field"><div class="lbl">Inverter HS</div><div class="val" id="d-iT">—<span class="unit">°C</span></div></div>
    <div class="field"><div class="lbl">Coolant</div><div class="val" id="d-cT">—<span class="unit">°C</span></div></div>
    <div class="field"><div class="lbl">Coolant Aux</div><div class="val" id="d-c1T">—<span class="unit">°C</span></div></div>
  </div>
</div>

<!-- ── PACK ── -->
<div class="sec">
  <div class="sec-title">Pack (VCU view)</div>
  <div class="grid">
    <div class="field"><div class="lbl">Pack V</div><div class="val grn" id="d-pV">—<span class="unit">V</span></div></div>
    <div class="field"><div class="lbl">Pack I</div><div class="val" id="d-pI">—<span class="unit">A</span></div></div>
    <div class="field"><div class="lbl">Pack Power</div><div class="val" id="d-pP">—<span class="unit">kW</span></div></div>
    <div class="field"><div class="lbl">SOC</div><div class="val grn" id="d-soc">—<span class="unit">%</span></div></div>
    <div class="field"><div class="lbl">DCL</div><div class="val" id="d-dcl">—<span class="unit">A</span></div></div>
    <div class="field"><div class="lbl">CCL</div><div class="val" id="d-ccl">—<span class="unit">A</span></div></div>
  </div>
</div>

<!-- ── VEHICLE ── -->
<div class="sec">
  <div class="sec-title">Vehicle</div>
  <div class="grid">
    <div class="field"><div class="lbl">Speed</div><div class="val" id="d-spd">—<span class="unit">km/h</span></div></div>
    <div class="field"><div class="lbl">Odometer</div><div class="val" id="d-odo">—<span class="unit">km</span></div></div>
    <div class="field"><div class="lbl">VCU Motor RPM</div><div class="val" id="d-vcurpm">—<span class="unit">rpm</span></div></div>
    <div class="field"><div class="lbl">Inv Motor RPM</div><div class="val" id="d-invrpm">—<span class="unit">rpm</span></div></div>
  </div>
</div>

<!-- ── MOTOR 2 ── -->
<div class="sec">
  <div class="sec-title">Motor 2 (dual-motor)</div>
  <div class="grid">
    <div class="field"><div class="lbl">M2 RPM</div><div class="val" id="d-m2rpm">—<span class="unit">rpm</span></div></div>
    <div class="field"><div class="lbl">M2 Torque</div><div class="val" id="d-m2trq">—<span class="unit">Nm</span></div></div>
    <div class="field"><div class="lbl">M2 Power</div><div class="val" id="d-m2pwr">—<span class="unit">kW</span></div></div>
    <div class="field"><div class="lbl">M2 Motor °C</div><div class="val" id="d-m2mT">—<span class="unit">°C</span></div></div>
    <div class="field"><div class="lbl">M2 Inv °C</div><div class="val" id="d-m2iT">—<span class="unit">°C</span></div></div>
  </div>
</div>

<div class="meta" style="margin-bottom:20px">
  <span>seq: <span id="m-seq">—</span></span>
  <span>uptime: <span id="m-uptime">—</span>s</span>
  <span>struct: 87 bytes</span>
  <span>⚠ all AEM IDs VERIFY</span>
</div>

<hr class="divider">

<!-- ── CAN TRACE ── -->
<div class="sec">
  <div class="sec-title">CAN Trace</div>
  <div class="trace-bar">
    <input id="filter-id" placeholder="Filter ID e.g. 0C0" oninput="applyFilter()">
    <button class="btn" id="btn-live" onclick="toggleLive()">◼ PAUSED</button>
    <button class="btn" onclick="clearTrace()">CLEAR</button>
    <button class="btn" onclick="downloadCSV()">↓ CSV</button>
    <button class="btn" onclick="downloadJSON()">↓ JSON</button>
    <span class="tstats" id="trace-stats">0 frames</span>
  </div>
  <div class="ttable-wrap">
    <table>
      <thead><tr>
        <th>Seq</th><th>ms</th><th>ID</th><th>Type</th><th>DLC</th><th>Data</th><th>Label</th>
      </tr></thead>
      <tbody id="trace-body"></tbody>
    </table>
  </div>
</div>

<hr class="divider">

<!-- ── GEAR SELECT (shifter knob → ESP-NOW → GPIO outputs) v1.9.8 ── -->
<div class="sec">
  <div class="sec-title">Gear Select — Shifter Knob / GPIO Outputs</div>
  <div style="display:flex;gap:8px;align-items:center;margin-bottom:12px;flex-wrap:wrap">
    <button class="btn gsel" id="gs-p" onclick="gearSel('p')" style="font-size:16px;padding:8px 20px">P</button>
    <button class="btn gsel" id="gs-r" onclick="gearSel('r')" style="font-size:16px;padding:8px 20px">R</button>
    <button class="btn gsel" id="gs-n" onclick="gearSel('n')" style="font-size:16px;padding:8px 20px">N</button>
    <button class="btn gsel" id="gs-d" onclick="gearSel('d')" style="font-size:16px;padding:8px 20px">D</button>
    <span style="width:1px;height:20px;background:var(--border);margin:0 4px"></span>
    <button class="btn" onclick="gearSel('off')" title="Release all four outputs (0xFF)">RELEASE ALL</button>
    <span class="pill dim" id="gs-agree">—</span>
  </div>
  <div class="grid">
    <div class="field"><div class="lbl">Commanded (knob/web)</div><div class="val amb" id="gs-cmd">—</div></div>
    <div class="field"><div class="lbl">VCU Confirmed</div><div class="val grn" id="gs-vcu">—</div></div>
    <div class="field"><div class="lbl">M108 Contacts</div><div class="val" id="gs-raw">—</div></div>
    <div class="field"><div class="lbl">Park Brake</div><div class="val" id="gs-pb">—</div></div>
    <div class="field"><div class="lbl">Selects / Rejects</div><div class="val" id="gs-cnt">—</div></div>
    <div class="field"><div class="lbl">Last Select</div><div class="val" id="gs-age">—<span class="unit">s ago</span></div></div>
  </div>
  <div style="font-size:10px;color:var(--dim);margin-top:8px">
    Buttons here do exactly what the knob's ESP-NOW [0xD3,gear] does — same queue, same
    interlock, same GPIO outputs (P=7 R=8 N=9 D=10, latched, break-before-make).
    COMMANDED = what the outputs are asserting. VCU CONFIRMED = what M108 says the VCU
    accepted. Green MATCH pill = the loop is closed and the system works. D↔R above
    5 km/h is rejected (interlock).
  </div>
</div>

<hr class="divider">

<!-- ── AEM KEYPAD EMULATOR ── -->
<div class="sec">
  <div class="sec-title">AEM Keypad Emulator — 0x18EFFF21</div>
  <div style="display:flex;gap:8px;align-items:center;margin-bottom:12px;flex-wrap:wrap">
    <button class="btn" id="pill-aemkp" onclick="toggleAemkp()">AEM KP OFF</button>
    <span class="pill dim" id="aemkp-mask">mask: 0x00</span>
    <span style="font-size:10px;color:var(--dim);margin-left:4px">Requires NORMAL mode · 100ms status heartbeat + press/release events</span>
  </div>
  <div style="display:grid;grid-template-columns:repeat(4,1fr);gap:6px;max-width:500px">
    <button class="btn aemkp-key" id="ak1" onclick="aemkpKey(1)">K1</button>
    <button class="btn aemkp-key" id="ak2" onclick="aemkpKey(2)">K2</button>
    <button class="btn aemkp-key" id="ak3" onclick="aemkpKey(3)">K3</button>
    <button class="btn aemkp-key" id="ak4" onclick="aemkpKey(4)">K4</button>
    <button class="btn aemkp-key" id="ak5" onclick="aemkpKey(5)">K5</button>
    <button class="btn aemkp-key" id="ak6" onclick="aemkpKey(6)">K6</button>
    <button class="btn aemkp-key" id="ak7" onclick="aemkpKey(7)">K7</button>
    <button class="btn aemkp-key" id="ak8" onclick="aemkpKey(8)">K8</button>
  </div>
  <div style="font-size:10px;color:var(--dim);margin-top:8px">
    Click = 200ms momentary press (press event → mask bit set → release event).
    Hold/latch via API: POST /aemkp/hold?key=N&state=1|0
  </div>
</div>

<hr class="divider">

<!-- ── DRIVE MODE (K6 coordinator) ── -->
<div class="sec">
  <div class="sec-title">Drive Mode — K6 Performance-Level Ring (up-only, 4 levels)</div>
  <div style="display:flex;gap:8px;align-items:center;margin-bottom:10px;flex-wrap:wrap">
    <button class="btn dm-lvl" id="dm-l0" onclick="dmLevel(0)">L0</button>
    <button class="btn dm-lvl" id="dm-l1" onclick="dmLevel(1)">L1</button>
    <button class="btn dm-lvl" id="dm-l2" onclick="dmLevel(2)">L2</button>
    <button class="btn dm-lvl" id="dm-l3" onclick="dmLevel(3)">L3</button>
    <span style="width:1px;height:20px;background:var(--border);margin:0 4px"></span>
    <button class="btn" id="dm-eco"   onclick="dmMode('eco')">ECO</button>
    <button class="btn" id="dm-sport" onclick="dmMode('sport')">SPORT</button>
    <button class="btn" id="dm-limp"  onclick="dmMode('limp')" style="border-color:var(--red);color:var(--red)" title="Force performance level 3 (limp) — triggers TBD">LIMP</button>
    <span class="pill dim" id="dm-level-pill">level: —</span>
    <span class="pill dim" id="dm-sync-pill">—</span>
  </div>
  <div class="grid">
    <div class="field"><div class="lbl">Current Level</div><div class="val amb" id="dm-level">—</div></div>
    <div class="field"><div class="lbl">Target</div><div class="val" id="dm-target">—</div></div>
    <div class="field"><div class="lbl">Pulses Left</div><div class="val" id="dm-pulses">—</div></div>
    <div class="field"><div class="lbl">M100 byte7</div><div class="val" id="dm-m100b7">—</div></div>
    <div class="field"><div class="lbl">K6 Latch byte4</div><div class="val" id="dm-latch">—</div></div>
    <div class="field"><div class="lbl">Readback Src</div><div class="val" id="dm-rb">—</div></div>
  </div>
  <div style="display:flex;gap:8px;align-items:center;margin-top:10px;flex-wrap:wrap">
    <span style="font-size:10px;color:var(--dim);text-transform:uppercase;letter-spacing:1px">Set current (no pulse):</span>
    <button class="btn" onclick="dmSync(0)">=0</button>
    <button class="btn" onclick="dmSync(1)">=1</button>
    <button class="btn" onclick="dmSync(2)">=2</button>
    <button class="btn" onclick="dmSync(3)">=3</button>
    <span style="width:1px;height:20px;background:var(--border);margin:0 4px"></span>
    <span style="font-size:10px;color:var(--dim);text-transform:uppercase;letter-spacing:1px">Readback:</span>
    <button class="btn" id="dm-rb-none"  onclick="dmRb('none')">OFF</button>
    <button class="btn" id="dm-rb-m100"  onclick="dmRb('m100')">M100b7</button>
    <button class="btn" id="dm-rb-latch" onclick="dmRb('latch')">LATCH</button>
  </div>
  <div style="font-family:var(--font-mono);font-size:11px;color:var(--dim);margin-top:8px">
    Last 0x18EF2100: <span id="dm-led" style="color:#7a8898">—</span>
  </div>
  <div style="font-size:10px;color:var(--dim);margin-top:6px">
    Dead-reckoned: firmware counts its own K6 pulses since it's the only thing pressing K6.
    To map sport/eco: tap L0..L3, watch what the VCU does, set DM_LEVEL_ECO/SPORT in firmware.
    Find which of M100 byte7 / K6 latch tracks the level → click that Readback button to auto-sync.
    If the firmware's level ever drifts from reality, use "Set current" to resync without pulsing.
  </div>
</div>

<hr class="divider">

<!-- ── JSON ── -->
<div class="sec">
  <div class="sec-title">JSON — /decoded</div>
  <div style="display:flex;gap:8px;margin-bottom:8px">
    <button class="btn" onclick="refreshRaw()">Refresh</button>
    <button class="btn" onclick="copyRaw()">Copy</button>
  </div>
  <div class="json-out" id="raw-out">—</div>
</div>

<script>
const KNOWN={
  '0x2F0A000':'M100 VCU States1','0x2F0A002':'M102 VCU States2',
  '0x2F0A004':'M104 VCU States3','0x2F0A006':'M106 Driver Inputs1',
  '0x2F0A008':'M108 Driver Inputs2','0x2F0A012':'M112 Vehicle Inputs1',
  '0x2F0A014':'M114 Vehicle Inputs2','0x2F0A016':'M116 Vehicle Inputs3',
  '0x2F0A018':'M118 Vehicle Inputs4','0x2F0A020':'M120 Motor Torque1',
  '0x2F0A022':'M122 Motor Torque2','0x2F0A024':'M124 Motor Torque3',
  '0x2F0A026':'M126 Motor Torque4','0x2F0A028':'M128 Motor Torque5',
  '0x2F0A036':'M136 Motor Speed1','0x2F0A038':'M138 Motor Speed2',
  '0x2F0A040':'M140 Motor Speed3','0x2F0A044':'M144 VCU Faults1',
  '0x1DD1800':'INV STATUS','0x18EF2100':'KEYPAD LED FB?',
  '0x7FF':'AEM NODE HB','0x18EFFF21':'AEM KEYPAD TX'
};
const OP=['INIT','PRECHG','HV_RDY','RUN','CHG','FAULT','SHTDN'];
const DR=['INIT','PARK','NEUTRAL','DRIVE','REVERSE','FAULT'];
const IN=['OFF','PRECHG','READY','RUNNING','FAULT'];
const CH=['UNPLUGGED','PLUGGED','CHARGING','DONE'];
const FL=['NONE','WARN','LIMP','SHUTDOWN'];
function sl(id,v){const e=document.getElementById(id);if(e)e.firstChild.nodeValue=v}
function st(id,v){const e=document.getElementById(id);if(e)e.textContent=v}
function lbl(a,v){return a[v]!==undefined?a[v]:'?'+v}

function updateDecoded(d){
  const ok=d.canActive;
  const cp=document.getElementById('pill-can');
  cp.textContent=ok?'CAN OK':'CAN STALE';
  cp.className='pill '+(ok?'ok':'err');
  st('pill-uptime',d.uptimeS+'s');
  st('s-op',lbl(OP,d.opState));
  st('s-drv',lbl(DR,d.driveState));
  // v1.9.5 — raw M108 selector contacts + M100 cross-check agreement
  {const g=document.getElementById('s-graw');
   if(g){g.textContent=(d.gearRaw||'0x00')+(d.gearAgree?'':' ✗XCHK');
         g.style.color=d.gearAgree?'':'#e05252';}}
  st('s-inv',lbl(IN,d.invState));
  st('s-chg',lbl(CH,d.chargeState));
  const cs=d.contactorState||0;
  st('s-con',((cs&2)?'POS ':'')+((cs&1)?'NEG ':'')+((cs&4)?'PRECHG':'')||'OPEN');
  st('s-hv',d.hvilState?'CLOSED':'OPEN');
  st('s-imd',d.imdState?'FAULT':'OK');
  st('s-flvl',lbl(FL,d.faultLevel));
  const fa=document.getElementById('f-any');
  st('f-0',d.fault0);st('f-1',d.fault1);st('f-2',d.fault2);
  if(d.faultAny){fa.textContent='⚠ ACTIVE';fa.className='ferr';}
  else{fa.textContent='CLEAR';fa.className='fok';}
  sl('d-rpm',d.rpm.toFixed(0));
  sl('d-trqA',d.torqueActual.toFixed(1));
  sl('d-trqC',d.torqueCmd.toFixed(1));
  sl('d-pwr',d.powerKw.toFixed(2));
  sl('d-dcA',d.dcA.toFixed(1));
  sl('d-dcV',d.dcV.toFixed(1));
  sl('d-thr',d.throttlePct.toFixed(1));
  sl('d-rgn',d.regenPct.toFixed(1));
  sl('d-mT',d.motorTempC.toFixed(1));
  sl('d-iT',d.invTempC.toFixed(1));
  sl('d-cT',d.coolantTempC.toFixed(1));
  sl('d-c1T',d.coolant1TempC.toFixed(1));
  sl('d-pV',d.packV.toFixed(1));
  sl('d-pI',d.packI.toFixed(1));
  sl('d-pP',d.packPowerKw.toFixed(2));
  sl('d-soc',d.soc.toFixed(1));
  sl('d-dcl',d.dcl.toFixed(1));
  sl('d-ccl',d.ccl.toFixed(1));
  sl('d-spd',d.speedKph.toFixed(1));
  st('d-odo',d.odomKm);
  sl('d-vcurpm',d.vcuMotorRpm.toFixed(0));
  sl('d-invrpm',d.invMotorRpm.toFixed(0));
  sl('d-m2rpm',d.m2rpm.toFixed(0));
  sl('d-m2trq',d.m2torqueActual.toFixed(1));
  sl('d-m2pwr',d.m2powerKw.toFixed(2));
  sl('d-m2mT',d.m2motorTempC.toFixed(1));
  sl('d-m2iT',d.m2invTempC.toFixed(1));
  st('m-seq',d.seq);st('m-uptime',d.uptimeS);
}
setInterval(()=>{fetch('/decoded').then(r=>r.json()).then(updateDecoded).catch(()=>{});},1000);

// ── Gear select (v1.9.8) ──
const GEARN={1:'P',2:'N',3:'D',4:'R',255:'—'};
function gearSel(g){
  fetch('/gear/select?g='+g,{method:'POST'}).then(r=>r.json()).then(d=>{
    if(!d.accepted){
      const p=document.getElementById('gs-agree');
      p.textContent='REJECTED — stop to shift';p.className='pill err';
    }
    pollGear();
  }).catch(()=>{});
}
function pollGear(){
  fetch('/gear/status').then(r=>r.json()).then(d=>{
    st('gs-cmd',GEARN[d.gearCmd]||('?'+d.gearCmd));
    st('gs-vcu',lbl(DR,d.driveState));
    st('gs-raw',d.gearRaw);
    st('gs-pb',d.parkBrake?'SET':'OFF');
    st('gs-cnt',d.selects+' / '+d.rejects);
    sl('gs-age',d.ageS>=0?d.ageS:'—');
    // highlight the commanded button; green border if VCU confirms same gear
    const map={1:'gs-p',4:'gs-r',2:'gs-n',3:'gs-d'};
    for(const k in map){
      const b=document.getElementById(map[k]);if(!b)continue;
      const cmd=(d.gearCmd==k), conf=(d.driveState==k);
      b.style.borderColor=cmd?(conf?'var(--green)':'var(--accent)'):'';
      b.style.color=cmd?(conf?'var(--green)':'var(--accent)'):'';
      b.style.background=cmd?'rgba(57,255,20,0.06)':'transparent';
    }
    const p=document.getElementById('gs-agree');
    if(d.gearCmd==255){p.textContent='OUTPUTS RELEASED';p.className='pill dim';}
    else if(d.gearCmd==d.driveState){p.textContent='✓ MATCH — VCU confirms';p.className='pill ok';}
    else if(d.gearCmd==1&&d.driveState==2&&!d.parkBrake){p.textContent='P cmd → N shown (no pawl, brake off)';p.className='pill dim';}
    else{p.textContent='cmd '+(GEARN[d.gearCmd]||'?')+' ≠ VCU '+lbl(DR,d.driveState);p.className='pill err';}
  }).catch(()=>{});
}
setInterval(pollGear,1000);pollGear();

// ── heartbeat ──
let g_hbOn=false;
function toggleHb(){
  fetch(g_hbOn?'/hb/off':'/hb/on',{method:'POST'}).then(()=>{
    g_hbOn=!g_hbOn;
    const p=document.getElementById('pill-hb');
    p.textContent=g_hbOn?'HB ON — 0x7FF':'HB OFF';
    p.className='pill '+(g_hbOn?'hb-on':'hb-off');
  }).catch(()=>{});
}

// ── CAN mode ──
let g_normalMode=false;
function toggleMode(){
  const url=g_normalMode?'/can/mode/listen':'/can/mode/normal';
  fetch(url,{method:'POST'}).then(()=>{
    g_normalMode=!g_normalMode;
    syncModePill();
    // if switched to listen, disable HB pill too
    if(!g_normalMode&&g_hbOn){g_hbOn=false;const p=document.getElementById('pill-hb');p.textContent='HB OFF';p.className='pill hb-off';}
  }).catch(()=>{});
}
function syncModePill(){
  const p=document.getElementById('pill-mode');
  if(g_normalMode){p.textContent='NORMAL';p.className='pill hb-on';}
  else{p.textContent='LISTEN';p.className='pill hb-off';}
}
// sync both pills from server on page load
fetch('/can/mode/status').then(r=>r.json()).then(d=>{
  g_normalMode=d.normalMode;g_hbOn=d.hbEnabled;
  syncModePill();
  const ph=document.getElementById('pill-hb');
  if(g_hbOn){ph.textContent='HB ON — 0x7FF';ph.className='pill hb-on';}
}).catch(()=>{});

// ── CAN trace ──
let liveOn=false,traceData=[],lastSeq=-1,filterStr='';  // trace paused by default — live polling floods the SoftAP and lags button presses
function toggleLive(){
  liveOn=!liveOn;
  const b=document.getElementById('btn-live');
  b.textContent=liveOn?'⬤ LIVE':'◼ PAUSED';
  b.className='btn '+(liveOn?'live':'');
}
function applyFilter(){
  filterStr=document.getElementById('filter-id').value.replace(/^0x/i,'').toUpperCase();
  renderTrace();
}
function clearTrace(){
  fetch('/can/clear',{method:'POST'}).then(()=>{traceData=[];lastSeq=-1;renderTrace();});
}
function renderTrace(){
  const rows=filterStr?traceData.filter(f=>f.id.replace('0x','').toUpperCase().includes(filterStr)):traceData;
  const vis=rows.slice(-300);
  st('trace-stats',traceData.length+' frames'+(filterStr?' (filtered:'+vis.length+')':''));
  document.getElementById('trace-body').innerHTML=vis.map(f=>{
    const kn=KNOWN[f.id];
    return`<tr><td>${f.seq}</td><td>${f.ts}</td><td class="${kn?'idk':'idu'}">${f.id}</td><td><span class="eb ${f.extd?'ee':'es'}">${f.extd?'EXT':'STD'}</span></td><td>${f.dlc}</td><td class="bc">${f.data}</td><td style="color:var(--dim);font-size:10px">${kn||''}</td></tr>`;
  }).join('');
  if(liveOn){const w=document.getElementById('trace-body').closest('.ttable-wrap');if(w)w.scrollTop=w.scrollHeight;}
}
function pollTrace(){
  if(!liveOn)return;
  fetch('/can/poll?since='+lastSeq).then(r=>r.json()).then(resp=>{
    if(resp.frames&&resp.frames.length>0){
      traceData.push(...resp.frames);
      if(traceData.length>2000)traceData=traceData.slice(-2000);
      lastSeq=resp.frames[resp.frames.length-1].seq;
      renderTrace();
    }
  }).catch(()=>{});
}
setInterval(pollTrace,500);
function downloadCSV(){
  const rows=['seq,ts_ms,id,type,dlc,data,label'];
  traceData.forEach(f=>rows.push(`${f.seq},${f.ts},${f.id},${f.extd?'EXT':'STD'},${f.dlc},"${f.data}","${KNOWN[f.id]||''}"`));
  const a=document.createElement('a');
  a.href=URL.createObjectURL(new Blob([rows.join('\n')],{type:'text/csv'}));
  a.download='aem_can_trace.csv';a.click();
}
function downloadJSON(){
  fetch('/can/raw').then(r=>r.blob()).then(blob=>{
    const a=document.createElement('a');a.href=URL.createObjectURL(blob);
    a.download='aem_can_trace.json';a.click();
  });
}

// ── AEM Keypad emulator ──
let g_aemkpOn=false;
function toggleAemkp(){
  fetch(g_aemkpOn?'/aemkp/off':'/aemkp/on',{method:'POST'}).then(r=>{
    if(r.ok){g_aemkpOn=!g_aemkpOn;syncAemkpUI();}
    else r.text().then(t=>alert('AEM KP: '+t));
  }).catch(()=>{});
}
function aemkpKey(n){
  if(!g_aemkpOn){alert('Enable AEM keypad emulator first');return;}
  fetch('/aemkp/key?key='+n,{method:'POST'})
    .then(r=>r.json()).then(d=>{
      st('aemkp-mask','mask: 0x'+d.mask.toString(16).padStart(2,'0').toUpperCase());
      // flash the button amber
      const b=document.getElementById('ak'+n);
      if(b){b.style.borderColor='var(--accent)';b.style.color='var(--accent)';
        setTimeout(()=>{b.style.borderColor='';b.style.color='';},250);}
    }).catch(()=>{});
}
function syncAemkpUI(){
  const b=document.getElementById('pill-aemkp');
  if(g_aemkpOn){b.textContent='AEM KP ON';b.className='btn hb-on';
    document.querySelectorAll('.aemkp-key').forEach(k=>k.style.opacity='1');}
  else{b.textContent='AEM KP OFF';b.className='btn';
    document.querySelectorAll('.aemkp-key').forEach(k=>k.style.opacity='0.35');}
}
// sync state on page load
fetch('/aemkp/status').then(r=>r.json()).then(d=>{
  g_aemkpOn=d.enabled;
  st('aemkp-mask','mask: 0x'+d.mask.toString(16).padStart(2,'0').toUpperCase());
  syncAemkpUI();
}).catch(()=>{});
// poll mask every 2s so UI stays in sync with auto-releases (button click already
// updates the mask immediately from the /aemkp/key response — this is just resync)
setInterval(()=>{
  if(!g_aemkpOn)return;
  fetch('/aemkp/status').then(r=>r.json()).then(d=>{
    st('aemkp-mask','mask: 0x'+d.mask.toString(16).padStart(2,'0').toUpperCase());
  }).catch(()=>{});
},2000);

// ── Drive mode (K6 performance-level ring) ──
const DMSTATE=['IDLE','STEP'];
const RBNAME=['OFF','M100b7','LATCH'];
function dmLevel(n){fetch('/dm/level?n='+n,{method:'POST'}).then(r=>{if(!r.ok)return r.text().then(t=>alert('Level: '+t));}).catch(()=>{});}
function dmMode(m){fetch('/dm/mode?m='+m,{method:'POST'}).then(r=>{if(!r.ok)return r.text().then(t=>alert('Mode: '+t));}).catch(()=>{});}
function dmSync(n){fetch('/dm/sync?n='+n,{method:'POST'}).catch(()=>{});}
function dmRb(s){fetch('/dm/readback?src='+s,{method:'POST'}).catch(()=>{});}
function dmUpdate(d){
  st('dm-level',d.level);
  st('dm-target',d.target<0?'—':d.target);
  st('dm-pulses',d.pulsesRem);
  st('dm-m100b7',d.m100b7AgeMs>=0?d.m100b7:'—');
  st('dm-latch',d.k6LatchSeen?d.k6Latch:'unseen');
  st('dm-rb',RBNAME[d.readback]||d.readback);
  st('dm-led',d.ledAgeMs>=0?(d.ledFrame+'  ('+d.ledAgeMs+'ms ago)'):'never');
  const lp=document.getElementById('dm-level-pill');
  lp.textContent='level: '+d.level+(d.target>=0&&d.target!=d.level?(' -> '+d.target):'');
  lp.className='pill '+(d.state===1?'hb-on':'ok');
  const sp=document.getElementById('dm-sync-pill');
  sp.textContent=d.synced?'SYNCED':'DEAD-RECKONED';
  sp.className='pill '+(d.synced?'ok':'dim');
  // highlight active level + eco/sport + readback buttons
  for(let i=0;i<4;i++){const b=document.getElementById('dm-l'+i);if(b)b.className='btn dm-lvl'+(i===d.level?' hb-on':'');}
  const eb=document.getElementById('dm-eco');  if(eb)eb.className='btn'+(d.level===d.ecoLevel?' hb-on':'');
  const sb=document.getElementById('dm-sport');if(sb)sb.className='btn'+(d.level===d.sportLevel?' hb-on':'');
  const xb=document.getElementById('dm-limp');
  if(xb){const on=d.level===d.limpLevel;xb.style.background=on?'rgba(255,48,48,0.18)':'';xb.style.fontWeight=on?'800':'';}
  ['none','m100','latch'].forEach((s,i)=>{const b=document.getElementById('dm-rb-'+s);if(b)b.className='btn'+(i===d.readback?' hb-on':'');});
}
setInterval(()=>{fetch('/dm/status').then(r=>r.json()).then(dmUpdate).catch(()=>{});},1000);

// ── JSON section ──
function refreshRaw(){
  fetch('/decoded').then(r=>r.json())
    .then(d=>{document.getElementById('raw-out').textContent=JSON.stringify(d,null,2);})
    .catch(()=>{document.getElementById('raw-out').textContent='fetch failed';});
}
function copyRaw(){navigator.clipboard.writeText(document.getElementById('raw-out').textContent);}
// auto-load JSON on page load
refreshRaw();
</script>
</body></html>
)rawhtml";

  g_web.sendHeader("Cache-Control", "no-store");
  g_web.send(200, "text/html", PAGE);
}
void handleHbOn() {
  g_hbEnabled = true;
  Serial.println("[HB] heartbeat enabled");
  g_web.sendHeader("Access-Control-Allow-Origin","*");
  g_web.send(200,"text/plain","ok");
}
void handleHbOff() {
  g_hbEnabled = false;
  Serial.println("[HB] heartbeat disabled");
  g_web.sendHeader("Access-Control-Allow-Origin","*");
  g_web.send(200,"text/plain","ok");
}
void handleHbStatus() {
  char buf[32];
  snprintf(buf,sizeof(buf),"{\"hbEnabled\":%s}", g_hbEnabled?"true":"false");
  g_web.sendHeader("Access-Control-Allow-Origin","*");
  g_web.send(200,"application/json",buf);
}

// ── CAN mode handlers ─────────────────────────────────────────────
// These run in webTask — they must NOT touch the TWAI driver directly.
// They set g_normalMode and raise g_canRestartReq; canTask does the restart.
void handleCanModeNormal() {
  if (!g_normalMode) {
    g_normalMode    = true;
    g_canRestartReq = true;   // canTask will restart TWAI in NORMAL
    Serial.println("[CAN] NORMAL mode requested");
  }
  g_web.sendHeader("Access-Control-Allow-Origin","*");
  g_web.send(200,"text/plain","ok");
}
void handleCanModeListen() {
  g_hbEnabled = false;             // disable HB — can't TX in listen-only
  aemkpPost(AEMKP_REQ_DISABLE, 0); // disable keypad task TX too
  if (g_normalMode) {
    g_normalMode    = false;
    g_canRestartReq = true;        // canTask will restart TWAI in LISTEN_ONLY
    Serial.println("[CAN] LISTEN_ONLY mode requested");
  }
  g_web.sendHeader("Access-Control-Allow-Origin","*");
  g_web.send(200,"text/plain","ok");
}
void handleCanModeStatus() {
  char buf[64];
  snprintf(buf,sizeof(buf),"{\"normalMode\":%s,\"hbEnabled\":%s}",
    g_normalMode?"true":"false", g_hbEnabled?"true":"false");
  g_web.sendHeader("Access-Control-Allow-Origin","*");
  g_web.send(200,"application/json",buf);
}

// ── AEM Keypad emulator web handlers ─────────────────────────────
// All of these run in loopTask context and must NOT touch task-owned state
// or call twai_transmit directly — they post requests to aemkpTask instead.
// POST /aemkp/on
void handleAemkpOn() {
  if (!g_normalMode) { g_web.send(400,"text/plain","switch to NORMAL mode first"); return; }
  aemkpPost(AEMKP_REQ_ENABLE, 0);
  Serial.println("[AEMKP] enable requested");
  g_web.sendHeader("Access-Control-Allow-Origin","*");
  g_web.send(200,"text/plain","ok");
}
// POST /aemkp/off
void handleAemkpOff() {
  aemkpPost(AEMKP_REQ_DISABLE, 0);
  Serial.println("[AEMKP] disable requested");
  g_web.sendHeader("Access-Control-Allow-Origin","*");
  g_web.send(200,"text/plain","ok");
}
// POST /aemkp/key?key=1..8   — momentary press (200ms pulse)
void handleAemkpKey() {
  if (!g_aemkpEnabled) { g_web.send(400,"text/plain","aem keypad disabled"); return; }
  if (!g_normalMode)   { g_web.send(400,"text/plain","need NORMAL mode"); return; }
  int k = g_web.hasArg("key") ? g_web.arg("key").toInt() : 0;
  if (k < 1 || k > 8) { g_web.send(400,"text/plain","key 1-8 required"); return; }
  aemkpPost(AEMKP_REQ_PRESS, (uint8_t)(k - 1));
  g_web.sendHeader("Access-Control-Allow-Origin","*");
  char buf[40]; snprintf(buf,sizeof(buf),"{\"key\":%d,\"mask\":%u}",k,g_aemkpMask);
  g_web.send(200,"application/json",buf);
}
// POST /aemkp/hold?key=1..8&state=1|0  — explicit hold or release
void handleAemkpHold() {
  if (!g_aemkpEnabled) { g_web.send(400,"text/plain","aem keypad disabled"); return; }
  if (!g_normalMode)   { g_web.send(400,"text/plain","need NORMAL mode"); return; }
  int k = g_web.hasArg("key")   ? g_web.arg("key").toInt()   : 0;
  int s = g_web.hasArg("state") ? g_web.arg("state").toInt() : -1;
  if (k < 1 || k > 8 || s < 0) { g_web.send(400,"text/plain","key 1-8 and state 0|1 required"); return; }
  aemkpPost(s != 0 ? AEMKP_REQ_HOLD : AEMKP_REQ_RELEASE, (uint8_t)(k - 1));
  g_web.sendHeader("Access-Control-Allow-Origin","*");
  char buf[56]; snprintf(buf,sizeof(buf),"{\"key\":%d,\"state\":%d,\"mask\":%u}",k,s,g_aemkpMask);
  g_web.send(200,"application/json",buf);
}
// GET /aemkp/status
void handleAemkpStatus() {
  g_web.sendHeader("Access-Control-Allow-Origin","*");
  char buf[72];
  snprintf(buf,sizeof(buf),"{\"enabled\":%s,\"mask\":%u,\"normalMode\":%s}",
    g_aemkpEnabled?"true":"false", g_aemkpMask, g_normalMode?"true":"false");
  g_web.send(200,"application/json",buf);
}

// ── Drive-mode coordinator web handlers (v1.9) ───────────────────
// Run in webTask — they only set request flags / read state. They never touch
// the keypad or TWAI directly (the coordinator in aemkpTask does that).
static bool dmGuard() {   // shared precondition check
  if (!g_normalMode)   { g_web.send(400,"text/plain","need NORMAL mode"); return false; }
  if (!g_aemkpEnabled) { g_web.send(400,"text/plain","enable keypad first"); return false; }
  return true;
}
// POST /dm/level?n=0..N-1  — walk the ring to an absolute level
void handleDmLevel() {
  if (!dmGuard()) return;
  int n = g_web.hasArg("n") ? g_web.arg("n").toInt() : -1;
  if (n < 0 || n >= DM_LEVELS) { g_web.send(400,"text/plain","n=0..3 required"); return; }
  g_dmTargetReq  = (uint8_t)n;
  g_dmReqPending = true;
  Serial.printf("[DM] /dm/level -> %d\n", n);
  g_web.sendHeader("Access-Control-Allow-Origin","*");
  char buf[40]; snprintf(buf,sizeof(buf),"{\"target\":%d}", n);
  g_web.send(200,"application/json",buf);
}
// POST /dm/mode?m=sport|eco|limp   (alias onto DM_LEVEL_*; also accepts 1|0)
void handleDmMode() {
  if (!dmGuard()) return;
  String m = g_web.hasArg("m") ? g_web.arg("m") : "";
  int lvl; const char *name;
  if      (m == "sport" || m == "1") { lvl = DM_LEVEL_SPORT; name = "sport"; }
  else if (m == "eco"   || m == "0") { lvl = DM_LEVEL_ECO;   name = "eco";   }
  else if (m == "limp"  || m == "2") { lvl = DM_LEVEL_LIMP;  name = "limp";  }
  else { g_web.send(400,"text/plain","m=sport|eco|limp required"); return; }
  g_dmTargetReq  = (uint8_t)lvl;
  g_dmReqPending = true;
  Serial.printf("[DM] /dm/mode -> %s (level %d)\n", name, lvl);
  g_web.sendHeader("Access-Control-Allow-Origin","*");
  char buf[56]; snprintf(buf,sizeof(buf),"{\"mode\":\"%s\",\"level\":%d}", name, lvl);
  g_web.send(200,"application/json",buf);
}
// POST /dm/sync?n=0..N-1   — set assumed current level WITHOUT pulsing K6
void handleDmSync() {
  int n = g_web.hasArg("n") ? g_web.arg("n").toInt() : -1;
  if (n < 0 || n >= DM_LEVELS) { g_web.send(400,"text/plain","n=0..3 required"); return; }
  g_dmSyncLevel = (uint8_t)n;
  g_dmSyncReq   = true;
  Serial.printf("[DM] /dm/sync -> %d\n", n);
  g_web.sendHeader("Access-Control-Allow-Origin","*");
  char buf[40]; snprintf(buf,sizeof(buf),"{\"syncLevel\":%d}", n);
  g_web.send(200,"application/json",buf);
}
// POST /dm/readback?src=none|m100|latch  — select auto-sync readback source
void handleDmReadback() {
  String s = g_web.hasArg("src") ? g_web.arg("src") : "";
  if      (s == "none")  g_dmReadback = DM_RB_NONE;
  else if (s == "m100")  g_dmReadback = DM_RB_M100B7;
  else if (s == "latch") g_dmReadback = DM_RB_LATCH;
  else { g_web.send(400,"text/plain","src=none|m100|latch required"); return; }
  Serial.printf("[DM] readback source -> %d\n", (int)g_dmReadback);
  g_web.sendHeader("Access-Control-Allow-Origin","*");
  char buf[40]; snprintf(buf,sizeof(buf),"{\"readback\":%d}", (int)g_dmReadback);
  g_web.send(200,"application/json",buf);
}
// GET /dm/status
void handleDmStatus() {
  char led[40];
  snprintf(led,sizeof(led),"%02X %02X %02X %02X %02X %02X %02X %02X",
    g_ledLastFrame[0],g_ledLastFrame[1],g_ledLastFrame[2],g_ledLastFrame[3],
    g_ledLastFrame[4],g_ledLastFrame[5],g_ledLastFrame[6],g_ledLastFrame[7]);
  char buf[460];
  snprintf(buf,sizeof(buf),
    "{\"level\":%u,\"target\":%d,\"pulsesRem\":%u,\"synced\":%s,\"state\":%d,"
    "\"levels\":%d,\"ecoLevel\":%d,\"sportLevel\":%d,\"limpLevel\":%d,"
    "\"readback\":%d,\"m100b7\":%u,\"m100b7AgeMs\":%ld,"
    "\"k6Latch\":\"0x%02X\",\"k6LatchSeen\":%s,\"latchAgeMs\":%ld,"
    "\"ledFrame\":\"%s\",\"ledAgeMs\":%ld,\"lastResultMs\":%lu}",
    g_dmLevel, (int)g_dmTarget, g_dmPulsesRem, g_dmSynced ? "true":"false", (int)g_dmState,
    DM_LEVELS, DM_LEVEL_ECO, DM_LEVEL_SPORT, DM_LEVEL_LIMP,
    (int)g_dmReadback, g_m100b7, g_m100b7Ms ? (long)(millis()-g_m100b7Ms) : -1,
    g_k6Latch, g_k6LatchSeen ? "true":"false",
    g_k6LatchSeen ? (long)(millis()-g_k6LatchMs) : -1,
    led, g_ledLastMs ? (long)(millis()-g_ledLastMs) : -1, g_dmLastResultMs);
  g_web.sendHeader("Access-Control-Allow-Origin","*");
  g_web.send(200,"application/json",buf);
}

// ── Gear-select web handlers (v1.9.8) ────────────────────────────
// POST /gear/select?g=p|n|d|r|off   (also accepts numeric GEAR_* codes 1..4)
void handleGearSelect() {
  String s = g_web.hasArg("g") ? g_web.arg("g") : "";
  uint8_t gear;
  if      (s == "p" || s == "1") gear = GEAR_PARK;
  else if (s == "n" || s == "2") gear = GEAR_NEUTRAL;
  else if (s == "d" || s == "3") gear = GEAR_DRIVE;
  else if (s == "r" || s == "4") gear = GEAR_REVERSE;
  else if (s == "off")           gear = 0xFF;
  else { g_web.send(400,"text/plain","g=p|n|d|r|off required"); return; }
  bool ok = requestGearSelect(gear);
  Serial.printf("[GEAR] /gear/select %s -> %s\n", s.c_str(), ok ? "queued" : "REJECTED");
  g_web.sendHeader("Access-Control-Allow-Origin","*");
  char buf[64];
  snprintf(buf,sizeof(buf),"{\"req\":%u,\"accepted\":%s}", gear, ok?"true":"false");
  g_web.send(ok ? 200 : 409, "application/json", buf);
}
// GET /gear/status — commanded vs actual, interlock counters
void handleGearStatus() {
  char buf[220];
  snprintf(buf,sizeof(buf),
    "{\"gearCmd\":%u,\"driveState\":%u,\"gearRaw\":\"0x%02X\",\"parkBrake\":%u,"
    "\"speedKphX100\":%u,\"selects\":%lu,\"rejects\":%lu,\"ageS\":%ld,"
    "\"activeHigh\":%d,\"pins\":{\"p\":%d,\"r\":%d,\"n\":%d,\"d\":%d}}",
    g_gearCmd, g_aem.driveState, g_aem.gearRaw, g_aem.parkBrake,
    g_aem.speedKphX100, (unsigned long)g_gearSelCnt, (unsigned long)g_gearRejCnt,
    g_gearLastMs ? (long)((millis()-g_gearLastMs)/1000) : -1, (int)GEAROUT_ACTIVE_HIGH,
    GEAROUT_P_PIN, GEAROUT_R_PIN, GEAROUT_N_PIN, GEAROUT_D_PIN);
  g_web.sendHeader("Access-Control-Allow-Origin","*");
  g_web.send(200,"application/json",buf);
}

void initWeb() {
  g_web.on("/gear/select",    HTTP_POST, handleGearSelect);
  g_web.on("/gear/status",    HTTP_GET,  handleGearStatus);
  g_web.on("/",               HTTP_GET,  handleRoot);
  g_web.on("/decoded",        HTTP_GET,  handleDecoded);
  g_web.on("/can",            HTTP_GET,  handleRoot);
  g_web.on("/can/raw",        HTTP_GET,  handleCanRaw);
  g_web.on("/can/poll",       HTTP_GET,  handleCanPoll);
  g_web.on("/can/clear",      HTTP_POST, handleCanClear);
  g_web.on("/can/mode/normal",HTTP_POST, handleCanModeNormal);
  g_web.on("/can/mode/listen",HTTP_POST, handleCanModeListen);
  g_web.on("/can/mode/status",HTTP_GET,  handleCanModeStatus);
  g_web.on("/hb/on",          HTTP_POST, handleHbOn);
  g_web.on("/hb/off",         HTTP_POST, handleHbOff);
  g_web.on("/hb/status",      HTTP_GET,  handleHbStatus);
  g_web.on("/aemkp/key",      HTTP_POST, handleAemkpKey);
  g_web.on("/aemkp/hold",     HTTP_POST, handleAemkpHold);
  g_web.on("/aemkp/status",   HTTP_GET,  handleAemkpStatus);
  g_web.on("/aemkp/on",       HTTP_POST, handleAemkpOn);
  g_web.on("/aemkp/off",      HTTP_POST, handleAemkpOff);
  g_web.on("/dm/mode",        HTTP_POST, handleDmMode);
  g_web.on("/dm/level",       HTTP_POST, handleDmLevel);
  g_web.on("/dm/sync",        HTTP_POST, handleDmSync);
  g_web.on("/dm/readback",    HTTP_POST, handleDmReadback);
  g_web.on("/dm/status",      HTTP_GET,  handleDmStatus);

  // v1.9.4 — ElegantOTA browser update page at /update.
  // Pause CAN TX during flash (mirror the ArduinoOTA behavior) so we don't
  // drive the bus while the app partition is being written / device reboots.
  ElegantOTA.begin(&g_web);
  ElegantOTA.onStart([]() { g_canBusy = true; twai_stop(); Serial.println("[OTA] /update start"); });
  ElegantOTA.onEnd([](bool ok) { Serial.printf("[OTA] /update end ok=%d\n", ok); });

  g_web.begin();
  Serial.println("[WEB] http://192.168.4.1");
  Serial.println("[WEB] firmware update page: http://192.168.4.1/update");
}
#endif // AEM_WEB_ENABLED

// ── Dual-core tasks (v1.7b) ───────────────────────────────────────
// canTask: sole owner of TWAI RX + driver lifecycle. Drains continuously so a
// busy bus never overflows the RX queue, and handles mode-restart + bus-off
// recovery here (the only place driver install/uninstall happens).
#define CAN_TASK_CORE  1
#define CAN_TASK_PRIO  3   // above keypad(2)/loop(1) — RX must not starve
#define WEB_TASK_CORE  0   // opposite Arduino loop (core 1); near WiFi stack
#define WEB_TASK_PRIO  1

void canTask(void *arg) {
  for (;;) {
    // (a) Service a requested mode restart (web handler set g_normalMode + flag)
    if (g_canRestartReq) {
      g_canBusy = true;
      Serial.printf("[CAN] restart → %s\n", g_normalMode ? "NORMAL" : "LISTEN_ONLY");
      restartCan();
      g_canRestartReq = false;
      g_canBusy = false;
    }

    // (b+c) only when the driver is live (not mid-restart, not OTA)
    if (!g_canBusy) {
      twai_status_info_t st;
      if (twai_get_status_info(&st) == ESP_OK) {
        if (st.state == TWAI_STATE_BUS_OFF) {
          Serial.println("[CAN] BUS_OFF — initiating recovery");
          twai_initiate_recovery();
        } else if (st.state == TWAI_STATE_STOPPED) {
          Serial.println("[CAN] STOPPED — restarting");
          twai_start();
        }
      }
      drainCan();   // continuous — no 50-frame-per-loop stall
    }

    vTaskDelay(pdMS_TO_TICKS(2));   // ~500Hz service; RX queue absorbs bursts
  }
}

#if AEM_WEB_ENABLED
// webTask: runs the HTTP server off the main loop so a slow/blocked client
// can't stall CAN drain, ESP-NOW, or button handling.
void webTask(void *arg) {
  for (;;) {
    g_web.handleClient();
    ElegantOTA.loop();   // v1.9.4 — services the reboot after a successful upload
    vTaskDelay(pdMS_TO_TICKS(2));
  }
}
#endif

// ── Setup ─────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);

  // v1.9.8 — gear outputs FIRST: latch the boot gear (P) before WiFi/CAN init
  // so the VCU's selector wires are never floating while we boot.
  initGearOutputs();

  // Park brake input. INPUT_PULLUP as a backstop only — there is an external
  // 10k pullup + 1k series + 100nF on the harness (see PARKBRAKE_PIN notes).
  pinMode(PARKBRAKE_PIN, INPUT_PULLUP);
  {
    int raw = digitalRead(PARKBRAKE_PIN);
#if PARKBRAKE_ACTIVE_LOW
    g_parkBrakeSet = (raw == LOW);
#else
    g_parkBrakeSet = (raw == HIGH);
#endif
    g_pbPend        = g_parkBrakeSet;
    g_aem.parkBrake = g_parkBrakeSet ? 1 : 0;
    Serial.printf("[PBRK] boot state: %s (GPIO%d)\n",
                  g_parkBrakeSet ? "SET" : "RELEASED", PARKBRAKE_PIN);
  }
  delay(500);
  Serial.println("\n[AEM NODE v1.9.5] booting");

  g_espNowReady = initEspNow();

#if AEM_OTA_ENABLED
  initOta();
#endif
#if AEM_WEB_ENABLED
  initWeb();
#endif

  bool canOk = initCan();
  if (!canOk)         Serial.println("[AEM NODE] WARNING: CAN init failed");
  if (!g_espNowReady) Serial.println("[AEM NODE] WARNING: ESP-NOW init failed");

  aemkpStart();   // keypad emulator runs in its own task, independent of loop()

  // v1.9.3 — seed the drive level. DM_BOOT_LEVEL: -1 restores the last level
  // from NVS (dead-reckoned guess); 0..N-1 forces a fixed assumption. We force
  // L1 to match the VCU's deterministic power-on default, so a cold boot starts
  // in-sync. A readback source (M100 b7 / K6 latch) or /dm/sync still corrects
  // it if the node ever reboots independently of the VCU.
  {
#if (DM_BOOT_LEVEL >= 0)
    g_dmLevel  = (uint8_t)DM_BOOT_LEVEL;
    g_dmSynced = true;    // fixed boot level = known VCU cold-start state
    Serial.printf("[DM] boot level forced = %u (assumed in-sync with VCU power-on)\n", g_dmLevel);
#else
    Preferences p;
    uint8_t lvl = 0;
    if (p.begin("aem", true)) { lvl = p.getUChar("lvl", 0); p.end(); }
    if (lvl >= DM_LEVELS) lvl = 0;
    g_dmLevel  = lvl;
    g_dmSynced = false;   // restored guess — not readback-confirmed
    Serial.printf("[DM] boot level restored from NVS = %u (dead-reckoned, /dm/sync to correct)\n", g_dmLevel);
#endif
  }

  // CAN RX + driver lifecycle in its own task so a busy bus can't stall the loop
  xTaskCreatePinnedToCore(canTask, "can", 4096, nullptr, CAN_TASK_PRIO, nullptr, CAN_TASK_CORE);
#if AEM_WEB_ENABLED
  // HTTP server in its own task so a slow client can't stall CAN/ESP-NOW/buttons
  xTaskCreatePinnedToCore(webTask, "web", 12288, nullptr, WEB_TASK_PRIO, nullptr, WEB_TASK_CORE);
#endif

  Serial.println("[AEM NODE] running");
}

// ── Loop ──────────────────────────────────────────────────────────
// Nearly empty now: CAN RX/lifecycle → canTask, HTTP → webTask, keypad → aemkpTask.
// loop() just runs OTA + the periodic ESP-NOW status broadcast.
void loop() {
#if AEM_OTA_ENABLED
  ArduinoOTA.handle();
#endif

  sendHeartbeat();   // diagnostic 0x7FF TX (gated by g_hbEnabled + g_canBusy)

  // Park brake (v1.9.6). Polled here rather than on an interrupt: it is a slow
  // mechanical switch, loop() runs far faster than PARKBRAKE_DEBOUNCE_MS, and an
  // ISR on a noisy automotive input buys nothing but spurious wakeups.
  pollParkBrake();

  // v1.9.8 — gear-select sequencer: applies queued ESP-NOW/web gear requests
  // with a break-before-make gap. Runs here so pin writes never happen in the
  // WiFi-task ESP-NOW callback or a web handler.
  pollGearSelect();

  unsigned long now = millis();
  if (now - g_lastTxMs >= AEM_ESPNOW_TX_MS) {
    g_lastTxMs = now;
    if (g_espNowReady) broadcastStatus();
    if (g_seq % 25 == 0) {
      Serial.printf("[AEM] seq=%lu uptime=%lus canActive=%u rpm=%.0f trq=%.1fNm pwr=%.2fkW opState=%u faults=%02X/%02X/%02X\n",
        g_seq, now/1000, g_aem.canActive,
        (float)g_aem.rpm,
        (float)g_aem.torqueActualX10 * 0.1f,
        (float)g_aem.powerKwX100 * 0.01f,
        g_aem.opState,
        g_aem.fault0, g_aem.fault1, g_aem.fault2);
    }
  }

  delay(5);   // yield — loop has little to do now
}
