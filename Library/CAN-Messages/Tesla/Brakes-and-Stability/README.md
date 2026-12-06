# Tesla: Brakes and Stability

ABS and stability control (ESP), iBooster, parking brakes, wheel speeds, motion sensors.

Made by [`Tools/build_can_library.py`](../../Tools/build_can_library.py). Don't edit it by hand: change the script or the original files and run the script again.

| File | Car | Taken from | Messages | Signals |
|---|---|---|---|---|
| [`tesla_model_3_brakes_stability_model3dbc.dbc`](tesla_model_3_brakes_stability_model3dbc.dbc) | Model 3/Y | [model3dbc (Josh Wardell), Model 3/Y vehicle and chassis buses](https://github.com/joshwardell/model3dbc) | 11 | 114 |
| [`tesla_model_3_brakes_stability_opendbc_party.dbc`](tesla_model_3_brakes_stability_opendbc_party.dbc) | Model 3 | [opendbc (comma.ai), Model 3 party bus](https://github.com/commaai/opendbc) | 4 | 49 |
| [`tesla_model_s_brakes_stability_opendbc.dbc`](tesla_model_s_brakes_stability_opendbc.dbc) | Model S | [opendbc (comma.ai), Model S](https://github.com/commaai/opendbc) | 3 | 28 |
| [`tesla_model_s_brakes_stability_opendbc_powertrain.dbc`](tesla_model_s_brakes_stability_opendbc_powertrain.dbc) | Model S | [opendbc (comma.ai), Model S powertrain bus](https://github.com/commaai/opendbc) | 1 | 1 |

**How to read a signal's layout:** `32|16@1-` means it starts at bit 32, is 16 bits
long, is little-endian (`@1`; `@0` is big-endian) and signed (`-`; `+` is unsigned).
The value is raw × scale + offset. IDs are the same number twice: hex as a sniffer
prints it, decimal as the DBC file writes it.

## Model 3/Y, from model3dbc (Josh Wardell), Model 3/Y vehicle and chassis buses

File: [`tesla_model_3_brakes_stability_model3dbc.dbc`](tesla_model_3_brakes_stability_model3dbc.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x101 | 257 | ID101RCM_inertial1 | 8 |  | 8 |
| 0x111 | 273 | ID111RCM_inertial2 | 8 |  | 8 |
| 0x116 | 278 | RCM_inertial2New | 8 |  | 8 |
| 0x145 | 325 | ID145ESP_status | 8 |  | 24 |
| 0x39D | 925 | ID39DIBST_status | 5 |  | 6 |
| 0x155 | 341 | ID155WheelAngles | 8 |  | 13 |
| 0x175 | 373 | ID175WheelSpeed | 8 |  | 6 |
| 0x185 | 389 | ID185ESP_brakeTorque | 8 |  | 7 |
| 0x3FE | 1022 | ID3FEbrakeTemps | 5 | 1000 ms | 4 |
| 0x228 | 552 | ID228EPBrightStatus | 8 |  | 15 |
| 0x288 | 648 | ID288EPBleftStatus | 8 |  | 15 |

### 0x101 (257) ID101RCM_inertial1

8 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>8 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| RCM_yawRate | `0\|16@1-` | 0.0001 | 0 | -3.2766 to 3.2766 | rad/s | 32768 SNA; Yaw |
| RCM_pitchRate | `16\|15@1-` | 0.00025 | 0 | -4.096 to 4.09575 | rad/s | 16384 SNA; Pitch |
| RCM_rollRate | `31\|15@1-` | 0.00025 | 0 | -4.096 to 4.09575 | rad/s | 16384 SNA; Roll |
| RCM_rollRateQF | `46\|2@1+` | 1 | 0 | 0 to 3 |  | 3 FAULTED, 0 INIT, 2 TEMP_INVALID, 1 VALID |
| RCM_yawRateQF | `48\|1@1+` | 1 | 0 | 0 to 1 |  | 0 FAULTED, 1 NOT_FAULTED |
| RCM_pitchRateQF | `50\|2@1+` | 1 | 0 | 0 to 3 |  | 3 FAULTED, 0 INIT, 2 TEMP_INVALID, 1 VALID |
| RCM_inertial1Counter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| RCM_inertial1Checksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x111 (273) ID111RCM_inertial2

8 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>8 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| RCM_longitudinalAccel | `0\|16@1-` | 0.00125 | 0 | -40.9575 to 40.9575 | m/s^2 | 32768 SNA; F/B Acceleration |
| RCM_lateralAccel | `16\|16@1-` | 0.00125 | 0 | -40.9575 to 40.9575 | m/s^2 | 32768 SNA; L/R Acceleration |
| RCM_verticalAccel | `32\|16@1-` | 0.00125 | 0 | -40.9575 to 40.9575 | m/s^2 | 32768 SNA; Vertical Acceleration |
| RCM_longitudinalAccelQF | `48\|1@1+` | 1 | 0 | 0 to 1 |  | 0 FAULTED, 1 NOT_FAULTED |
| RCM_lateralAccelQF | `49\|1@1+` | 1 | 0 | 0 to 1 |  | 0 FAULTED, 1 NOT_FAULTED |
| RCM_verticalAccelQF | `50\|1@1+` | 1 | 0 | 0 to 1 |  | 0 FAULTED, 1 NOT_FAULTED |
| RCM_inertial2Counter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| RCM_inertial2Checksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x116 (278) RCM_inertial2New

8 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>8 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| RCM_longitudinalAccel | `0\|16@1-` | 0.00125 | 0 | -40.9575 to 40.9575 | m/s^2 |  |
| RCM_lateralAccel | `16\|16@1-` | 0.00125 | 0 | -40.9575 to 40.9575 | m/s^2 |  |
| RCM_verticalAccel | `32\|16@1-` | 0.00125 | 0 | -40.9575 to 40.9575 | m/s^2 |  |
| RCM_longitudinalAccelQF | `48\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| RCM_lateralAccelQF | `49\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| RCM_verticalAccelQF | `50\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| RCM_inertial2Counter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| RCM_inertial2Checksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x145 (325) ID145ESP_status

8 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>24 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| ESP_statusChecksum | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| ESP_statusCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| ESP_espModeActive | `12\|2@1+` | 1 | 0 | 0 to 3 |  | 0 ESP_MODE_00_NORMAL, 1 ESP_MODE_01, 2 ESP_MODE_02, 3 ESP_MODE_03 |
| ESP_stabilityControlSts2 | `14\|2@1+` | 1 | 0 | 0 to 3 |  | 2 ENGAGED, 3 FAULTED, 0 INIT, 1 ON |
| ESP_ebdFaultLamp | `16\|1@1+` | 1 | 0 | 0 to 1 |  | 0 EBD_FAULT_LAMP_OFF, 1 EBD_FAULT_LAMP_ON |
| ESP_absFaultLamp | `17\|1@1+` | 1 | 0 | 0 to 1 |  | 0 ABS_FAULT_LAMP_OFF, 1 ABS_FAULT_LAMP_ON |
| ESP_espFaultLamp | `18\|1@1+` | 1 | 0 | 0 to 1 |  | 0 ESP_FAULT_LAMP_OFF, 1 ESP_FAULT_LAMP_ON |
| ESP_hydraulicBoostEnabled | `19\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| ESP_espLampFlash | `20\|1@1+` | 1 | 0 | 0 to 1 |  | 1 ESP_LAMP_FLASH, 0 ESP_LAMP_OFF |
| ESP_brakeLamp | `21\|1@1+` | 1 | 0 | 0 to 1 |  | 0 LAMP_OFF, 1 LAMP_ON |
| ESP_absBrakeEvent2 | `22\|2@1+` | 1 | 0 | 0 to 3 |  | 2 ABS_EVENT_ACTIVE_FRONT, 1 ABS_EVENT_ACTIVE_FRONT_REAR, 3 ABS_EVENT_ACTIVE_REAR, 0 ABS_EVENT_NOT_ACTIVE |
| ESP_longitudinalAccelQF | `24\|1@1+` | 1 | 0 | 0 to 1 |  | 1 IN_SPEC, 0 UNDEFINABLE_ACCURACY |
| ESP_lateralAccelQF | `25\|1@1+` | 1 | 0 | 0 to 1 |  | 1 IN_SPEC, 0 UNDEFINABLE_ACCURACY |
| ESP_yawRateQF | `26\|1@1+` | 1 | 0 | 0 to 1 |  | 1 IN_SPEC, 0 UNDEFINABLE_ACCURACY |
| ESP_steeringAngleQF | `27\|1@1+` | 1 | 0 | 0 to 1 |  | 1 IN_SPEC, 0 UNDEFINABLE_ACCURACY |
| ESP_brakeDiscWipingActive | `28\|1@1+` | 1 | 0 | 0 to 1 |  | 1 BDW_ACTIVE, 0 BDW_INACTIVE |
| ESP_driverBrakeApply | `29\|2@1+` | 1 | 0 | 0 to 3 |  | 2 Driver_applying_brakes, 3 Faulty_SNA, 0 NotInit_orOff, 1 Not_Applied |
| ESP_brakeApply | `31\|1@1+` | 1 | 0 | 0 to 1 |  | 1 BLS_ACTIVE, 0 BLS_INACTIVE |
| ESP_cdpStatus | `34\|2@1+` | 1 | 0 | 0 to 3 |  | 2 ACTUATING_EPB_CDP, 3 CDP_COMMAND_INVALID, 1 CDP_IS_AVAILABLE, 0 CDP_IS_NOT_AVAILABLE |
| ESP_ptcTargetState | `36\|2@1+` | 1 | 0 | 0 to 3 |  | 1 BACKUP, 0 FAULT, 2 ON, 3 SNA |
| ESP_btcTargetState | `38\|2@1+` | 1 | 0 | 0 to 3 |  | 1 BACKUP, 0 OFF, 2 ON, 3 SNA |
| ESP_ebrStandstillSkid | `48\|1@1+` | 1 | 0 | 0 to 1 |  | 0 NO_STANDSTILL_SKID, 1 STANDSTILL_SKID_DETECTED |
| ESP_ebrStatus | `49\|2@1+` | 1 | 0 | 0 to 3 |  | 2 ACTUATING_DI_EBR, 3 EBR_COMMAND_INVALID, 1 EBR_IS_AVAILABLE, 0 EBR_IS_NOT_AVAILABLE |
| ESP_brakeTorqueTarget | `51\|13@1+` | 2 | 0 | 0 to 16382 | Nm | 8191 SNA |

</details>

### 0x39D (925) ID39DIBST_status

5 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| IBST_statusChecksum | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| IBST_statusCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| IBST_iBoosterStatus | `12\|3@1+` | 1 | 0 | 0 to 6 |  | 4 IBOOSTER_ACTIVE_GOOD_CHECK, 6 IBOOSTER_ACTUATION, 3 IBOOSTER_DIAGNOSTIC, 2 IBOOSTER_FAILURE, 1 IBOOSTER_INIT, 0 IBOOSTER_OFF, 5 IBOOSTER_READY |
| IBST_driverBrakeApply | `16\|2@1+` | 1 | 0 | 0 to 3 |  | 1 BRAKES_NOT_APPLIED, 2 DRIVER_APPLYING_BRAKES, 3 FAULT, 0 NOT_INIT_OR_OFF |
| IBST_internalState | `18\|3@1+` | 1 | 0 | 0 to 6 |  | 4 DIAGNOSTIC, 3 EXTERNAL_BRAKE_REQUEST, 2 LOCAL_BRAKE_REQUEST, 0 NO_MODE_ACTIVE, 6 POST_DRIVE_CHECK, 1 PRE_DRIVE_CHECK, 5 TRANSITION_TO_IDLE |
| IBST_sInputRodDriver | `21\|12@1+` | 0.015625 | -5 | -5 to 47 | mm |  |

</details>

### 0x155 (341) ID155WheelAngles

8 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>13 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| WheelAngleTicsFL155 | `0\|8@1+` | 1.40625 | 0 | 0 to 358.594 | deg |  |
| WheelAngleTicsFR155 | `8\|8@1+` | 1.40625 | 0 | 0 to 358.594 | deg |  |
| WheelAngleTicsRL155 | `16\|8@1+` | 1.40625 | 0 | 0 to 358.594 | deg |  |
| WheelAngleTicsRR155 | `24\|8@1+` | 1.40625 | 0 | 0 to 358.594 | deg |  |
| ESP_WheelRotationReR | `32\|2@1+` | 1 | 0 | 0 to 3 |  | 3 WR_NOT_DEFINABLE, 2 WR_STANDSTILL, 1 WR_BACKWARD, 0 WR_FORWARD |
| ESP_WheelRotationReL | `34\|2@1+` | 1 | 0 | 0 to 3 |  | 3 WR_NOT_DEFINABLE, 2 WR_STANDSTILL, 1 WR_BACKWARD, 0 WR_FORWARD |
| ESP_WheelRotationFrR | `36\|2@1+` | 1 | 0 | 0 to 3 |  | 3 WR_NOT_DEFINABLE, 2 WR_STANDSTILL, 1 WR_BACKWARD, 0 WR_FORWARD |
| ESP_WheelRotationFrL | `38\|2@1+` | 1 | 0 | 0 to 3 |  | 3 WR_NOT_DEFINABLE, 2 WR_STANDSTILL, 1 WR_BACKWARD, 0 WR_FORWARD |
| ESP_wheelSpeedsQF | `40\|1@1+` | 1 | 0 | 0 to 1 |  | 1 ALL_WSS_VALID, 0 ONE_OR_MORE_WSS_INVALID |
| ESP_vehicleStandstillSts | `41\|1@1+` | 1 | 0 | 0 to 1 |  | 1 STANDSTILL, 0 NOT_STANDSTILL |
| ESP_vehicleSpeed | `42\|10@1+` | 0.5 | 0 | 0 to 511 | kph | 1023 ESP_VEHICLE_SPEED_SNA |
| ESP_wheelRotationCounter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| ESP_wheelRotationChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x175 (373) ID175WheelSpeed

8 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| WheelSpeedFL175 | `0\|13@1+` | 0.04 | 0 | 0 to 327.64 | KPH | 8191 SNA |
| WheelSpeedFR175 | `13\|13@1+` | 0.04 | 0 | 0 to 327.64 | KPH | 8191 SNA |
| WheelSpeedRL175 | `26\|13@1+` | 0.04 | 0 | 0 to 327.64 | KPH | 8191 SNA |
| WheelSpeedRR175 | `39\|13@1+` | 0.04 | 0 | 0 to 327.64 | KPH | 8191 SNA |
| ESP_wheelSpeedsCounter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| ESP_wheelSpeedsChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x185 (389) ID185ESP_brakeTorque

8 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>7 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| ESP_brakeTorqueFrL | `0\|12@1+` | 2 | 0 | 0 to 8190 | Nm | 4095 SNA |
| ESP_brakeTorqueFrR | `12\|12@1+` | 2 | 0 | 0 to 8190 | Nm | 4095 SNA |
| ESP_brakeTorqueReL | `24\|12@1+` | 2 | 0 | 0 to 8190 | Nm | 4095 SNA |
| ESP_brakeTorqueReR | `36\|12@1+` | 2 | 0 | 0 to 8190 | Nm | 4095 SNA |
| ESP_brakeTorqueQF | `50\|1@1+` | 1 | 0 | 0 to 1 |  | 1 IN_SPEC, 0 UNDEFINABLE_ACCURACY |
| ESP_brakeTorqueCounter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| ESP_brakeTorqueChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x3FE (1022) ID3FEbrakeTemps

5 bytes, every 1000 ms, sender in the file: VehicleBus.
Note in the file: Brake Temps Estimated

<details><summary>4 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| BrakeTempFL3FE | `0\|10@1+` | 1 | -40 |  | C |  |
| BrakeTempFR3FE | `10\|10@1+` | 1 | -40 |  | C |  |
| BrakeTempRL3FE | `20\|10@1+` | 1 | -40 |  | C |  |
| BrakeTempRR3FE | `30\|10@1+` | 1 | -40 |  | C |  |

</details>

### 0x228 (552) ID228EPBrightStatus

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>15 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| EPBRunitStatus228 | `0\|5@1+` | 1 | 0 |  |  | 10 Disengaging, 8 Engaging, 3 ParkEngaged, 1 DriveReleased |
| EPBRunitFaultStatus228 | `5\|2@1+` | 1 | 0 |  |  |  |
| EPBRsummonState228 | `7\|3@1+` | 1 | 0 |  |  |  |
| EPBRdisconnected228 | `10\|1@1+` | 1 | 0 |  |  |  |
| EPBRlockoutUnlockCount228 | `11\|7@1+` | 1 | 0 |  |  |  |
| EPBResmCaliperRequest228 | `18\|3@1+` | 1 | 0 |  |  | 3 disengaging, 2 engaging, 1 idle |
| EPBRcsmFaultReason228 | `21\|5@1+` | 1 | 0 |  |  |  |
| EPBResmOperationTrigger228 | `26\|5@1+` | 1 | 0 |  |  | 22 SuperPark, 6 Released, 1 ParkEngaged |
| EPBRsummonFaultReason228 | `31\|5@1+` | 1 | 0 |  |  |  |
| EPBRlocalServiceModeActive228 | `36\|1@1+` | 1 | 0 |  |  |  |
| EPBR12VFilt228 | `37\|12@1+` | 0.00544368 | 0 |  | V |  |
| EPBRCDPQualified228 | `49\|2@1+` | 1 | 0 |  |  |  |
| EPBRinternalCDPRequest228 | `51\|1@1+` | 1 | 0 |  |  |  |
| EPBRinternalStatusCounter228 | `52\|4@1+` | 1 | 0 |  |  |  |
| EPBRinternalStatusChecksum228 | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x288 (648) ID288EPBleftStatus

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>15 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| EPBLunitStatus288 | `0\|5@1+` | 1 | 0 |  |  | 10 Disengaging, 8 Engaging, 3 ParkEngaged, 1 DriveReleased |
| EPBLunitFaultStatus288 | `5\|2@1+` | 1 | 0 |  |  |  |
| EPBLsummonState288 | `7\|3@1+` | 1 | 0 |  |  |  |
| EPBLdisconnected288 | `10\|1@1+` | 1 | 0 |  |  |  |
| EPBLlockoutUnlockCount288 | `11\|7@1+` | 1 | 0 |  |  |  |
| EPBLesmCaliperRequest288 | `18\|3@1+` | 1 | 0 |  |  | 3 disengaging, 2 engaging, 1 idle |
| EPBLcsmFaultReason288 | `21\|5@1+` | 1 | 0 |  |  |  |
| EPBLesmOperationTrigger288 | `26\|5@1+` | 1 | 0 |  |  | 22 SuperPark, 6 Released, 1 ParkEngaged |
| EPBLsummonFaultReason288 | `31\|5@1+` | 1 | 0 |  |  |  |
| EPBLlocalServiceModeActive288 | `36\|1@1+` | 1 | 0 |  |  |  |
| EPBL12VFilt288 | `37\|12@1+` | 0.00544368 | 0 |  | V |  |
| EPBLCDPQualified288 | `49\|2@1+` | 1 | 0 |  |  |  |
| EPBLinternalCDPRequest288 | `51\|1@1+` | 1 | 0 |  |  |  |
| EPBLinternalStatusCounter288 | `52\|4@1+` | 1 | 0 |  |  |  |
| EPBLinternalStatusChecksum288 | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

## Model 3, from opendbc (comma.ai), Model 3 party bus

File: [`tesla_model_3_brakes_stability_opendbc_party.dbc`](tesla_model_3_brakes_stability_opendbc_party.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x155 | 341 | ESP_B | 8 |  | 13 |
| 0x175 | 373 | ESP_wheelSpeeds | 8 |  | 6 |
| 0x39D | 925 | IBST_status | 5 |  | 6 |
| 0x145 | 325 | ESP_status | 8 |  | 24 |

### 0x155 (341) ESP_B

8 bytes, send rate not in the file, sender in the file: PARTY.

<details><summary>13 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| ESP_wheelPulseCountFrL | `0\|8@1+` | 1 | 0 | 0 to 254 | 1 | 255 SNA |
| ESP_wheelPulseCountFrR | `8\|8@1+` | 1 | 0 | 0 to 254 | 1 | 255 SNA |
| ESP_wheelPulseCountReL | `16\|8@1+` | 1 | 0 | 0 to 254 | 1 | 255 SNA |
| ESP_wheelPulseCountReR | `24\|8@1+` | 1 | 0 | 0 to 254 | 1 | 255 SNA |
| ESP_WheelRotationReR | `32\|2@1+` | 1 | 0 | 0 to 3 |  | 1 WR_BACKWARD, 0 WR_FORWARD, 3 WR_NOT_DEFINABLE, 2 WR_STANDSTILL |
| ESP_WheelRotationReL | `34\|2@1+` | 1 | 0 | 0 to 3 |  | 1 WR_BACKWARD, 0 WR_FORWARD, 3 WR_NOT_DEFINABLE, 2 WR_STANDSTILL |
| ESP_WheelRotationFrR | `36\|2@1+` | 1 | 0 | 0 to 3 |  | 1 WR_BACKWARD, 0 WR_FORWARD, 3 WR_NOT_DEFINABLE, 2 WR_STANDSTILL |
| ESP_WheelRotationFrL | `38\|2@1+` | 1 | 0 | 0 to 3 |  | 1 WR_BACKWARD, 0 WR_FORWARD, 3 WR_NOT_DEFINABLE, 2 WR_STANDSTILL |
| ESP_wheelSpeedsQF | `40\|1@1+` | 1 | 0 | 0 to 1 |  | 0 ONE_OR_MORE_WSS_INVALID, 1 ALL_WSS_VALID |
| ESP_vehicleStandstillSts | `41\|1@1+` | 1 | 0 | 0 to 1 |  | 1 STANDSTILL, 0 NOT_STANDSTILL |
| ESP_vehicleSpeed | `42\|10@1+` | 0.5 | 0 | 0 to 511 | kph | 1023 ESP_VEHICLE_SPEED_SNA |
| ESP_wheelRotationCounter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| ESP_wheelRotationChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x175 (373) ESP_wheelSpeeds

8 bytes, send rate not in the file, sender in the file: CH.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| ESP_wheelSpeedFrL | `0\|13@1+` | 0.04 | 0 | 0 to 327.64 | km/h |  |
| ESP_wheelSpeedFrR | `13\|13@1+` | 0.04 | 0 | 0 to 327.64 | km/h |  |
| ESP_wheelSpeedReL | `26\|13@1+` | 0.04 | 0 | 0 to 327.64 | km/h |  |
| ESP_wheelSpeedReR | `39\|13@1+` | 0.04 | 0 | 0 to 327.64 | km/h |  |
| ESP_wheelSpeedsCounter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| ESP_wheelSpeedsChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x39D (925) IBST_status

5 bytes, send rate not in the file, sender in the file: PARTY.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| IBST_statusChecksum | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| IBST_statusCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| IBST_iBoosterStatus | `12\|3@1+` | 1 | 0 | 0 to 6 |  | 6 IBOOSTER_ACTUATION, 4 IBOOSTER_ACTIVE_GOOD_CHECK, 2 IBOOSTER_FAILURE, 5 IBOOSTER_READY, 3 IBOOSTER_DIAGNOSTIC, 0 IBOOSTER_OFF, 1 IBOOSTER_INIT |
| IBST_driverBrakeApply | `16\|2@1+` | 1 | 0 | 0 to 3 |  | 1 BRAKES_NOT_APPLIED, 2 DRIVER_APPLYING_BRAKES, 3 FAULT, 0 NOT_INIT_OR_OFF |
| IBST_internalState | `18\|3@1+` | 1 | 0 | 0 to 6 |  | 5 TRANSITION_TO_IDLE, 0 NO_MODE_ACTIVE, 4 DIAGNOSTIC, 6 POST_DRIVE_CHECK, 1 PRE_DRIVE_CHECK, 3 EXTERNAL_BRAKE_REQUEST, 2 LOCAL_BRAKE_REQUEST |
| IBST_sInputRodDriver | `21\|12@1+` | 0.015625 | -5 | -5 to 47 | mm |  |

</details>

### 0x145 (325) ESP_status

8 bytes, send rate not in the file, sender in the file: PARTY.

<details><summary>24 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| ESP_statusChecksum | `0\|8@1+` | 1 | 0 |  |  |  |
| ESP_statusCounter | `8\|4@1+` | 1 | 0 |  |  |  |
| ESP_espModeActive | `12\|2@1+` | 1 | 0 |  |  | 0 00_NORMAL, 1 01, 2 02, 3 03 |
| ESP_stabilityControlSts2 | `14\|2@1+` | 1 | 0 |  |  | 0 INIT, 1 ON, 2 ENGAGED, 3 FAULTED |
| ESP_ebdFaultLamp | `16\|1@1+` | 1 | 0 |  |  | 0 OFF, 1 ON |
| ESP_absFaultLamp | `17\|1@1+` | 1 | 0 |  |  | 0 OFF, 1 ON |
| ESP_espFaultLamp | `18\|1@1+` | 1 | 0 |  |  | 0 OFF, 1 ON |
| ESP_hydraulicBoostEnabled | `19\|1@1+` | 1 | 0 |  |  |  |
| ESP_espLampFlash | `20\|1@1+` | 1 | 0 |  |  | 0 OFF, 1 FLASH |
| ESP_brakeLamp | `21\|1@1+` | 1 | 0 |  |  | 0 OFF, 1 ON |
| ESP_absBrakeEvent2 | `22\|2@1+` | 1 | 0 |  |  | 0 NOT_ACTIVE, 1 ACTIVE_FRONT_REAR, 2 ACTIVE_FRONT, 3 ACTIVE_REAR |
| ESP_longitudinalAccelQF | `24\|1@1+` | 1 | 0 |  |  | 0 UNDEFINABLE_ACCURACY, 1 IN_SPEC |
| ESP_lateralAccelQF | `25\|1@1+` | 1 | 0 |  |  | 0 UNDEFINABLE_ACCURACY, 1 IN_SPEC |
| ESP_yawRateQF | `26\|1@1+` | 1 | 0 |  |  | 0 UNDEFINABLE_ACCURACY, 1 IN_SPEC |
| ESP_steeringAngleQF | `27\|1@1+` | 1 | 0 |  |  | 0 UNDEFINABLE_ACCURACY, 1 IN_SPEC |
| ESP_brakeDiscWipingActive | `28\|1@1+` | 1 | 0 |  |  | 0 INACTIVE, 1 ACTIVE |
| ESP_driverBrakeApply | `29\|2@1+` | 1 | 0 |  |  | 0 NotInit_orOff, 1 Not_Applied, 2 Driver_applying_brakes, 3 Faulty_SNA |
| ESP_brakeApply | `31\|1@1+` | 1 | 0 |  |  | 0 INACTIVE, 1 ACTIVE |
| ESP_cdpStatus | `34\|2@1+` | 1 | 0 |  |  | 0 CDP_IS_NOT_AVAILABLE, 1 CDP_IS_AVAILABLE, 2 ACTUATING_EPB_CDP, 3 CDP_COMMAND_INVALID |
| ESP_ptcTargetState | `36\|2@1+` | 1 | 0 |  |  | 0 FAULT, 1 BACKUP, 2 ON, 3 SNA |
| ESP_btcTargetState | `38\|2@1+` | 1 | 0 |  |  | 0 OFF, 1 BACKUP, 2 ON, 3 SNA |
| ESP_ebrStandstillSkid | `48\|1@1+` | 1 | 0 |  |  | 0 NO_STANDSTILL_SKID, 1 STANDSTILL_SKID_DETECTED |
| ESP_ebrStatus | `49\|2@1+` | 1 | 0 |  |  | 0 EBR_IS_NOT_AVAILABLE, 1 EBR_IS_AVAILABLE, 2 ACTUATING_DI_EBR, 3 EBR_COMMAND_INVALID |
| ESP_brakeTorqueTarget | `51\|13@1+` | 2 | 0 |  | Nm | 8191 SNA |

</details>

## Model S, from opendbc (comma.ai), Model S

File: [`tesla_model_s_brakes_stability_opendbc.dbc`](tesla_model_s_brakes_stability_opendbc.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x135 | 309 | ESP_135h | 5 |  | 19 |
| 0x155 | 341 | ESP_B | 8 |  | 8 |
| 0x20A | 522 | BrakeMessage | 8 |  | 1 |

### 0x135 (309) ESP_135h

5 bytes, send rate not in the file, sender in the file: ESP.

<details><summary>19 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| ESP_espLampFlash | `7\|1@0+` | 1 | 0 | -1 to 2 |  | 1 FLASH, 0 OFF |
| ESP_espFaultLamp | `6\|1@0+` | 1 | 0 | -1 to 2 |  | 0 OFF, 1 ON |
| ESP_tcLampFlash | `5\|1@0+` | 1 | 0 | -1 to 2 |  | 1 FLASH, 0 OFF |
| ESP_brakeDiscWipingActive | `4\|1@0+` | 1 | 0 | -1 to 2 |  | 1 ACTIVE, 0 INACTIVE |
| ESP_brakeLamp | `3\|1@0+` | 1 | 0 | -1 to 2 |  | 0 OFF, 1 ON |
| ESP_absBrakeEvent | `2\|1@0+` | 1 | 0 | -1 to 2 |  | 1 ACTIVE, 0 NOT_ACTIVE |
| ESP_hillStartAssistActive | `1\|2@0+` | 1 | 0 | -1 to 4 |  | 1 ACTIVE, 0 INACTIVE, 2 NOT_AVAILABLE, 3 SNA |
| ESP_tcOffLamp | `15\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| ESP_stabilityControlSts | `14\|3@0+` | 1 | 0 | 6 to 7 |  | 2 ENGAGED, 3 FAULTED, 5 INIT, 4 NOT_CONFIGURED, 0 OFF, 1 ON |
| ESP_135hCounter | `11\|4@0+` | 1 | 0 | 0 to 15 |  |  |
| ESP_135hChecksum | `23\|8@0+` | 1 | 0 | 0 to 255 |  |  |
| ESP_espOffLamp | `31\|1@0+` | 1 | 0 | -1 to 2 |  | 0 OFF, 1 ON |
| ESP_hydraulicBoostEnabled | `30\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| ESP_messageDynoModeActive | `29\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| ESP_tcDisabledByFault | `28\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| ESP_absFaultLamp | `27\|1@0+` | 1 | 0 | -1 to 2 |  | 0 OFF, 1 ON |
| ESP_messageEBDFailure | `26\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| ESP_messagePumpFailure | `25\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| ESP_messagePumpService | `24\|1@0+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x155 (341) ESP_B

8 bytes, send rate not in the file, sender in the file: ESP.

<details><summary>8 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| ESP_wheelPulseCountFrL | `7\|8@0+` | 1 | 0 | 0 to 254 |  |  |
| ESP_wheelPulseCountFrR | `15\|8@0+` | 1 | 0 | 0 to 254 |  |  |
| ESP_wheelPulseCountReL | `23\|8@0+` | 1 | 0 | 0 to 254 |  |  |
| ESP_wheelPulseCountReR | `31\|8@0+` | 1 | 0 | 0 to 254 |  |  |
| ESP_BChecksum | `39\|8@0+` | 1 | 0 | 0 to 255 |  |  |
| ESP_vehicleSpeed | `47\|16@0+` | 0.00999999978 | 0 |  | kph |  |
| ESP_BCounter | `62\|4@0+` | 1 | 0 | 1 to 15 |  |  |
| ESP_vehicleSpeedQF | `57\|2@0+` | 1 | 0 | 1 to 2 |  |  |

</details>

### 0x20A (522) BrakeMessage

8 bytes, send rate not in the file, sender in the file: XXX.

<details><summary>1 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| driverBrakeStatus | `2\|2@1+` | 1 | 0 | 0 to 3 |  | 2 APPLIED, 1 NOT_APPLIED |

</details>

## Model S, from opendbc (comma.ai), Model S powertrain bus

File: [`tesla_model_s_brakes_stability_opendbc_powertrain.dbc`](tesla_model_s_brakes_stability_opendbc_powertrain.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x1F8 | 504 | BrakeMessage | 8 |  | 1 |

### 0x1F8 (504) BrakeMessage

8 bytes, send rate not in the file, sender in the file: XXX.

<details><summary>1 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| driverBrakeStatus | `2\|2@1+` | 1 | 0 | 0 to 3 |  | 2 APPLIED, 1 NOT_APPLIED |

</details>
