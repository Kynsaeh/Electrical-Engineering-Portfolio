# Tesla: Steering and Stalks

Steering rack (EPAS), steering angle, the stalks and the gear selector.

Made by [`Tools/build_can_library.py`](../../Tools/build_can_library.py). Don't edit it by hand: change the script or the original files and run the script again.

| File | Car | Taken from | Messages | Signals |
|---|---|---|---|---|
| [`tesla_model_3_steering_stalks_model3dbc.dbc`](tesla_model_3_steering_stalks_model3dbc.dbc) | Model 3/Y | [model3dbc (Josh Wardell), Model 3/Y vehicle and chassis buses](https://github.com/joshwardell/model3dbc) | 3 | 13 |
| [`tesla_model_3_steering_stalks_opendbc_vehicle.dbc`](tesla_model_3_steering_stalks_opendbc_vehicle.dbc) | Model 3 | [opendbc (comma.ai), Model 3 vehicle bus](https://github.com/commaai/opendbc) | 4 | 53 |
| [`tesla_model_3_steering_stalks_opendbc_party.dbc`](tesla_model_3_steering_stalks_opendbc_party.dbc) | Model 3 | [opendbc (comma.ai), Model 3 party bus](https://github.com/commaai/opendbc) | 3 | 28 |
| [`tesla_model_s_steering_stalks_opendbc.dbc`](tesla_model_s_steering_stalks_opendbc.dbc) | Model S | [opendbc (comma.ai), Model S](https://github.com/commaai/opendbc) | 8 | 81 |
| [`tesla_model_s_steering_stalks_opendbc_powertrain.dbc`](tesla_model_s_steering_stalks_opendbc_powertrain.dbc) | Model S | [opendbc (comma.ai), Model S powertrain bus](https://github.com/commaai/opendbc) | 1 | 31 |

**How to read a signal's layout:** `32|16@1-` means it starts at bit 32, is 16 bits
long, is little-endian (`@1`; `@0` is big-endian) and signed (`-`; `+` is unsigned).
The value is raw × scale + offset. IDs are the same number twice: hex as a sniffer
prints it, decimal as the DBC file writes it.

## Model 3/Y, from model3dbc (Josh Wardell), Model 3/Y vehicle and chassis buses

File: [`tesla_model_3_steering_stalks_model3dbc.dbc`](tesla_model_3_steering_stalks_model3dbc.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x229 | 553 | ID229GearLever | 3 |  | 2 |
| 0x249 | 585 | ID249SCCMLeftStalk | 4 |  | 6 |
| 0x129 | 297 | ID129SteeringAngle | 8 | 10 ms | 5 |

### 0x229 (553) ID229GearLever

3 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>2 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| GearLeverPosition229 | `12\|3@1+` | 1 | 0 | 0 to 7 |  | 4 Full Up, 3 Half Up, 2 Full Down, 1 Half Down, 0 Center |
| GearLeverButton229 | `16\|2@1+` | 1 | 0 | 0 to 3 |  |  |

</details>

### 0x249 (585) ID249SCCMLeftStalk

4 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| SCCM_leftStalkCrc | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| SCCM_leftStalkCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| SCCM_highBeamStalkStatus | `12\|2@1+` | 1 | 0 | 0 to 3 |  | 0 IDLE, 1 PULL, 2 PUSH, 3 SNA |
| SCCM_washWipeButtonStatus | `14\|2@1+` | 1 | 0 | 0 to 3 |  | 1 1ST_DETENT, 2 2ND_DETENT, 0 NOT_PRESSED, 3 SNA |
| SCCM_turnIndicatorStalkStatus | `16\|4@1+` | 1 | 0 | 0 to 9 |  | 5 DOWN_0_5, 6 DOWN_1, 7 DOWN_1_5, 8 DOWN_2, 0 IDLE, 9 SNA, 1 UP_0_5, 2 UP_1, ... |
| SCCM_leftStalkReserved1 | `24\|5@1+` | 1 | 0 | 0 to 31 |  |  |

</details>

### 0x129 (297) ID129SteeringAngle

8 bytes, every 10 ms, sender in the file: VehicleBus.

<details><summary>5 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| SteeringAngle129 | `16\|14@1+` | 0.1 | -819.2 | -819.2 to 819.1 | Deg | Steering Angle |
| SteeringSpeed129 | `32\|14@1+` | 0.5 | -4096 | -4096 to 4095.5 | D/S | Steering Speed |
| SteeringSensorA129 | `46\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| SteeringSensorB129 | `48\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| SteeringSensorC129 | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

## Model 3, from opendbc (comma.ai), Model 3 vehicle bus

File: [`tesla_model_3_steering_stalks_opendbc_vehicle.dbc`](tesla_model_3_steering_stalks_opendbc_vehicle.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x249 | 585 | SCCM_leftStalk | 3 |  | 6 |
| 0x229 | 553 | SCCM_rightStalk | 3 |  | 6 |
| 0x129 | 297 | SCCM_steeringAngleSensor | 8 |  | 10 |
| 0x238 | 568 | STW_ACTN_RQ | 8 |  | 31 |

### 0x249 (585) SCCM_leftStalk

3 bytes, send rate not in the file, sender in the file: VEH.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| SCCM_leftStalkCrc | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| SCCM_leftStalkCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| SCCM_highBeamStalkStatus | `12\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SNA, 0 IDLE, 1 PULL, 2 PUSH |
| SCCM_washWipeButtonStatus | `14\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SNA, 0 NOT_PRESSED, 2 2ND_DETENT, 1 1ST_DETENT |
| SCCM_turnIndicatorStalkStatus | `16\|3@1+` | 1 | 0 | 0 to 5 |  | 3 DOWN_1, 5 SNA, 0 IDLE, 1 UP_1, 4 DOWN_2, 2 UP_2 |
| SCCM_leftStalkReserved1 | `19\|5@1+` | 1 | 0 | 0 to 31 |  |  |

</details>

### 0x229 (553) SCCM_rightStalk

3 bytes, send rate not in the file, sender in the file: VEH.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| SCCM_rightStalkCrc | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| SCCM_rightStalkCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| SCCM_rightStalkStatus | `12\|3@1+` | 1 | 0 | 0 to 6 |  | 3 DOWN_1, 6 SNA, 0 IDLE, 5 INIT, 1 UP_1, 4 DOWN_2, 2 UP_2 |
| SCCM_rightStalkReserved1 | `15\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| SCCM_parkButtonStatus | `16\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SNA, 0 NOT_PRESSED, 2 INIT, 1 PRESSED |
| SCCM_rightStalkReserved2 | `18\|6@1+` | 1 | 0 | 0 to 63 |  |  |

</details>

### 0x129 (297) SCCM_steeringAngleSensor

8 bytes, send rate not in the file, sender in the file: VEH.

<details><summary>10 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| SCCM_steeringAngleCrc | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| SCCM_steeringAngleCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| SCCM_supplierID | `12\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| SCCM_steeringAngleSensorStatus | `14\|2@1+` | 1 | 0 | 0 to 3 |  | 0 OK, 1 INIT, 2 ERROR, 3 ERROR_INIT |
| SCCM_steeringAngle | `16\|14@1+` | 0.1 | -819.2 | -819.2 to 819 | deg |  |
| SCCM_steeringAngleValidity | `30\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SNA, 2 INIT, 0 INVALID, 1 VALID |
| SCCM_steeringAngleSpeed | `32\|14@1+` | 0.5 | -4096 | -4096 to 4095.5 | deg/s |  |
| SCCM_steeringAngleSensorReservd1 | `46\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| SCCM_steeringAngleSensorReservd2 | `48\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| SCCM_steeringAngleSensorReservd3 | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x238 (568) STW_ACTN_RQ

8 bytes, send rate not in the file, sender in the file: STW.

<details><summary>31 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| SpdCtrlLvr_Stat | `0\|6@1+` | 1 | 0 |  |  | 32 DN_1ST, 16 UP_1ST, 8 DN_2ND, 4 UP_2ND, 2 RWD, 1 FWD, 0 IDLE |
| VSL_Enbl_Rq | `6\|1@1+` | 1 | 0 |  |  |  |
| SpdCtrlLvrStat_Inv | `7\|1@1+` | 1 | 0 |  |  |  |
| DTR_Dist_Rq | `8\|8@1+` | 1 | 0 | 0 to 200 |  | 255 SNA, 200 ACC_DIST_7, 166 ACC_DIST_6, 133 ACC_DIST_5, 100 ACC_DIST_4, 66 ACC_DIST_3, 33 ACC_DIST_2, 0 ACC_DIST_1 |
| TurnIndLvr_Stat | `16\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 RIGHT, 1 LEFT, 0 IDLE |
| HiBmLvr_Stat | `18\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 HIBM_FLSH_ON_PSD, 1 HIBM_ON_PSD, 0 IDLE |
| WprWashSw_Psd | `20\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 WASH, 1 TIPWIPE, 0 NPSD |
| WprWash_R_Sw_Posn_V2 | `22\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 WASH, 1 INTERVAL, 0 OFF |
| StW_Lvr_Stat | `24\|3@1+` | 1 | 0 |  |  | 4 STW_BACK, 3 STW_FWD, 2 STW_DOWN, 1 STW_UP, 0 NPSD |
| StW_Cond_Flt | `27\|1@1+` | 1 | 0 |  |  |  |
| StW_Cond_Psd | `28\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 DOWN, 1 UP, 0 NPSD |
| HrnSw_Psd | `30\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 NDEF2, 1 PSD, 0 NPSD |
| StW_Sw00_Psd | `32\|1@1+` | 1 | 0 |  |  | 1 PRESSED, 0 NOT_PRESSED_SNA |
| StW_Sw01_Psd | `33\|1@1+` | 1 | 0 |  |  | 1 PRESSED, 0 NOT_PRESSED_SNA |
| StW_Sw02_Psd | `34\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw03_Psd | `35\|1@1+` | 1 | 0 |  |  | 1 PRESSED, 0 NOT_PRESSED_SNA |
| StW_Sw04_Psd | `36\|1@1+` | 1 | 0 |  |  | 1 PRESSED, 0 NOT_PRESSED_SNA |
| StW_Sw05_Psd | `37\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw06_Psd | `38\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw07_Psd | `39\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw08_Psd | `40\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw09_Psd | `41\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw10_Psd | `42\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw11_Psd | `43\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw12_Psd | `44\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw13_Psd | `45\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw14_Psd | `46\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw15_Psd | `47\|1@1+` | 1 | 0 |  |  |  |
| WprSw6Posn | `48\|3@1+` | 1 | 0 |  |  | 7 SNA, 6 STAGE2, 5 STAGE1, 4 INTERVAL4, 3 INTERVAL3, 2 INTERVAL2, 1 INTERVAL1, 0 OFF |
| MC_STW_ACTN_RQ | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| CRC_STW_ACTN_RQ | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

## Model 3, from opendbc (comma.ai), Model 3 party bus

File: [`tesla_model_3_steering_stalks_opendbc_party.dbc`](tesla_model_3_steering_stalks_opendbc_party.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x249 | 585 | SCCM_leftStalk | 3 |  | 6 |
| 0x370 | 880 | EPAS3S_sysStatus | 8 |  | 12 |
| 0x129 | 297 | SCCM_steeringAngleSensor | 8 |  | 10 |

### 0x249 (585) SCCM_leftStalk

3 bytes, send rate not in the file, sender in the file: PARTY.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| SCCM_leftStalkCrc | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| SCCM_leftStalkCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| SCCM_highBeamStalkStatus | `12\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SNA, 0 IDLE, 1 PULL, 2 PUSH |
| SCCM_washWipeButtonStatus | `14\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SNA, 0 NOT_PRESSED, 2 2ND_DETENT, 1 1ST_DETENT |
| SCCM_turnIndicatorStalkStatus | `16\|3@1+` | 1 | 0 | 0 to 5 |  | 3 DOWN_1, 5 SNA, 0 IDLE, 1 UP_1, 4 DOWN_2, 2 UP_2 |
| SCCM_leftStalkReserved1 | `19\|5@1+` | 1 | 0 | 0 to 31 |  |  |

</details>

### 0x370 (880) EPAS3S_sysStatus

8 bytes, send rate not in the file, sender in the file: PARTY.

<details><summary>12 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| EPAS3S_currentTuneMode | `7\|3@0+` | 1 | 0 | 0 to 5 |  | 3 STEERING_TUNE_RWD_COMFORT, 1 STEERING_TUNE_DM_STANDARD, 5 STEERING_TUNE_RWD_SPORT, 0 STEERING_TUNE_DM_COMFORT, 4 STEERING_TUNE_RWD_STANDARD, 2 STEERING_TUNE_DM_SPORT |
| EPAS3S_internalSASQF | `4\|1@0+` | 1 | 0 | 0 to 1 |  | 1 IN_SPEC, 0 UNDEFINABLE_ACCURACY |
| EPAS3S_steeringReduced | `3\|1@0+` | 1 | 0 | 0 to 1 |  | 0 NORMAL_ASSIST, 1 REDUCED_ASSIST |
| EPAS3S_steeringFault | `2\|1@0+` | 1 | 0 | 0 to 1 |  | 0 NO_FAULT, 1 FAULT |
| EPAS3S_steeringRackForce | `1\|10@0+` | 50 | -25575 | -25575 to 25575 | N | 1023 SNA, 1022 NOT_IN_SPEC |
| EPAS3S_eacErrorCode | `23\|4@0+` | 1 | 0 | 0 to 15 |  | 15 SNA, 11 EAC_ERROR_HIGH_TORSION_SAFETY, 4 EAC_ERROR_TMP_FAULT, 2 EAC_ERROR_MAX_SPEED, 7 EAC_ERROR_HIGH_ANGLE_RATE_REQ, 0 EAC_ERROR_IDLE, 10 EAC_ERROR_HIGH_MMOT_SAFETY, 6 EAC_ERROR_HIGH_ANGLE_REQ, ... |
| EPAS3S_torsionBarTorque | `19\|12@0+` | 0.01 | -20.5 | -20.5 to 20.45 | Nm | 4095 SNA, 4094 UNDEFINABLE_DATA |
| EPAS3S_handsOnLevel | `39\|2@0+` | 1 | 0 | 0 to 3 |  | 1 LEVEL_1, 0 LEVEL_0, 3 LEVEL_3, 2 LEVEL_2 |
| EPAS3S_internalSAS | `37\|14@0+` | 0.1 | -819.2 | -819.2 to 819 | deg |  |
| EPAS3S_sysStatusCounter | `48\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| EPAS3S_eacStatus | `55\|3@0+` | 1 | 0 | 0 to 7 |  | 7 SNA, 2 EAC_ACTIVE, 4 LANE_KEEP_ASSIST, 3 EAC_FAULT, 1 EAC_AVAILABLE, 5 EMERGENCY_LANE_KEEP, 0 EAC_INHIBITED |
| EPAS3S_sysStatusChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x129 (297) SCCM_steeringAngleSensor

8 bytes, send rate not in the file, sender in the file: PARTY.

<details><summary>10 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| SCCM_steeringAngleCrc | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| SCCM_steeringAngleCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| SCCM_supplierID | `12\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| SCCM_steeringAngleSensorStatus | `14\|2@1+` | 1 | 0 | 0 to 3 |  | 0 OK, 1 INIT, 2 ERROR, 3 ERROR_INIT |
| SCCM_steeringAngle | `16\|14@1+` | 0.1 | -819.2 | -819.2 to 819 | deg |  |
| SCCM_steeringAngleValidity | `30\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SNA, 2 INIT, 0 INVALID, 1 VALID |
| SCCM_steeringAngleSpeed | `32\|14@1+` | 0.5 | -4096 | -4096 to 4095.5 | deg/s |  |
| SCCM_steeringAngleSensorReservd1 | `46\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| SCCM_steeringAngleSensorReservd2 | `48\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| SCCM_steeringAngleSensorReservd3 | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

## Model S, from opendbc (comma.ai), Model S

File: [`tesla_model_s_steering_stalks_opendbc.dbc`](tesla_model_s_steering_stalks_opendbc.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x101 | 257 | GTW_epasControl | 3 |  | 7 |
| 0x370 | 880 | EPAS_sysStatus | 8 |  | 11 |
| 0x131 | 305 | EPAS3P_sysStatus | 8 |  | 11 |
| 0x003 | 3 | STW_ANGL_STAT | 8 |  | 6 |
| 0x00E | 14 | STW_ANGLHP_STAT | 8 |  | 6 |
| 0x214 | 532 | EPB_epasControl | 3 |  | 3 |
| 0x06D | 109 | SBW_RQ_SCCM | 4 |  | 6 |
| 0x045 | 69 | STW_ACTN_RQ | 8 |  | 31 |

### 0x101 (257) GTW_epasControl

3 bytes, send rate not in the file, sender in the file: NEO.

<details><summary>7 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| GTW_epasEmergencyOn | `7\|1@0+` | 1 | 0 | -1 to 2 |  | 1 EMERGENCY_POWER, 0 NONE |
| GTW_epasPowerMode | `6\|4@0+` | 1 | 0 | 4 to 14 |  | 0 DRIVE_OFF, 1 DRIVE_ON, 3 LOAD_SHED, 2 SHUTTING_DOWN, 15 SNA |
| GTW_epasTuneRequest | `2\|3@0+` | 1 | 0 | -1 to 8 |  | 1 DM_COMFORT, 3 DM_SPORT, 2 DM_STANDARD, 0 FAIL_SAFE_DEFAULT, 4 RWD_COMFORT, 6 RWD_SPORT, 5 RWD_STANDARD, 7 SNA |
| GTW_epasControlType | `15\|2@0+` | 1 | 0 | -1 to 4 |  | 0 WITHOUT, 1 WITH_ANGLE, 3 WITH_BOTH, 2 WITH_TORQUE |
| GTW_epasLDWEnabled | `12\|1@0+` | 1 | 0 | -1 to 2 |  | 1 ALLOWED, 0 INHIBITED |
| GTW_epasControlCounter | `11\|4@0+` | 1 | 0 | 0 to 15 |  |  |
| GTW_epasControlChecksum | `23\|8@0+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x370 (880) EPAS_sysStatus

8 bytes, send rate not in the file, sender in the file: EPAS.

<details><summary>11 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| EPAS_currentTuneMode | `7\|4@0+` | 1 | 0 | 8 to 15 |  | 1 DM_COMFORT, 3 DM_SPORT, 2 DM_STANDARD, 0 FAIL_SAFE_DEFAULT, 4 RWD_COMFORT, 6 RWD_SPORT, 5 RWD_STANDARD, 7 UNAVAILABLE |
| EPAS_steeringReduced | `3\|1@0+` | 1 | 0 | -1 to 2 |  | 0 NORMAL_ASSIST, 1 REDUCED_ASSIST |
| EPAS_steeringFault | `2\|1@0+` | 1 | 0 | -1 to 2 |  | 1 FAULT, 0 NO_FAULT |
| EPAS_steeringRackForce | `1\|10@0+` | 50 | -25575 |  | N | 1022 NOT_IN_SPEC, 1023 SNA |
| EPAS_eacErrorCode | `23\|4@0+` | 1 | 0 | -1 to 16 |  | 14 EAC_ERROR_EPB_INHIBIT, 3 EAC_ERROR_HANDS_ON, 7 EAC_ERROR_HIGH_ANGLE_RATE_REQ, 9 EAC_ERROR_HIGH_ANGLE_RATE_SAFETY, 6 EAC_ERROR_HIGH_ANGLE_REQ, 8 EAC_ERROR_HIGH_ANGLE_SAFETY, 10 EAC_ERROR_HIGH_MMOT_SAFETY, 11 EAC_ERROR_HIGH_TORSION_SAFETY, ... |
| EPAS_torsionBarTorque | `19\|12@0+` | 0.01 | -20.5 |  | Nm | 0 SEE_SPECIFICATION, 4095 SNA, 4094 UNDEFINABLE_DATA |
| EPAS_handsOnLevel | `39\|2@0+` | 1 | 0 | -1 to 4 |  | 0 0, 1 1, 2 2, 3 3 |
| EPAS_internalSAS | `37\|14@0+` | 0.1 | -819.200012 |  | deg |  |
| EPAS_eacStatus | `55\|3@0+` | 1 | 0 | 5 to 7 |  | 2 EAC_ACTIVE, 1 EAC_AVAILABLE, 3 EAC_FAULT, 0 EAC_INHIBITED, 4 SNA |
| EPAS_sysStatusCounter | `51\|4@0+` | 1 | 0 | 0 to 15 |  |  |
| EPAS_sysStatusChecksum | `63\|8@0+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x131 (305) EPAS3P_sysStatus

8 bytes, send rate not in the file, sender in the file: NEO.

<details><summary>11 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| EPAS_currentTuneMode | `7\|4@0+` | 1 | 0 |  |  |  |
| EPAS_steeringReduced | `3\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| EPAS_steeringFault | `2\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| EPAS_steeringRackForce | `1\|10@0+` | 50 | -25575 | -25575 to 25575 | N |  |
| EPAS_eacErrorCode | `23\|4@0+` | 1 | 0 | 0 to 15 |  |  |
| EPAS_torsionBarTorque | `19\|12@0+` | 0.01 | -20.5 | -20.5 to 20.45 | Nm |  |
| EPAS_handsOnLevel | `39\|2@0+` | 1 | 0 | 0 to 3 |  |  |
| EPAS_internalSAS | `37\|14@0+` | 0.1 | -819.2 | -819.2 to 819 | deg |  |
| EPAS_eacStatus | `55\|3@0+` | 1 | 0 | 0 to 7 |  |  |
| EPAS_sysStatusCounter | `51\|4@0+` | 1 | 0 | 0 to 15 |  |  |
| EPAS_sysStatusChecksum | `63\|8@0+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x003 (3) STW_ANGL_STAT

8 bytes, send rate not in the file, sender in the file: STW.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| StW_Angl | `5\|14@0+` | 0.5 | -2048 |  | deg | 16383 SNA |
| StW_AnglSpd | `21\|14@0+` | 0.5 | -2048 |  | /s | 16383 SNA |
| StW_AnglSens_Id | `35\|2@0+` | 1 | 0 | 3 to 3 |  | 2 MUST, 0 PSBL, 1 SELF |
| StW_AnglSens_Stat | `33\|2@0+` | 1 | 0 | -1 to 4 |  | 2 ERR, 3 ERR_INI, 1 INI, 0 OK |
| MC_STW_ANGL_STAT | `55\|4@0+` | 1 | 0 | 0 to 15 |  |  |
| CRC_STW_ANGL_STAT | `63\|8@0+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x00E (14) STW_ANGLHP_STAT

8 bytes, send rate not in the file, sender in the file: STW.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| StW_AnglHP | `5\|14@0+` | 0.1 | -819.2 | -819.2 to 819 | deg | 16383 SNA |
| StW_AnglHP_Spd | `21\|14@0+` | 0.5 | -4096 | -4096 to 4095.5 | deg/s | 16383 SNA |
| StW_AnglHP_Sens_Id | `35\|2@0+` | 1 | 0 |  |  | 3 SNA, 2 KOSTAL, 1 DELPHI, 0 TEST |
| StW_AnglHP_Sens_Stat | `33\|2@0+` | 1 | 0 |  |  | 3 SNA, 2 ERR, 1 INI, 0 OK |
| MC_STW_ANGLHP_STAT | `55\|4@0+` | 1 | 0 | 0 to 15 |  |  |
| CRC_STW_ANGLHP_STAT | `63\|8@0+` | 1 | 0 |  |  |  |

</details>

### 0x214 (532) EPB_epasControl

3 bytes, send rate not in the file, sender in the file: EPB.

<details><summary>3 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| EPB_epasEACAllow | `2\|3@0+` | 1 | 0 | 4 to 7 |  |  |
| EPB_epasControlCounter | `11\|4@0+` | 1 | 0 | 0 to 15 |  |  |
| EPB_epasControlChecksum | `23\|8@0+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x06D (109) SBW_RQ_SCCM

4 bytes, send rate not in the file, sender in the file: STW.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| StW_Sw_Stat3 | `0\|3@1+` | 1 | 0 |  |  | 7 SNA, 6 NDEF6, 5 NDEF5, 4 NDEF4, 3 PLUS_MINUS, 2 MINUS, 1 PLUS, 0 NPSD |
| MsgTxmtId | `6\|2@1+` | 1 | 0 |  |  | 3 NDEF3, 2 NDEF2, 1 SCCM, 0 EWM |
| TSL_RND_Posn_StW | `8\|4@1+` | 1 | 0 |  |  | 15 SNA, 8 D, 6 INI, 4 N_DOWN, 2 N_UP, 1 R, 0 IDLE |
| TSL_P_Psd_StW | `12\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 INI, 1 PSD, 0 IDLE |
| MC_SBW_RQ_SCCM | `20\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| CRC_SBW_RQ_SCCM | `24\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x045 (69) STW_ACTN_RQ

8 bytes, send rate not in the file, sender in the file: STW.

<details><summary>31 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| SpdCtrlLvr_Stat | `0\|6@1+` | 1 | 0 |  |  | 32 DN_1ST, 16 UP_1ST, 8 DN_2ND, 4 UP_2ND, 2 RWD, 1 FWD, 0 IDLE |
| VSL_Enbl_Rq | `6\|1@1+` | 1 | 0 |  |  |  |
| SpdCtrlLvrStat_Inv | `7\|1@1+` | 1 | 0 |  |  |  |
| DTR_Dist_Rq | `8\|8@1+` | 1 | 0 | 0 to 200 |  | 255 SNA, 200 ACC_DIST_7, 166 ACC_DIST_6, 133 ACC_DIST_5, 100 ACC_DIST_4, 66 ACC_DIST_3, 33 ACC_DIST_2, 0 ACC_DIST_1 |
| TurnIndLvr_Stat | `16\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 RIGHT, 1 LEFT, 0 IDLE |
| HiBmLvr_Stat | `18\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 HIBM_FLSH_ON_PSD, 1 HIBM_ON_PSD, 0 IDLE |
| WprWashSw_Psd | `20\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 WASH, 1 TIPWIPE, 0 NPSD |
| WprWash_R_Sw_Posn_V2 | `22\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 WASH, 1 INTERVAL, 0 OFF |
| StW_Lvr_Stat | `24\|3@1+` | 1 | 0 |  |  | 4 STW_BACK, 3 STW_FWD, 2 STW_DOWN, 1 STW_UP, 0 NPSD |
| StW_Cond_Flt | `27\|1@1+` | 1 | 0 |  |  |  |
| StW_Cond_Psd | `28\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 DOWN, 1 UP, 0 NPSD |
| HrnSw_Psd | `30\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 NDEF2, 1 PSD, 0 NPSD |
| StW_Sw00_Psd | `32\|1@1+` | 1 | 0 |  |  | 1 PRESSED, 0 NOT_PRESSED_SNA |
| StW_Sw01_Psd | `33\|1@1+` | 1 | 0 |  |  | 1 PRESSED, 0 NOT_PRESSED_SNA |
| StW_Sw02_Psd | `34\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw03_Psd | `35\|1@1+` | 1 | 0 |  |  | 1 PRESSED, 0 NOT_PRESSED_SNA |
| StW_Sw04_Psd | `36\|1@1+` | 1 | 0 |  |  | 1 PRESSED, 0 NOT_PRESSED_SNA |
| StW_Sw05_Psd | `37\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw06_Psd | `38\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw07_Psd | `39\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw08_Psd | `40\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw09_Psd | `41\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw10_Psd | `42\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw11_Psd | `43\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw12_Psd | `44\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw13_Psd | `45\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw14_Psd | `46\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw15_Psd | `47\|1@1+` | 1 | 0 |  |  |  |
| WprSw6Posn | `48\|3@1+` | 1 | 0 |  |  | 7 SNA, 6 STAGE2, 5 STAGE1, 4 INTERVAL4, 3 INTERVAL3, 2 INTERVAL2, 1 INTERVAL1, 0 OFF |
| MC_STW_ACTN_RQ | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| CRC_STW_ACTN_RQ | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

## Model S, from opendbc (comma.ai), Model S powertrain bus

File: [`tesla_model_s_steering_stalks_opendbc_powertrain.dbc`](tesla_model_s_steering_stalks_opendbc_powertrain.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x238 | 568 | STW_ACTN_RQ | 8 |  | 31 |

### 0x238 (568) STW_ACTN_RQ

8 bytes, send rate not in the file, sender in the file: STW.

<details><summary>31 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| SpdCtrlLvr_Stat | `0\|6@1+` | 1 | 0 |  |  | 32 DN_1ST, 16 UP_1ST, 8 DN_2ND, 4 UP_2ND, 2 RWD, 1 FWD, 0 IDLE |
| VSL_Enbl_Rq | `6\|1@1+` | 1 | 0 |  |  |  |
| SpdCtrlLvrStat_Inv | `7\|1@1+` | 1 | 0 |  |  |  |
| DTR_Dist_Rq | `8\|8@1+` | 1 | 0 | 0 to 200 |  | 255 SNA, 200 ACC_DIST_7, 166 ACC_DIST_6, 133 ACC_DIST_5, 100 ACC_DIST_4, 66 ACC_DIST_3, 33 ACC_DIST_2, 0 ACC_DIST_1 |
| TurnIndLvr_Stat | `16\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 RIGHT, 1 LEFT, 0 IDLE |
| HiBmLvr_Stat | `18\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 HIBM_FLSH_ON_PSD, 1 HIBM_ON_PSD, 0 IDLE |
| WprWashSw_Psd | `20\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 WASH, 1 TIPWIPE, 0 NPSD |
| WprWash_R_Sw_Posn_V2 | `22\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 WASH, 1 INTERVAL, 0 OFF |
| StW_Lvr_Stat | `24\|3@1+` | 1 | 0 |  |  | 4 STW_BACK, 3 STW_FWD, 2 STW_DOWN, 1 STW_UP, 0 NPSD |
| StW_Cond_Flt | `27\|1@1+` | 1 | 0 |  |  |  |
| StW_Cond_Psd | `28\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 DOWN, 1 UP, 0 NPSD |
| HrnSw_Psd | `30\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 NDEF2, 1 PSD, 0 NPSD |
| StW_Sw00_Psd | `32\|1@1+` | 1 | 0 |  |  | 1 PRESSED, 0 NOT_PRESSED_SNA |
| StW_Sw01_Psd | `33\|1@1+` | 1 | 0 |  |  | 1 PRESSED, 0 NOT_PRESSED_SNA |
| StW_Sw02_Psd | `34\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw03_Psd | `35\|1@1+` | 1 | 0 |  |  | 1 PRESSED, 0 NOT_PRESSED_SNA |
| StW_Sw04_Psd | `36\|1@1+` | 1 | 0 |  |  | 1 PRESSED, 0 NOT_PRESSED_SNA |
| StW_Sw05_Psd | `37\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw06_Psd | `38\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw07_Psd | `39\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw08_Psd | `40\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw09_Psd | `41\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw10_Psd | `42\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw11_Psd | `43\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw12_Psd | `44\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw13_Psd | `45\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw14_Psd | `46\|1@1+` | 1 | 0 |  |  |  |
| StW_Sw15_Psd | `47\|1@1+` | 1 | 0 |  |  |  |
| WprSw6Posn | `48\|3@1+` | 1 | 0 |  |  | 7 SNA, 6 STAGE2, 5 STAGE1, 4 INTERVAL4, 3 INTERVAL3, 2 INTERVAL2, 1 INTERVAL1, 0 OFF |
| MC_STW_ACTN_RQ | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| CRC_STW_ACTN_RQ | `56\|8@1+` | 1 | 0 |  |  |  |

</details>
