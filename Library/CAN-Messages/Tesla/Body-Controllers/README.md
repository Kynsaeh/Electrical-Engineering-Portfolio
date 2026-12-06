# Tesla: Body Controllers

Body controllers (VCFRONT, VCLEFT, VCRIGHT), gateway, security, doors, lights, 12 V, car configuration, tire pressures.

Made by [`Tools/build_can_library.py`](../../Tools/build_can_library.py). Don't edit it by hand: change the script or the original files and run the script again.

| File | Car | Taken from | Messages | Signals |
|---|---|---|---|---|
| [`tesla_model_3_body_controllers_model3dbc.dbc`](tesla_model_3_body_controllers_model3dbc.dbc) | Model 3/Y | [model3dbc (Josh Wardell), Model 3/Y vehicle and chassis buses](https://github.com/joshwardell/model3dbc) | 31 | 890 |
| [`tesla_model_3_body_controllers_opendbc_vehicle.dbc`](tesla_model_3_body_controllers_opendbc_vehicle.dbc) | Model 3 | [opendbc (comma.ai), Model 3 vehicle bus](https://github.com/commaai/opendbc) | 5 | 132 |
| [`tesla_model_3_body_controllers_opendbc_party.dbc`](tesla_model_3_body_controllers_opendbc_party.dbc) | Model 3 | [opendbc (comma.ai), Model 3 party bus](https://github.com/commaai/opendbc) | 1 | 31 |
| [`tesla_model_s_body_controllers_opendbc.dbc`](tesla_model_s_body_controllers_opendbc.dbc) | Model S | [opendbc (comma.ai), Model S](https://github.com/commaai/opendbc) | 6 | 93 |

**How to read a signal's layout:** `32|16@1-` means it starts at bit 32, is 16 bits
long, is little-endian (`@1`; `@0` is big-endian) and signed (`-`; `+` is unsigned).
The value is raw × scale + offset. IDs are the same number twice: hex as a sniffer
prints it, decimal as the DBC file writes it.

## Model 3/Y, from model3dbc (Josh Wardell), Model 3/Y vehicle and chassis buses

File: [`tesla_model_3_body_controllers_model3dbc.dbc`](tesla_model_3_body_controllers_model3dbc.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x102 | 258 | ID102VCLEFT_doorStatus | 8 |  | 20 |
| 0x103 | 259 | ID103VCRIGHT_doorStatus | 8 |  | 21 |
| 0x113 | 275 | ID113GTW_bmpDebug | 3 |  | 10 |
| 0x119 | 281 | ID119VCSEC_windowRequests | 2 |  | 7 |
| 0x122 | 290 | ID122VCLEFT_doorStatus2 | 6 |  | 12 |
| 0x142 | 322 | ID142VCLEFT_liftgateStatus | 8 |  | 13 |
| 0x219 | 537 | ID219VCSEC_TPMSData | 5 |  | 17 |
| 0x42A | 1066 | ID42AVCSEC_TPMSConnectionData | 8 |  | 16 |
| 0x3A1 | 929 | ID3A1VCFRONT_vehicleStatus | 8 |  | 25 |
| 0x3E2 | 994 | ID3E2VCLEFT_lightStatus | 7 |  | 23 |
| 0x3F5 | 1013 | ID3F5VCFRONT_lighting | 8 |  | 28 |
| 0x3C3 | 963 | ID3C3VCRIGHT_switchStatus | 7 |  | 39 |
| 0x3E3 | 995 | ID3E3VCRIGHT_lightStatus | 2 |  | 6 |
| 0x743 | 1859 | ID743VCRIGHT_recallStatus | 1 |  | 3 |
| 0x221 | 545 | ID221VCFRONT_LVPowerState | 8 |  | 28 |
| 0x225 | 549 | ID225VCRIGHT_LVPowerState | 3 |  | 12 |
| 0x2F1 | 753 | ID2F1VCFRONT_eFuseDebugStatus | 8 |  | 99 |
| 0x242 | 578 | ID242VCLEFT_LVPowerState | 2 |  | 8 |
| 0x2E1 | 737 | ID2E1VCFRONT_status | 8 |  | 74 |
| 0x381 | 897 | ID381VCFRONT_logging1Hz | 8 |  | 168 |
| 0x318 | 792 | ID318SystemTimeUTC | 8 |  | 6 |
| 0x528 | 1320 | ID528UnixTime | 4 |  | 1 |
| 0x3C2 | 962 | ID3C2VCLEFT_switchStatus | 8 | 50 ms | 61 |
| 0x321 | 801 | ID321VCFRONT_sensors | 8 | 1000 ms | 9 |
| 0x301 | 769 | ID301VCFRONT_info | 8 |  | 21 |
| 0x201 | 513 | ID201VCFRONT_loggingAndVitals10Hz | 8 |  | 48 |
| 0x261 | 609 | ID261_12vBattStatus | 8 | 100 ms | 29 |
| 0x405 | 1029 | ID405VIN | 8 | 205 ms | 4 |
| 0x3B6 | 950 | ID3B6odometer | 4 | 1000 ms | 1 |
| 0x31F | 799 | ID31FTPMSsensors | 8 | 1000 ms | 8 |
| 0x7FF | 2047 | ID7FFcarConfig | 8 | 100 ms | 73 |

### 0x102 (258) ID102VCLEFT_doorStatus

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>20 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCLEFT_frontLatchStatus | `0\|4@1+` | 1 | 0 | 0 to 8 |  | 5 LATCH_AJAR, 2 LATCH_CLOSED, 3 LATCH_CLOSING, 7 LATCH_DEFAULT, 8 LATCH_FAULT, 1 LATCH_OPENED, 4 LATCH_OPENING, 0 LATCH_SNA, ... |
| VCLEFT_rearLatchStatus | `4\|4@1+` | 1 | 0 | 0 to 8 |  | 5 LATCH_AJAR, 2 LATCH_CLOSED, 3 LATCH_CLOSING, 7 LATCH_DEFAULT, 8 LATCH_FAULT, 1 LATCH_OPENED, 4 LATCH_OPENING, 0 LATCH_SNA, ... |
| VCLEFT_frontLatchSwitch | `8\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_rearLatchSwitch | `9\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_frontHandlePulled | `10\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_rearHandlePulled | `11\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_frontRelActuatorSwitch | `12\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_rearRelActuatorSwitch | `13\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_frontHandlePWM | `16\|7@1+` | 1 | 0 | 0 to 100 | % |  |
| VCLEFT_rearHandlePWM | `24\|7@1+` | 1 | 0 | 0 to 100 | % |  |
| VCLEFT_frontIntSwitchPressed | `31\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_rearIntSwitchPressed | `32\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_mirrorTiltXPosition | `33\|8@1+` | 0.02 | 0 | 0 to 5 | V |  |
| VCLEFT_mirrorTiltYPosition | `41\|8@1+` | 0.02 | 0 | 0 to 5 | V |  |
| VCLEFT_mirrorState | `49\|3@1+` | 1 | 0 | 0 to 4 |  | 3 MIRROR_STATE_FOLD_UNFOLD, 0 MIRROR_STATE_IDLE, 4 MIRROR_STATE_RECALL, 1 MIRROR_STATE_TILT_X, 2 MIRROR_STATE_TILT_Y |
| VCLEFT_mirrorFoldState | `52\|3@1+` | 1 | 0 | 0 to 4 |  | 1 MIRROR_FOLD_STATE_FOLDED, 3 MIRROR_FOLD_STATE_FOLDING, 2 MIRROR_FOLD_STATE_UNFOLDED, 4 MIRROR_FOLD_STATE_UNFOLDING, 0 MIRROR_FOLD_STATE_UNKNOWN |
| VCLEFT_mirrorRecallState | `55\|3@1+` | 1 | 0 | 0 to 5 |  | 0 MIRROR_RECALL_STATE_INIT, 1 MIRROR_RECALL_STATE_RECALLING_AXIS_1, 2 MIRROR_RECALL_STATE_RECALLING_AXIS_2, 3 MIRROR_RECALL_STATE_RECALLING_COMPLETE, 4 MIRROR_RECALL_STATE_RECALLING_FAILED, 5 MIRROR_RECALL_STATE_RECALLING_STOPPED |
| VCLEFT_mirrorHeatState | `58\|3@1+` | 1 | 0 | 0 to 4 |  | 4 HEATER_STATE_FAULT, 2 HEATER_STATE_OFF, 3 HEATER_STATE_OFF_UNAVAILABLE, 1 HEATER_STATE_ON, 0 HEATER_STATE_SNA |
| VCLEFT_mirrorDipped | `61\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_frontHandlePulledPersist | `62\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x103 (259) ID103VCRIGHT_doorStatus

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>21 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCRIGHT_frontLatchStatus | `0\|4@1+` | 1 | 0 | 0 to 8 |  | 5 LATCH_AJAR, 2 LATCH_CLOSED, 3 LATCH_CLOSING, 7 LATCH_DEFAULT, 8 LATCH_FAULT, 1 LATCH_OPENED, 4 LATCH_OPENING, 0 LATCH_SNA, ... |
| VCRIGHT_rearLatchStatus | `4\|4@1+` | 1 | 0 | 0 to 8 |  | 5 LATCH_AJAR, 2 LATCH_CLOSED, 3 LATCH_CLOSING, 7 LATCH_DEFAULT, 8 LATCH_FAULT, 1 LATCH_OPENED, 4 LATCH_OPENING, 0 LATCH_SNA, ... |
| VCRIGHT_frontLatchSwitch | `8\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_rearLatchSwitch | `9\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_frontHandlePulled | `10\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_rearHandlePulled | `11\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_frontRelActuatorSwitch | `12\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_rearRelActuatorSwitch | `13\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_frontHandlePWM | `14\|7@1+` | 1 | 0 | 0 to 100 | % |  |
| VCRIGHT_rearHandlePWM | `21\|7@1+` | 1 | 0 | 0 to 100 | % |  |
| VCRIGHT_reservedForBackCompat | `28\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| VCRIGHT_frontHandlePulledPersist | `30\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_frontIntSwitchPressed | `31\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_rearIntSwitchPressed | `32\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_mirrorTiltXPosition | `33\|8@1+` | 0.02 | 0 | 0 to 5 | V |  |
| VCRIGHT_mirrorTiltYPosition | `41\|8@1+` | 0.02 | 0 | 0 to 5 | V |  |
| VCRIGHT_mirrorState | `49\|3@1+` | 1 | 0 | 0 to 4 |  | 3 MIRROR_STATE_FOLD_UNFOLD, 0 MIRROR_STATE_IDLE, 4 MIRROR_STATE_RECALL, 1 MIRROR_STATE_TILT_X, 2 MIRROR_STATE_TILT_Y |
| VCRIGHT_mirrorFoldState | `52\|3@1+` | 1 | 0 | 0 to 4 |  | 1 MIRROR_FOLD_STATE_FOLDED, 3 MIRROR_FOLD_STATE_FOLDING, 2 MIRROR_FOLD_STATE_UNFOLDED, 4 MIRROR_FOLD_STATE_UNFOLDING, 0 MIRROR_FOLD_STATE_UNKNOWN |
| VCRIGHT_trunkLatchStatus | `56\|4@1+` | 1 | 0 | 0 to 8 |  | 5 LATCH_AJAR, 2 LATCH_CLOSED, 3 LATCH_CLOSING, 7 LATCH_DEFAULT, 8 LATCH_FAULT, 1 LATCH_OPENED, 4 LATCH_OPENING, 0 LATCH_SNA, ... |
| VCRIGHT_mirrorRecallState | `60\|3@1+` | 1 | 0 | 0 to 5 |  | 0 MIRROR_RECALL_STATE_INIT, 1 MIRROR_RECALL_STATE_RECALLING_AXIS_1, 2 MIRROR_RECALL_STATE_RECALLING_AXIS_2, 3 MIRROR_RECALL_STATE_RECALLING_COMPLETE, 4 MIRROR_RECALL_STATE_RECALLING_FAILED, 5 MIRROR_RECALL_STATE_RECALLING_STOPPED |
| VCRIGHT_mirrorDipped | `63\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x113 (275) ID113GTW_bmpDebug

3 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>10 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| GTW_bmpState | `7\|8@0+` | 1 | 0 | 0 to 255 |  | 2 BMP_STATE_ASLEEP, 3 BMP_STATE_MIA, 0 BMP_STATE_OFF, 1 BMP_STATE_ON, 5 BMP_STATE_POWER_CYCLE, 4 BMP_STATE_RESET, 255 DUMMY |
| GTW_BMP_AWAKE_PIN | `8\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| GTW_BMP_PGOOD_PIN | `9\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| GTW_BMP_PERIPH_nRST_3V3_PIN | `10\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| GTW_BMP_GTW_PMIC_THERMTRIP | `11\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| GTW_BMP_GTW_SOC_PWROK | `12\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| GTW_BMP_GTW_PMIC_ERROR | `13\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| GTW_BMP_GTW_nSUSPWR | `14\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| GTW_BMP_PMIC_PWR_ON | `15\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| GTW_BMP_GTW_PMIC_ON | `16\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x119 (281) ID119VCSEC_windowRequests

2 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>7 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCSEC_windowRequestLF | `0\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCSEC_windowRequestLR | `1\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCSEC_windowRequestRF | `2\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCSEC_windowRequestRR | `3\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCSEC_windowRequestType | `4\|2@1+` | 1 | 0 | 0 to 3 |  | 3 WINDOW_REQUEST_GOTO_CLOSED, 2 WINDOW_REQUEST_GOTO_CRACKED, 1 WINDOW_REQUEST_GOTO_PERCENT, 0 WINDOW_REQUEST_IDLE |
| VCSEC_windowRequestPercent | `8\|7@1+` | 1 | 0 | 0 to 127 |  | 127 SNA |
| VCSEC_hvacRunScreenProtectOnly | `15\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x122 (290) ID122VCLEFT_doorStatus2

6 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>12 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCLEFT_frontLatchRelDuty | `0\|8@1+` | 1 | 0 | 0 to 255 | % |  |
| VCLEFT_rearLatchRelDuty | `8\|8@1+` | 1 | 0 | 0 to 255 | % |  |
| VCLEFT_vehicleInMotion | `16\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_frontDoorState | `17\|3@1+` | 1 | 0 | 0 to 4 |  | 1 DOOR_STATE_CLOSED, 4 DOOR_STATE_OPEN_OR_AJAR, 3 DOOR_STATE_RELEASING_LATCH, 0 DOOR_STATE_UNKNOWN, 2 DOOR_STATE_WAIT_FOR_SHORT_DROP |
| VCLEFT_rearDoorState | `20\|3@1+` | 1 | 0 | 0 to 4 |  | 1 DOOR_STATE_CLOSED, 4 DOOR_STATE_OPEN_OR_AJAR, 3 DOOR_STATE_RELEASING_LATCH, 0 DOOR_STATE_UNKNOWN, 2 DOOR_STATE_WAIT_FOR_SHORT_DROP |
| VCLEFT_frontHandleRawStatus | `24\|3@1+` | 1 | 0 | 0 to 5 |  | 3 EXTERIOR_HANDLE_STATUS_ACTIVE, 4 EXTERIOR_HANDLE_STATUS_DISCONNECTED, 5 EXTERIOR_HANDLE_STATUS_FAULT, 1 EXTERIOR_HANDLE_STATUS_INDETERMINATE, 2 EXTERIOR_HANDLE_STATUS_NOT_ACTIVE, 0 EXTERIOR_HANDLE_STATUS_SNA |
| VCLEFT_rearHandleRawStatus | `27\|3@1+` | 1 | 0 | 0 to 5 |  | 3 EXTERIOR_HANDLE_STATUS_ACTIVE, 4 EXTERIOR_HANDLE_STATUS_DISCONNECTED, 5 EXTERIOR_HANDLE_STATUS_FAULT, 1 EXTERIOR_HANDLE_STATUS_INDETERMINATE, 2 EXTERIOR_HANDLE_STATUS_NOT_ACTIVE, 0 EXTERIOR_HANDLE_STATUS_SNA |
| VCLEFT_frontHandleDebounceStatus | `32\|3@1+` | 1 | 0 | 0 to 5 |  | 3 EXTERIOR_HANDLE_STATUS_ACTIVE, 4 EXTERIOR_HANDLE_STATUS_DISCONNECTED, 5 EXTERIOR_HANDLE_STATUS_FAULT, 1 EXTERIOR_HANDLE_STATUS_INDETERMINATE, 2 EXTERIOR_HANDLE_STATUS_NOT_ACTIVE, 0 EXTERIOR_HANDLE_STATUS_SNA |
| VCLEFT_rearHandleDebounceStatus | `35\|3@1+` | 1 | 0 | 0 to 5 |  | 3 EXTERIOR_HANDLE_STATUS_ACTIVE, 4 EXTERIOR_HANDLE_STATUS_DISCONNECTED, 5 EXTERIOR_HANDLE_STATUS_FAULT, 1 EXTERIOR_HANDLE_STATUS_INDETERMINATE, 2 EXTERIOR_HANDLE_STATUS_NOT_ACTIVE, 0 EXTERIOR_HANDLE_STATUS_SNA |
| VCLEFT_frontHandle5vEnable | `38\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_rearHandle5vEnable | `39\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_mirrorFoldMaxCurrent | `40\|7@1-` | 0.046 | 0 | -2.944 to 2.898 | A |  |

</details>

### 0x142 (322) ID142VCLEFT_liftgateStatus

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>13 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCLEFT_liftgateStatusIndex | `0\|2@1+` | 1 | 0 | 0 to 2 |  | selects which signals the frame carries; 0 LIFTGATE_STATUS_INDEX_0, 1 LIFTGATE_STATUS_INDEX_1, 2 LIFTGATE_STATUS_INDEX_INVALID |
| VCLEFT_liftgateState | `3\|4@1+` | 1 | 0 | 0 to 12 |  | only when VCLEFT_liftgateStatusIndex = 0; 2 PLG_STATE_BACKOFF, 5 PLG_STATE_CLOSED, 4 PLG_STATE_CLOSING, 11 PLG_STATE_END_OF_TRAVEL, 0 PLG_STATE_INIT, 7 PLG_STATE_LATCH_CLOSING, 12 PLG_STATE_LATCH_ENTRY, 10 PLG_STATE_LATCH_EXIT, ... |
| VCLEFT_liftgateStrutDutyCycle | `3\|8@1-` | 1 | 0 | -100 to 100 | % | only when VCLEFT_liftgateStatusIndex = 1 |
| VCLEFT_liftgateRequestSource | `7\|3@1+` | 1 | 0 | 0 to 7 |  | only when VCLEFT_liftgateStatusIndex = 0; 5 PLG_REQUEST_SOURCE_CLOSE_ALL, 2 PLG_REQUEST_SOURCE_EXTERIOR, 4 PLG_REQUEST_SOURCE_KEY_TRUNK_BUTTON, 6 PLG_REQUEST_SOURCE_MCU_CLOSE, 1 PLG_REQUEST_SOURCE_MCU_SWITCH, 0 PLG_REQUEST_SOURCE_NONE, 3 PLG_REQUEST_SOURCE_SHUTFACE, 7 PLG_REQUEST_SOURCE_UDS |
| VCLEFT_liftgateStoppingCondition | `10\|4@1+` | 1 | 0 | 0 to 11 |  | only when VCLEFT_liftgateStatusIndex = 0; 11 PLG_STOPPING_CONDITION_COUNT, 10 PLG_STOPPING_CONDITION_LATCH_FAULT, 3 PLG_STOPPING_CONDITION_LOW_12V, 0 PLG_STOPPING_CONDITION_NONE, 6 PLG_STOPPING_CONDITION_OBSTACLE_CURRENT, 2 PLG_STOPPING_CONDITION_OBSTACLE_STALL, 7 PLG_STOPPING_CONDITION_OBSTACLE_TRAJ_POS, 8 PLG_STOPPING_CONDITION_OBSTACLE_TRAJ_VEL, ... |
| VCLEFT_liftgateStrutCurrent | `11\|10@1-` | 0.1 | 0 | -30 to 30 | A | only when VCLEFT_liftgateStatusIndex = 1 |
| VCLEFT_liftgateMvmntNotAllowedCo | `14\|3@1+` | 1 | 0 | 0 to 5 |  | only when VCLEFT_liftgateStatusIndex = 0; 4 PLG_MVMT_NOT_ALLOWED_EXTERIOR_PRESS_AT_MAX_OPEN, 5 PLG_MVMT_NOT_ALLOWED_LOCKED, 1 PLG_MVMT_NOT_ALLOWED_LOW_12V, 0 PLG_MVMT_NOT_ALLOWED_NONE, 3 PLG_MVMT_NOT_ALLOWED_UNCALIBRATED, 2 PLG_MVMT_NOT_ALLOWED_VEHICLE_AT_SPEED |
| VCLEFT_liftgatePositionCalibrate | `17\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_liftgateStatusIndex = 0 |
| VCLEFT_liftgateUIChimeRequest | `18\|3@1+` | 1 | 0 | 0 to 4 |  | only when VCLEFT_liftgateStatusIndex = 0; 0 LIFTGATE_CHIME_REQUEST_NONE, 4 LIFTGATE_CHIME_REQUEST_ONE_LONG, 1 LIFTGATE_CHIME_REQUEST_ONE_SHORT, 3 LIFTGATE_CHIME_REQUEST_THREE_SHORT, 2 LIFTGATE_CHIME_REQUEST_TWO_SHORT |
| VCLEFT_liftgatePhysicalChimeRequ | `21\|3@1+` | 1 | 0 | 0 to 4 |  | only when VCLEFT_liftgateStatusIndex = 0; 0 LIFTGATE_CHIME_REQUEST_NONE, 4 LIFTGATE_CHIME_REQUEST_ONE_LONG, 1 LIFTGATE_CHIME_REQUEST_ONE_SHORT, 3 LIFTGATE_CHIME_REQUEST_THREE_SHORT, 2 LIFTGATE_CHIME_REQUEST_TWO_SHORT |
| VCLEFT_liftgatePosition | `21\|7@1-` | 1 | 46 | -5 to 95 | deg | only when VCLEFT_liftgateStatusIndex = 1 |
| VCLEFT_liftgateSpeed | `28\|10@1-` | 0.1 | 0 | -30 to 30 | deg/s | only when VCLEFT_liftgateStatusIndex = 1 |
| VCLEFT_liftgateLatchRequest | `61\|3@1+` | 1 | 0 | 0 to 4 |  | only when VCLEFT_liftgateStatusIndex = 0; 1 LATCH_REQUEST_CINCH, 3 LATCH_REQUEST_FORCE_RELEASE, 0 LATCH_REQUEST_NONE, 2 LATCH_REQUEST_RELEASE, 4 LATCH_REQUEST_RESET |

</details>

### 0x219 (537) ID219VCSEC_TPMSData

5 bytes, send rate not in the file, sender in the file: ChassisBus.

<details><summary>17 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCSEC_TPMSDataIndex | `0\|2@1+` | 1 | 0 | 0 to 3 |  | selects which signals the frame carries; 0 TPMS_DATA_SENSOR_0, 1 TPMS_DATA_SENSOR_1, 2 TPMS_DATA_SENSOR_2, 3 TPMS_DATA_SENSOR_3 |
| VCSEC_TPMSPressure0 | `8\|8@1+` | 0.025 | 0 | 0 to 6.35 | bar | only when VCSEC_TPMSDataIndex = 0; 255 SNA |
| VCSEC_TPMSPressure1 | `8\|8@1+` | 0.025 | 0 | 0 to 6.35 | bar | only when VCSEC_TPMSDataIndex = 1; 255 SNA |
| VCSEC_TPMSPressure2 | `8\|8@1+` | 0.025 | 0 | 0 to 6.35 | bar | only when VCSEC_TPMSDataIndex = 2; 255 SNA |
| VCSEC_TPMSPressure3 | `8\|8@1+` | 0.025 | 0 | 0 to 6.35 | bar | only when VCSEC_TPMSDataIndex = 3; 255 SNA |
| VCSEC_TPMSTemperature0 | `16\|8@1+` | 1 | -40 | -40 to 214 | C | only when VCSEC_TPMSDataIndex = 0; 255 SNA |
| VCSEC_TPMSTemperature1 | `16\|8@1+` | 1 | -40 | -40 to 214 | C | only when VCSEC_TPMSDataIndex = 1; 255 SNA |
| VCSEC_TPMSTemperature2 | `16\|8@1+` | 1 | -40 | -40 to 214 | C | only when VCSEC_TPMSDataIndex = 2; 255 SNA |
| VCSEC_TPMSTemperature3 | `16\|8@1+` | 1 | -40 | -40 to 214 | C | only when VCSEC_TPMSDataIndex = 3; 255 SNA |
| VCSEC_TPMSBatVoltage0 | `24\|8@1+` | 0.01 | 1.5 | 1.5 to 4.04 | V | only when VCSEC_TPMSDataIndex = 0; 255 SNA |
| VCSEC_TPMSBatVoltage1 | `24\|8@1+` | 0.01 | 1.5 | 1.5 to 4.04 | V | only when VCSEC_TPMSDataIndex = 1; 255 SNA |
| VCSEC_TPMSBatVoltage2 | `24\|8@1+` | 0.01 | 1.5 | 1.5 to 4.04 | V | only when VCSEC_TPMSDataIndex = 2; 255 SNA |
| VCSEC_TPMSBatVoltage3 | `24\|8@1+` | 0.01 | 1.5 | 1.5 to 4.04 | V | only when VCSEC_TPMSDataIndex = 3; 255 SNA |
| VCSEC_TPMSLocation0 | `32\|3@1+` | 1 | 0 | 0 to 4 |  | only when VCSEC_TPMSDataIndex = 0; 0 LOCATION_FL, 1 LOCATION_FR, 2 LOCATION_RL, 3 LOCATION_RR, 4 LOCATION_UNKNOWN |
| VCSEC_TPMSLocation1 | `32\|3@1+` | 1 | 0 | 0 to 4 |  | only when VCSEC_TPMSDataIndex = 1; 0 LOCATION_FL, 1 LOCATION_FR, 2 LOCATION_RL, 3 LOCATION_RR, 4 LOCATION_UNKNOWN |
| VCSEC_TPMSLocation2 | `32\|3@1+` | 1 | 0 | 0 to 4 |  | only when VCSEC_TPMSDataIndex = 2; 0 LOCATION_FL, 1 LOCATION_FR, 2 LOCATION_RL, 3 LOCATION_RR, 4 LOCATION_UNKNOWN |
| VCSEC_TPMSLocation3 | `32\|3@1+` | 1 | 0 | 0 to 4 |  | only when VCSEC_TPMSDataIndex = 3; 0 LOCATION_FL, 1 LOCATION_FR, 2 LOCATION_RL, 3 LOCATION_RR, 4 LOCATION_UNKNOWN |

</details>

### 0x42A (1066) ID42AVCSEC_TPMSConnectionData

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>16 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCSEC_TPMSSensorState0 | `0\|3@1+` | 1 | 0 | 0 to 4 |  | 3 SENSOR_CONNECTED, 4 SENSOR_DISCONNECTING, 0 SENSOR_NOT_PAIRED, 1 SENSOR_WAIT_FOR_ADV, 2 SENSOR_WAIT_FOR_CONN |
| VCSEC_TPMSRSSI0 | `3\|8@1-` | 1 | 0 | -127 to 0 | dBm |  |
| VCSEC_TPMSConnectionTypeCurrent0 | `11\|2@1+` | 1 | 0 | 0 to 2 |  | 0 CONNECTIONTYPE_FAST, 1 CONNECTIONTYPE_SLOW, 2 CONNECTIONTYPE_UNKNOWN |
| VCSEC_TPMSConnectionTypeDesired0 | `13\|2@1+` | 1 | 0 | 0 to 2 |  | 0 CONNECTIONTYPE_FAST, 1 CONNECTIONTYPE_SLOW, 2 CONNECTIONTYPE_UNKNOWN |
| VCSEC_TPMSSensorState1 | `15\|3@1+` | 1 | 0 | 0 to 4 |  | 3 SENSOR_CONNECTED, 4 SENSOR_DISCONNECTING, 0 SENSOR_NOT_PAIRED, 1 SENSOR_WAIT_FOR_ADV, 2 SENSOR_WAIT_FOR_CONN |
| VCSEC_TPMSRSSI1 | `18\|8@1-` | 1 | 0 | -127 to 0 | dBm |  |
| VCSEC_TPMSConnectionTypeCurrent1 | `26\|2@1+` | 1 | 0 | 0 to 2 |  | 0 CONNECTIONTYPE_FAST, 1 CONNECTIONTYPE_SLOW, 2 CONNECTIONTYPE_UNKNOWN |
| VCSEC_TPMSConnectionTypeDesired1 | `28\|2@1+` | 1 | 0 | 0 to 2 |  | 0 CONNECTIONTYPE_FAST, 1 CONNECTIONTYPE_SLOW, 2 CONNECTIONTYPE_UNKNOWN |
| VCSEC_TPMSSensorState2 | `30\|3@1+` | 1 | 0 | 0 to 4 |  | 3 SENSOR_CONNECTED, 4 SENSOR_DISCONNECTING, 0 SENSOR_NOT_PAIRED, 1 SENSOR_WAIT_FOR_ADV, 2 SENSOR_WAIT_FOR_CONN |
| VCSEC_TPMSRSSI2 | `33\|8@1-` | 1 | 0 | -127 to 0 | dBm |  |
| VCSEC_TPMSConnectionTypeCurrent2 | `41\|2@1+` | 1 | 0 | 0 to 2 |  | 0 CONNECTIONTYPE_FAST, 1 CONNECTIONTYPE_SLOW, 2 CONNECTIONTYPE_UNKNOWN |
| VCSEC_TPMSConnectionTypeDesired2 | `43\|2@1+` | 1 | 0 | 0 to 2 |  | 0 CONNECTIONTYPE_FAST, 1 CONNECTIONTYPE_SLOW, 2 CONNECTIONTYPE_UNKNOWN |
| VCSEC_TPMSSensorState3 | `45\|3@1+` | 1 | 0 | 0 to 4 |  | 3 SENSOR_CONNECTED, 4 SENSOR_DISCONNECTING, 0 SENSOR_NOT_PAIRED, 1 SENSOR_WAIT_FOR_ADV, 2 SENSOR_WAIT_FOR_CONN |
| VCSEC_TPMSRSSI3 | `48\|8@1-` | 1 | 0 | -127 to 0 | dBm |  |
| VCSEC_TPMSConnectionTypeCurrent3 | `56\|2@1+` | 1 | 0 | 0 to 2 |  | 0 CONNECTIONTYPE_FAST, 1 CONNECTIONTYPE_SLOW, 2 CONNECTIONTYPE_UNKNOWN |
| VCSEC_TPMSConnectionTypeDesired3 | `58\|2@1+` | 1 | 0 | 0 to 2 |  | 0 CONNECTIONTYPE_FAST, 1 CONNECTIONTYPE_SLOW, 2 CONNECTIONTYPE_UNKNOWN |

</details>

### 0x3A1 (929) ID3A1VCFRONT_vehicleStatus

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>25 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCFRONT_bmsHvChargeEnable | `0\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_preconditionRequest | `1\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_APGlassHeaterState | `2\|3@1+` | 1 | 0 | 0 to 4 |  | 4 HEATER_STATE_FAULT, 2 HEATER_STATE_OFF, 3 HEATER_STATE_OFF_UNAVAILABLE, 1 HEATER_STATE_ON, 0 HEATER_STATE_SNA |
| VCFRONT_thermalSystemType | `5\|1@1+` | 1 | 0 | 0 to 1 |  | 1 HEAT_PUMP_THERMAL_SYSTEM, 0 LEGACY_THERMAL_SYSTEM |
| VCFRONT_standbySupplySupported | `6\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_driverPresent | `7\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_passengerPresent | `8\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_accPlusAvailable | `9\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_diPowerOnState | `10\|3@1+` | 1 | 0 | 0 to 4 |  | 0 DI_POWERED_OFF, 3 DI_POWERED_ON_FOR_DRIVE, 2 DI_POWERED_ON_FOR_STATIONARY_HEAT, 1 DI_POWERED_ON_FOR_SUMMON, 4 DI_POWER_GOING_DOWN |
| VCFRONT_driverIsLeavingAnySpeed | `13\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_12vStatusForDrive | `14\|2@1+` | 1 | 0 | 0 to 2 |  | 2 EXIT_DRIVE_REQUESTED_12V, 0 NOT_READY_FOR_DRIVE_12V, 1 READY_FOR_DRIVE_12V |
| VCFRONT_pcs12vVoltageTarget | `16\|11@1+` | 0.01 | 0 | 0 to 16 | V |  |
| VCFRONT_batterySupportRequest | `27\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_driverIsLeaving | `28\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_ota12VSupportRequest | `29\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_driverBuckleStatus | `30\|1@1+` | 1 | 0 | 0 to 1 |  | 1 BUCKLED, 0 UNBUCKLED |
| VCFRONT_driverDoorStatus | `31\|1@1+` | 1 | 0 | 0 to 1 |  | 1 DOOR_CLOSED, 0 DOOR_OPEN |
| VCFRONT_driverUnbuckled | `32\|2@1+` | 1 | 0 | 0 to 2 |  | 0 CHIME_NONE, 1 CHIME_OCCUPIED_AND_UNBUCKLED, 2 CHIME_SNA |
| VCFRONT_passengerUnbuckled | `34\|2@1+` | 1 | 0 | 0 to 2 |  | 0 CHIME_NONE, 1 CHIME_OCCUPIED_AND_UNBUCKLED, 2 CHIME_SNA |
| VCFRONT_2RowLeftUnbuckled | `36\|2@1+` | 1 | 0 | 0 to 2 |  | 0 CHIME_NONE, 1 CHIME_OCCUPIED_AND_UNBUCKLED, 2 CHIME_SNA |
| VCFRONT_2RowCenterUnbuckled | `38\|2@1+` | 1 | 0 | 0 to 2 |  | 0 CHIME_NONE, 1 CHIME_OCCUPIED_AND_UNBUCKLED, 2 CHIME_SNA |
| VCFRONT_2RowRightUnbuckled | `40\|2@1+` | 1 | 0 | 0 to 2 |  | 0 CHIME_NONE, 1 CHIME_OCCUPIED_AND_UNBUCKLED, 2 CHIME_SNA |
| VCFRONT_pcsEFuseVoltage | `42\|10@1+` | 0.1 | 0 | 0 to 102.2 | V | 1023 SNA |
| VCFRONT_vehicleStatusCounter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| VCFRONT_vehicleStatusChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x3E2 (994) ID3E2VCLEFT_lightStatus

7 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>23 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCLEFT_brakeLightStatus | `0\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCLEFT_tailLightStatus | `2\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCLEFT_turnSignalStatus | `4\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCLEFT_FLMapLightStatus | `6\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCLEFT_FRMapLightStatus | `8\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCLEFT_RLMapLightStatus | `10\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCLEFT_RRMapLightStatus | `12\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCLEFT_FLMapLightSwitchPressed | `14\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_FRMapLightSwitchPressed | `15\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_RLMapLightSwitchPressed | `16\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_RRMapLightSwitchPressed | `17\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_leftTurnTrailerLightStatu | `18\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCLEFT_rightTrnTrailerLightStatu | `20\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCLEFT_brakeTrailerLightStatus | `22\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCLEFT_tailTrailerLightStatus | `24\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCLEFT_fogTrailerLightStatus | `26\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCLEFT_frontRideHeight | `28\|8@1-` | 1 | 0 | -127 to 127 | mm | 128 SNA |
| VCLEFT_rearRideHeight | `36\|8@1-` | 1 | 0 | -127 to 127 | mm | 128 SNA |
| VCLEFT_dynamicBrakeLightStatus | `44\|2@1+` | 1 | 0 | 0 to 2 |  | 2 DYNAMIC_BRAKE_LIGHT_ACTIVE_HIGH, 1 DYNAMIC_BRAKE_LIGHT_ACTIVE_LOW, 0 DYNAMIC_BRAKE_LIGHT_OFF |
| VCLEFT_trailerDetected | `46\|2@1+` | 1 | 0 | 0 to 3 |  | 2 TRAILER_LIGHT_DETECTION_DETECTED, 1 TRAILER_LIGHT_DETECTION_FAULT, 3 TRAILER_LIGHT_DETECTION_NOT_DETECTED, 0 TRAILER_LIGHT_DETECTION_SNA |
| VCLEFT_rideHeightSensorFault | `48\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_reverseTrailerLightStatus | `49\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCLEFT_tailLightOutageStatus | `51\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x3F5 (1013) ID3F5VCFRONT_lighting

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>28 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCFRONT_indicatorLeftRequest | `0\|2@1+` | 1 | 0 | 0 to 2 |  | 2 TURN_SIGNAL_ACTIVE_HIGH, 1 TURN_SIGNAL_ACTIVE_LOW, 0 TURN_SIGNAL_OFF |
| VCFRONT_indicatorRightRequest | `2\|2@1+` | 1 | 0 | 0 to 2 |  | 2 TURN_SIGNAL_ACTIVE_HIGH, 1 TURN_SIGNAL_ACTIVE_LOW, 0 TURN_SIGNAL_OFF |
| VCFRONT_hazardLightRequest | `4\|4@1+` | 1 | 0 | 0 to 8 |  | 1 HAZARD_REQUEST_BUTTON, 6 HAZARD_REQUEST_CAR_ALARM, 5 HAZARD_REQUEST_CRASH, 7 HAZARD_REQUEST_DAS, 2 HAZARD_REQUEST_LOCK, 4 HAZARD_REQUEST_MISLOCK, 0 HAZARD_REQUEST_NONE, 8 HAZARD_REQUEST_UDS, ... |
| VCFRONT_ambientLightingBrightnes | `8\|8@1+` | 0.5 | 0 | 0 to 127 | % | 255 SNA |
| VCFRONT_switchLightingBrightness | `16\|8@1+` | 0.5 | 0 | 0 to 127 | % | 255 SNA |
| VCFRONT_courtesyLightingRequest | `24\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_approachLightingRequest | `25\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_seeYouHomeLightingReq | `26\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_hazardSwitchBacklight | `27\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_lowBeamLeftStatus | `28\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_lowBeamRightStatus | `30\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_highBeamLeftStatus | `32\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_highBeamRightStatus | `34\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_DRLLeftStatus | `36\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_DRLRightStatus | `38\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_fogLeftStatus | `40\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_fogRightStatus | `42\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_sideMarkersStatus | `44\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_sideRepeaterLeftStatus | `46\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_sideRepeaterRightStatus | `48\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_turnSignalLeftStatus | `50\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_turnSignalRightStatus | `52\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_parkLeftStatus | `54\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_parkRightStatus | `56\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_highBeamSwitchActive | `58\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_simLatchingStalk | `59\|2@1+` | 1 | 0 | 0 to 3 |  | 0 SIMULATED_LATCHING_STALK_IDLE, 1 SIMULATED_LATCHING_STALK_LEFT, 2 SIMULATED_LATCHING_STALK_RIGHT, 3 SIMULATED_LATCHING_STALK_SNA |
| VCFRONT_lowBeamsOnForDRL | `61\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_lowBeamsCalibrated | `62\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x3C3 (963) ID3C3VCRIGHT_switchStatus

7 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>39 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCRIGHT_frontSeatTrackBack | `0\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCRIGHT_frontSeatTrackForward | `2\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCRIGHT_frontSeatTiltDown | `4\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCRIGHT_frontSeatTiltUp | `6\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCRIGHT_frontSeatLiftDown | `8\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCRIGHT_frontSeatLiftUp | `10\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCRIGHT_frontSeatBackrestBack | `12\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCRIGHT_frontSeatBackrestForward | `14\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCRIGHT_frontSeatLumbarDown | `16\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCRIGHT_frontSeatLumbarUp | `18\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCRIGHT_frontSeatLumbarIn | `20\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCRIGHT_frontSeatLumbarOut | `22\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCRIGHT_btnWindowUpRF | `24\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowAutoUpRF | `25\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowDownRF | `26\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowAutoDownRF | `27\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowUpRR | `28\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowAutoUpRR | `29\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowDownRR | `30\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowAutoDownRR | `31\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowSwPackUpLF | `32\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowSwPackAutoUpLF | `33\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowSwPackDownLF | `34\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowSwPackAutoDwnLF | `35\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowSwPackUpLR | `36\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowSwPackAutoUpLR | `37\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowSwPackDownLR | `38\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowSwPackAutoDwnLR | `39\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_frontBuckleSwitch | `40\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCRIGHT_frontOccupancySwitch | `42\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCRIGHT_rearCenterBuckleSwitch | `44\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCRIGHT_rearRightBuckleSwitch | `46\|2@1+` | 1 | 0 | 0 to 3 |  | 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCRIGHT_trunkExtReleasePressed | `48\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowSwPackUpRR | `49\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowSwPackAutoUpRR | `50\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowSwPackDownRR | `51\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_btnWindowSwPackAutoDwnRR | `52\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_liftgateShutfaceSwitchPr | `53\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_2RowSeatReclineSwitch | `54\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x3E3 (995) ID3E3VCRIGHT_lightStatus

2 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCRIGHT_brakeLightStatus | `0\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCRIGHT_tailLightStatus | `2\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCRIGHT_turnSignalStatus | `4\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCRIGHT_reverseLightStatus | `6\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCRIGHT_rearFogLightStatus | `8\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCRIGHT_interiorTrunkLightStatus | `10\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |

</details>

### 0x743 (1859) ID743VCRIGHT_recallStatus

1 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>3 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCRIGHT_systemRecallStatus | `0\|2@1+` | 1 | 0 | 0 to 3 |  | 2 RECALL_COMPLETE, 3 RECALL_INTERRUPTED, 1 RECALL_IN_PROGRESS, 0 RECALL_SNA |
| VCRIGHT_seatRecallStatus | `2\|2@1+` | 1 | 0 | 0 to 3 |  | 2 RECALL_COMPLETE, 3 RECALL_INTERRUPTED, 1 RECALL_IN_PROGRESS, 0 RECALL_SNA |
| VCRIGHT_mirrorRecallStatus | `4\|2@1+` | 1 | 0 | 0 to 3 |  | 2 RECALL_COMPLETE, 3 RECALL_INTERRUPTED, 1 RECALL_IN_PROGRESS, 0 RECALL_SNA |

</details>

### 0x221 (545) ID221VCFRONT_LVPowerState

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>28 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCFRONT_LVPowerStateIndex | `0\|5@1+` | 1 | 0 | 0 to 1 |  | selects which signals the frame carries; 0 Mux0, 1 Mux1 |
| VCFRONT_cpLVRequest | `8\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 1; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_parkLVState | `8\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_epasLVState | `10\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 1; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_espLVState | `10\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_hvcLVRequest | `12\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 1; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_radcLVState | `12\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_hvacCompLVState | `14\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_tasLVState | `14\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 1; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_pcsLVState | `16\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 1; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_ptcLVRequest | `16\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_CMPDLVState | `18\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 1; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_sccmLVRequest | `18\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_tpmsLVRequest | `20\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_rcmLVRequest | `22\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_iBoosterLVState | `24\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_tunerLVRequest | `26\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_amplifierLVRequest | `28\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_das1HighCurrentLVState | `30\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_das2HighCurrentLVState | `32\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_dirLVRequest | `34\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_difLVState | `36\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_oilPumpFrontLVState | `38\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_oilPumpRearLVRequest | `40\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_ocsLVRequest | `42\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_vcleftHiCurrentLVState | `44\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_vcrightHiCurrentLVState | `46\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCFRONT_uiHiCurrentLVState | `48\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |

</details>

### 0x225 (549) ID225VCRIGHT_LVPowerState

3 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>12 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCRIGHT_ptcLVState | `0\|2@1+` | 1 | 0 | 0 to 3 |  | 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCRIGHT_ocsLVState | `2\|2@1+` | 1 | 0 | 0 to 3 |  | 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCRIGHT_amplifierLVState | `4\|2@1+` | 1 | 0 | 0 to 3 |  | 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCRIGHT_rearOilPumpLVState | `6\|2@1+` | 1 | 0 | 0 to 3 |  | 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCRIGHT_tunerLVState | `8\|2@1+` | 1 | 0 | 0 to 3 |  | 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCRIGHT_hvcLVState | `10\|2@1+` | 1 | 0 | 0 to 3 |  | 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCRIGHT_rcmLVState | `12\|2@1+` | 1 | 0 | 0 to 3 |  | 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCRIGHT_lumbarLVState | `14\|2@1+` | 1 | 0 | 0 to 3 |  | 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCRIGHT_cntctrPwrState | `17\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_eFuseLockoutStatus | `18\|2@1+` | 1 | 0 | 0 to 2 |  | 2 EFUSE_LOCKOUT_STATUS_ACTIVE, 0 EFUSE_LOCKOUT_STATUS_IDLE, 1 EFUSE_LOCKOUT_STATUS_PENDING |
| VCRIGHT_swEnStatus | `20\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_vehiclePowerStateDBG | `21\|2@1+` | 1 | 0 | 0 to 3 |  | 2 VEHICLE_POWER_STATE_ACCESSORY, 1 VEHICLE_POWER_STATE_CONDITIONING, 3 VEHICLE_POWER_STATE_DRIVE, 0 VEHICLE_POWER_STATE_OFF |

</details>

### 0x2F1 (753) ID2F1VCFRONT_eFuseDebugStatus

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>99 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCFRONT_eFuseDebugStatusIndex | `0\|5@1+` | 1 | 0 | 0 to 18 |  | selects which signals the frame carries; 8 VCF_DBG_STS_AUTOPILOT_1, 9 VCF_DBG_STS_AUTOPILOT_2, 4 VCF_DBG_STS_EPAS3P, 5 VCF_DBG_STS_EPAS3S, 6 VCF_DBG_STS_ESP_MOTOR, 7 VCF_DBG_STS_ESP_VALVE, 12 VCF_DBG_STS_HEADLAMPS, 3 VCF_DBG_STS_IBOOSTER, ... |
| VCFRONT_pump1AndFanState | `5\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 14 |
| VCFRONT_uiAudioState | `5\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 11 |
| VCFRONT_pump1AndFanCurrent | `6\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when VCFRONT_eFuseDebugStatusIndex = 14 |
| VCFRONT_uiAudioFault | `6\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 11 |
| VCFRONT_EPAS3PState | `8\|2@1+` | 1 | 0 | 0 to 2 |  | only when VCFRONT_eFuseDebugStatusIndex = 4; 2 EFUSE_STATE_LOCKED_OUT, 0 EFUSE_STATE_OFF, 1 EFUSE_STATE_ON |
| VCFRONT_EPAS3SState | `8\|2@1+` | 1 | 0 | 0 to 2 |  | only when VCFRONT_eFuseDebugStatusIndex = 5; 2 EFUSE_STATE_LOCKED_OUT, 0 EFUSE_STATE_OFF, 1 EFUSE_STATE_ON |
| VCFRONT_ESPMotorState | `8\|2@1+` | 1 | 0 | 0 to 2 |  | only when VCFRONT_eFuseDebugStatusIndex = 6; 2 EFUSE_STATE_LOCKED_OUT, 0 EFUSE_STATE_OFF, 1 EFUSE_STATE_ON |
| VCFRONT_ESPValveState | `8\|2@1+` | 1 | 0 | 0 to 2 |  | only when VCFRONT_eFuseDebugStatusIndex = 7; 2 EFUSE_STATE_LOCKED_OUT, 0 EFUSE_STATE_OFF, 1 EFUSE_STATE_ON |
| VCFRONT_PCSState | `8\|2@1+` | 1 | 0 | 0 to 2 |  | only when VCFRONT_eFuseDebugStatusIndex = 2; 2 EFUSE_STATE_LOCKED_OUT, 0 EFUSE_STATE_OFF, 1 EFUSE_STATE_ON |
| VCFRONT_autopilot1State | `8\|2@1+` | 1 | 0 | 0 to 2 |  | only when VCFRONT_eFuseDebugStatusIndex = 8; 2 EFUSE_STATE_LOCKED_OUT, 0 EFUSE_STATE_OFF, 1 EFUSE_STATE_ON |
| VCFRONT_autopilot2State | `8\|2@1+` | 1 | 0 | 0 to 2 |  | only when VCFRONT_eFuseDebugStatusIndex = 9; 2 EFUSE_STATE_LOCKED_OUT, 0 EFUSE_STATE_OFF, 1 EFUSE_STATE_ON |
| VCFRONT_chargedIBSAmpHours | `8\|16@1+` | 1 | 0 | 0 to 65535 | Ah | only when VCFRONT_eFuseDebugStatusIndex = 17 |
| VCFRONT_eFuseLockoutVoltage | `8\|12@1+` | 0.00544368 | 0 | 0 to 22.2919 | V | only when VCFRONT_eFuseDebugStatusIndex = 16 |
| VCFRONT_headlampLeftState | `8\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 12 |
| VCFRONT_iBoosterState | `8\|2@1+` | 1 | 0 | 0 to 2 |  | only when VCFRONT_eFuseDebugStatusIndex = 3; 2 EFUSE_STATE_LOCKED_OUT, 0 EFUSE_STATE_OFF, 1 EFUSE_STATE_ON |
| VCFRONT_leftControllerState | `8\|2@1+` | 1 | 0 | 0 to 2 |  | only when VCFRONT_eFuseDebugStatusIndex = 1; 2 EFUSE_STATE_LOCKED_OUT, 0 EFUSE_STATE_OFF, 1 EFUSE_STATE_ON |
| VCFRONT_railA_12v | `8\|12@1+` | 0.00544368 | 0 | 0 to 22.2919 | V | only when VCFRONT_eFuseDebugStatusIndex = 15 |
| VCFRONT_rightControllerState | `8\|2@1+` | 1 | 0 | 0 to 2 |  | only when VCFRONT_eFuseDebugStatusIndex = 0; 2 EFUSE_STATE_LOCKED_OUT, 0 EFUSE_STATE_OFF, 1 EFUSE_STATE_ON |
| VCFRONT_sleepBypassState | `8\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 10 |
| VCFRONT_uiAudioCurrent | `8\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when VCFRONT_eFuseDebugStatusIndex = 11 |
| VCFRONT_vbatFusedHighState | `8\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 13 |
| VCFRONT_headlampLeftFault | `9\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 12 |
| VCFRONT_sleepBypassFault | `9\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 10 |
| VCFRONT_vbatFusedHighFault | `9\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 13 |
| VCFRONT_EPAS3PFault | `10\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 4 |
| VCFRONT_EPAS3SFault | `10\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 5 |
| VCFRONT_ESPMotorFault | `10\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 6 |
| VCFRONT_ESPValveFault | `10\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 7 |
| VCFRONT_PCSFault | `10\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 2 |
| VCFRONT_autopilot1Fault | `10\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 8 |
| VCFRONT_autopilot2Fault | `10\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 9 |
| VCFRONT_headlampLeftCurrent | `10\|10@1+` | 0.1 | 0 | 0 to 102.3 | A | only when VCFRONT_eFuseDebugStatusIndex = 12 |
| VCFRONT_iBoosterFault | `10\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 3 |
| VCFRONT_leftControllerFault | `10\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 1 |
| VCFRONT_rightControllerFault | `10\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 0 |
| VCFRONT_sleepBypassVoltage | `10\|16@1+` | 0.1 | 0 | 0 to 6553.5 | V | only when VCFRONT_eFuseDebugStatusIndex = 10 |
| VCFRONT_vbatFusedSelfTestResult | `10\|4@1+` | 1 | 0 | 0 to 11 |  | only when VCFRONT_eFuseDebugStatusIndex = 13; 4 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_EFUSE_OUTPUT_SHORT, 8 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_ENABLE_HIGH_MALFUNCTION, 6 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_ENABLE_LOW_MALFUNCTION, 10 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_NOT_LATCHED, 7 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_POWER_FET_CHANNEL_OPEN, 5 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_POWER_FET_STUCK_ON, 3 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_RAILS_UNSTABLE, 9 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_TURN_OFF_PATH_TOO_SLOW, ... |
| VCFRONT_EPAS3PSelfTestResult | `11\|4@1+` | 1 | 0 | 0 to 11 |  | only when VCFRONT_eFuseDebugStatusIndex = 4; 4 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_EFUSE_OUTPUT_SHORT, 8 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_ENABLE_HIGH_MALFUNCTION, 6 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_ENABLE_LOW_MALFUNCTION, 10 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_NOT_LATCHED, 7 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_POWER_FET_CHANNEL_OPEN, 5 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_POWER_FET_STUCK_ON, 3 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_RAILS_UNSTABLE, 9 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_TURN_OFF_PATH_TOO_SLOW, ... |
| VCFRONT_EPAS3SSelfTestResult | `11\|4@1+` | 1 | 0 | 0 to 11 |  | only when VCFRONT_eFuseDebugStatusIndex = 5; 4 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_EFUSE_OUTPUT_SHORT, 8 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_ENABLE_HIGH_MALFUNCTION, 6 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_ENABLE_LOW_MALFUNCTION, 10 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_NOT_LATCHED, 7 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_POWER_FET_CHANNEL_OPEN, 5 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_POWER_FET_STUCK_ON, 3 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_RAILS_UNSTABLE, 9 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_TURN_OFF_PATH_TOO_SLOW, ... |
| VCFRONT_ESPMotorSelfTestResult | `11\|4@1+` | 1 | 0 | 0 to 11 |  | only when VCFRONT_eFuseDebugStatusIndex = 6; 4 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_EFUSE_OUTPUT_SHORT, 8 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_ENABLE_HIGH_MALFUNCTION, 6 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_ENABLE_LOW_MALFUNCTION, 10 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_NOT_LATCHED, 7 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_POWER_FET_CHANNEL_OPEN, 5 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_POWER_FET_STUCK_ON, 3 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_RAILS_UNSTABLE, 9 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_TURN_OFF_PATH_TOO_SLOW, ... |
| VCFRONT_autopilot1Temp | `11\|11@1+` | 0.125 | -40 | -40 to 150 | C | only when VCFRONT_eFuseDebugStatusIndex = 8 |
| VCFRONT_autopilot2Temp | `11\|11@1+` | 0.125 | -40 | -40 to 150 | C | only when VCFRONT_eFuseDebugStatusIndex = 9 |
| VCFRONT_iBoosterSelfTestResult | `11\|4@1+` | 1 | 0 | 0 to 11 |  | only when VCFRONT_eFuseDebugStatusIndex = 3; 4 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_EFUSE_OUTPUT_SHORT, 8 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_ENABLE_HIGH_MALFUNCTION, 6 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_ENABLE_LOW_MALFUNCTION, 10 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_NOT_LATCHED, 7 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_POWER_FET_CHANNEL_OPEN, 5 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_POWER_FET_STUCK_ON, 3 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_RAILS_UNSTABLE, 9 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_TURN_OFF_PATH_TOO_SLOW, ... |
| VCFRONT_pcsSelfTestResult | `11\|4@1+` | 1 | 0 | 0 to 11 |  | only when VCFRONT_eFuseDebugStatusIndex = 2; 4 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_EFUSE_OUTPUT_SHORT, 8 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_ENABLE_HIGH_MALFUNCTION, 6 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_ENABLE_LOW_MALFUNCTION, 10 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_NOT_LATCHED, 7 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_POWER_FET_CHANNEL_OPEN, 5 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_POWER_FET_STUCK_ON, 3 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_RAILS_UNSTABLE, 9 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_TURN_OFF_PATH_TOO_SLOW, ... |
| VCFRONT_vcleftSelfTestResult | `11\|4@1+` | 1 | 0 | 0 to 11 |  | only when VCFRONT_eFuseDebugStatusIndex = 1; 4 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_EFUSE_OUTPUT_SHORT, 8 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_ENABLE_HIGH_MALFUNCTION, 6 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_ENABLE_LOW_MALFUNCTION, 10 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_NOT_LATCHED, 7 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_POWER_FET_CHANNEL_OPEN, 5 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_POWER_FET_STUCK_ON, 3 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_RAILS_UNSTABLE, 9 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_TURN_OFF_PATH_TOO_SLOW, ... |
| VCFRONT_vcrightSelfTestResult | `11\|4@1+` | 1 | 0 | 0 to 11 |  | only when VCFRONT_eFuseDebugStatusIndex = 0; 4 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_EFUSE_OUTPUT_SHORT, 8 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_ENABLE_HIGH_MALFUNCTION, 6 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_ENABLE_LOW_MALFUNCTION, 10 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_NOT_LATCHED, 7 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_POWER_FET_CHANNEL_OPEN, 5 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_POWER_FET_STUCK_ON, 3 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_RAILS_UNSTABLE, 9 EFUSE_SELF_TEST_EFUSE_RESULT_FAILED_TURN_OFF_PATH_TOO_SLOW, ... |
| VCFRONT_ESPValveTemp | `12\|11@1+` | 0.125 | -40 | -40 to 150 | C | only when VCFRONT_eFuseDebugStatusIndex = 7 |
| VCFRONT_vbatFusedHighTemp | `14\|11@1+` | 0.125 | -40 | -40 to 150 | C | only when VCFRONT_eFuseDebugStatusIndex = 13 |
| VCFRONT_EPAS3PTemp | `15\|11@1+` | 0.125 | -40 | -40 to 150 | C | only when VCFRONT_eFuseDebugStatusIndex = 4 |
| VCFRONT_EPAS3STemp | `15\|11@1+` | 0.125 | -40 | -40 to 150 | C | only when VCFRONT_eFuseDebugStatusIndex = 5 |
| VCFRONT_ESPMotorTemp | `15\|11@1+` | 0.125 | -40 | -40 to 150 | C | only when VCFRONT_eFuseDebugStatusIndex = 6 |
| VCFRONT_PCSTemp | `15\|11@1+` | 0.125 | -40 | -40 to 150 | C | only when VCFRONT_eFuseDebugStatusIndex = 2 |
| VCFRONT_iBoosterTemp | `15\|11@1+` | 0.125 | -40 | -40 to 150 | C | only when VCFRONT_eFuseDebugStatusIndex = 3 |
| VCFRONT_leftControllerTemp | `15\|11@1+` | 0.125 | -40 | -40 to 150 | C | only when VCFRONT_eFuseDebugStatusIndex = 1 |
| VCFRONT_rightControllerTemp | `15\|11@1+` | 0.125 | -40 | -40 to 150 | C | only when VCFRONT_eFuseDebugStatusIndex = 0 |
| VCFRONT_headlampLeftVoltage | `20\|8@1+` | 0.1 | 0 | 0 to 25.4 | V | only when VCFRONT_eFuseDebugStatusIndex = 12; 255 SNA |
| VCFRONT_railB_12v | `20\|12@1+` | 0.00544368 | 0 | 0 to 22.2919 | V | only when VCFRONT_eFuseDebugStatusIndex = 15 |
| VCFRONT_pump1AndFanVoltage | `22\|12@1+` | 0.1 | 0 | 0 to 409.5 | V | only when VCFRONT_eFuseDebugStatusIndex = 14 |
| VCFRONT_ChargePumpVoltage | `24\|16@1+` | 0.00544368 | 0 | 0 to 356.751 | V | only when VCFRONT_eFuseDebugStatusIndex = 16 |
| VCFRONT_dischargedIBSAmpHours | `24\|16@1+` | 1 | 0 | 0 to 65535 | Ah | only when VCFRONT_eFuseDebugStatusIndex = 17 |
| VCFRONT_uiState | `24\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 11 |
| VCFRONT_uiFault | `25\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 11 |
| VCFRONT_sleepBypassCurrent | `26\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when VCFRONT_eFuseDebugStatusIndex = 10 |
| VCFRONT_autopilot1Voltage | `27\|16@1+` | 0.1 | 0 | 0 to 6553.5 | V | only when VCFRONT_eFuseDebugStatusIndex = 8 |
| VCFRONT_autopilot2Voltage | `27\|16@1+` | 0.1 | 0 | 0 to 6553.5 | V | only when VCFRONT_eFuseDebugStatusIndex = 9 |
| VCFRONT_ESPValveVoltage | `28\|16@1+` | 0.1 | 0 | 0 to 6553.5 | V | only when VCFRONT_eFuseDebugStatusIndex = 7 |
| VCFRONT_headlampRightState | `28\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 12 |
| VCFRONT_headlampRightFault | `29\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 12 |
| VCFRONT_headlampRightCurrent | `30\|10@1+` | 0.1 | 0 | 0 to 102.3 | A | only when VCFRONT_eFuseDebugStatusIndex = 12 |
| VCFRONT_vbatFusedHighVoltage | `30\|16@1+` | 0.1 | 0 | 0 to 6553.5 | V | only when VCFRONT_eFuseDebugStatusIndex = 13 |
| VCFRONT_EPAS3PVoltage | `31\|16@1+` | 0.1 | 0 | 0 to 6553.5 | V | only when VCFRONT_eFuseDebugStatusIndex = 4 |
| VCFRONT_EPAS3SVoltage | `31\|16@1+` | 0.1 | 0 | 0 to 6553.5 | V | only when VCFRONT_eFuseDebugStatusIndex = 5 |
| VCFRONT_ESPMotorVoltage | `31\|16@1+` | 0.1 | 0 | 0 to 6553.5 | V | only when VCFRONT_eFuseDebugStatusIndex = 6 |
| VCFRONT_PCSVoltage | `31\|16@1+` | 0.1 | 0 | 0 to 6553.5 | V | only when VCFRONT_eFuseDebugStatusIndex = 2 |
| VCFRONT_iBoosterVoltage | `31\|16@1+` | 0.1 | 0 | 0 to 6553.5 | V | only when VCFRONT_eFuseDebugStatusIndex = 3 |
| VCFRONT_leftControllerVoltage | `31\|16@1+` | 0.1 | 0 | 0 to 6553.5 | V | only when VCFRONT_eFuseDebugStatusIndex = 1 |
| VCFRONT_rightControllerVoltage | `31\|16@1+` | 0.1 | 0 | 0 to 6553.5 | V | only when VCFRONT_eFuseDebugStatusIndex = 0 |
| VCFRONT_railA_5v | `32\|12@1+` | 0.00544368 | 0 | 0 to 22.2919 | V | only when VCFRONT_eFuseDebugStatusIndex = 15 |
| VCFRONT_uiCurrent | `32\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when VCFRONT_eFuseDebugStatusIndex = 11 |
| VCFRONT_pump2AndAirCompState | `34\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_eFuseDebugStatusIndex = 14 |
| VCFRONT_pump2AndAirCompCurrent | `35\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when VCFRONT_eFuseDebugStatusIndex = 14 |
| VCFRONT_IBSUnfilteredTemperature | `40\|16@1-` | 0.01 | 0 | -327.68 to 327.67 | C | only when VCFRONT_eFuseDebugStatusIndex = 17 |
| VCFRONT_headlampRightVoltage | `40\|8@1+` | 0.1 | 0 | 0 to 25.4 | V | only when VCFRONT_eFuseDebugStatusIndex = 12; 255 SNA |
| VCFRONT_autopilot1Current | `43\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when VCFRONT_eFuseDebugStatusIndex = 8 |
| VCFRONT_autopilot2Current | `43\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when VCFRONT_eFuseDebugStatusIndex = 9 |
| VCFRONT_ESPValveCurrent | `44\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when VCFRONT_eFuseDebugStatusIndex = 7 |
| VCFRONT_railB_5v | `44\|12@1+` | 0.00544368 | 0 | 0 to 22.2919 | V | only when VCFRONT_eFuseDebugStatusIndex = 15 |
| VCFRONT_vbatFusedHighCurrent | `46\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when VCFRONT_eFuseDebugStatusIndex = 13 |
| VCFRONT_EPAS3PCurrent | `47\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when VCFRONT_eFuseDebugStatusIndex = 4 |
| VCFRONT_EPAS3SCurrent | `47\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when VCFRONT_eFuseDebugStatusIndex = 5 |
| VCFRONT_ESPMotorCurrent | `47\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when VCFRONT_eFuseDebugStatusIndex = 6 |
| VCFRONT_PCSCurrent | `47\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | A | only when VCFRONT_eFuseDebugStatusIndex = 2 |
| VCFRONT_iBoosterCurrent | `47\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when VCFRONT_eFuseDebugStatusIndex = 3 |
| VCFRONT_leftControllerCurrent | `47\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when VCFRONT_eFuseDebugStatusIndex = 1 |
| VCFRONT_rightControllerCurrent | `47\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when VCFRONT_eFuseDebugStatusIndex = 0 |
| VCFRONT_headlampLeftTemperature | `48\|8@1-` | 1 | -40 | -40 to 150 | C | only when VCFRONT_eFuseDebugStatusIndex = 12; 128 SNA |
| VCFRONT_pump2AndAirCompVoltage | `51\|12@1+` | 0.1 | 0 | 0 to 409.5 | V | only when VCFRONT_eFuseDebugStatusIndex = 14 |
| VCFRONT_headlampRightTemperature | `56\|8@1-` | 1 | -40 | -40 to 150 | C | only when VCFRONT_eFuseDebugStatusIndex = 12; 128 SNA |

</details>

### 0x242 (578) ID242VCLEFT_LVPowerState

2 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>8 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCLEFT_rcmLVState | `0\|2@1+` | 1 | 0 | 0 to 3 |  | 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCLEFT_tpmsLVState | `2\|2@1+` | 1 | 0 | 0 to 3 |  | 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCLEFT_sccmLVState | `4\|2@1+` | 1 | 0 | 0 to 3 |  | 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCLEFT_diLVState | `6\|2@1+` | 1 | 0 | 0 to 3 |  | 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCLEFT_cpLVState | `8\|2@1+` | 1 | 0 | 0 to 3 |  | 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCLEFT_swcLVState | `10\|2@1+` | 1 | 0 | 0 to 3 |  | 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCLEFT_lumbarLVState | `12\|2@1+` | 1 | 0 | 0 to 3 |  | 3 LV_FAULT, 2 LV_GOING_DOWN, 0 LV_OFF, 1 LV_ON |
| VCLEFT_vehiclePowerStateDBG | `14\|2@1+` | 1 | 0 | 0 to 3 |  | 2 VEHICLE_POWER_STATE_ACCESSORY, 1 VEHICLE_POWER_STATE_CONDITIONING, 3 VEHICLE_POWER_STATE_DRIVE, 0 VEHICLE_POWER_STATE_OFF |

</details>

### 0x2E1 (737) ID2E1VCFRONT_status

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>74 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCFRONT_statusIndex | `0\|3@1+` | 1 | 0 | 0 to 6 |  | selects which signals the frame carries; 0 VCF_STS_IDX_BODY_CONTROLS, 2 VCF_STS_IDX_HOMELINK, 6 VCF_STS_IDX_INVALID, 4 VCF_STS_IDX_LV_BATTERY, 3 VCF_STS_IDX_REFRIGERANT_SYSTEM, 5 VCF_STS_IDX_SYSTEM_HEALTH, 1 VCF_STS_IDX_VEHICLE_STATE |
| VCFRONT_5VARailStable | `3\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 5 |
| VCFRONT_frunkLatchStatus | `3\|4@1+` | 1 | 0 | 0 to 8 |  | only when VCFRONT_statusIndex = 0; 5 LATCH_AJAR, 2 LATCH_CLOSED, 3 LATCH_CLOSING, 7 LATCH_DEFAULT, 8 LATCH_FAULT, 1 LATCH_OPENED, 4 LATCH_OPENING, 0 LATCH_SNA, ... |
| VCFRONT_iBoosterWakeLine | `3\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 1 |
| VCFRONT_tempCompTargetVoltage | `3\|10@1+` | 0.01 | 9 | 9 to 16 | V | only when VCFRONT_statusIndex = 4 |
| VCFRONT_5VBRailStable | `4\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 5 |
| VCFRONT_epasWakeLine | `4\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 1 |
| VCFRONT_12VARailStable | `5\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 5 |
| VCFRONT_iBoosterStateDBG | `5\|3@1+` | 1 | 0 | 0 to 4 |  | only when VCFRONT_statusIndex = 1; 4 IBOOSTER_FORCE_OFF, 2 IBOOSTER_GOING_DOWN, 0 IBOOSTER_OFF, 1 IBOOSTER_ON, 3 IBOOSTER_WRITING_DATA_SHUTDOWN |
| VCFRONT_12VBRailStable | `6\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 5 |
| VCFRONT_railAState | `7\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 5 |
| VCFRONT_homelinkV2Response0 | `8\|8@1+` | 1 | 0 | 0 to 255 |  | only when VCFRONT_statusIndex = 2 |
| VCFRONT_maxEvapHeatRejection | `8\|8@1+` | 65 | 0 | 0 to 16575 | W | only when VCFRONT_statusIndex = 3 |
| VCFRONT_railBState | `8\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 5 |
| VCFRONT_vehicleStatusDBG | `8\|5@1+` | 1 | 0 | 0 to 17 |  | only when VCFRONT_statusIndex = 1; 10 VEHICLE_STATUS_ACCESSORY, 11 VEHICLE_STATUS_ACCESSORY_PLUS, 3 VEHICLE_STATUS_BATTERY_POST_WAKE, 12 VEHICLE_STATUS_CONDITIONING, 14 VEHICLE_STATUS_CRASH, 13 VEHICLE_STATUS_DRIVE, 9 VEHICLE_STATUS_HV_UP_STANDBY, 0 VEHICLE_STATUS_INIT, ... |
| VCFRONT_wiperSpeed | `8\|4@1+` | 1 | 0 | 0 to 8 |  | only when VCFRONT_statusIndex = 0; 2 WIPER_SPEED_1, 3 WIPER_SPEED_2, 4 WIPER_SPEED_3, 5 WIPER_SPEED_4, 6 WIPER_SPEED_5, 8 WIPER_SPEED_HIGH, 7 WIPER_SPEED_LOW, 1 WIPER_SPEED_OFF, ... |
| VCFRONT_ChargePumpVoltageStable | `9\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 5 |
| VCFRONT_PEResetLineState | `10\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 5 |
| VCFRONT_HSDInitCompleteU13 | `11\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 5 |
| VCFRONT_HSDInitCompleteU16 | `12\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 5 |
| VCFRONT_wiperPosition | `12\|3@1+` | 1 | 0 | 0 to 4 |  | only when VCFRONT_statusIndex = 0; 3 WIPER_POSITION_DELAYED_REST, 2 WIPER_POSITION_DEPRESSED_PARK, 1 WIPER_POSITION_SERVICE, 0 WIPER_POSITION_SNA, 4 WIPER_POSITION_WIPING |
| VCFRONT_chargeNeeded | `13\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 4 |
| VCFRONT_PCSMia | `14\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 4 |
| VCFRONT_IBSFault | `15\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 4 |
| VCFRONT_12VOverchargeCounter | `16\|4@1+` | 1 | 0 | 0 to 15 |  | only when VCFRONT_statusIndex = 4 |
| VCFRONT_batterySMState | `16\|4@1+` | 1 | 0 | 0 to 8 |  | only when VCFRONT_statusIndex = 1; 1 BATTERY_SM_STATE_CHARGE, 2 BATTERY_SM_STATE_DISCHARGE, 6 BATTERY_SM_STATE_DISCONNECTED_BATTERY_TEST, 8 BATTERY_SM_STATE_FAULT, 0 BATTERY_SM_STATE_INIT, 5 BATTERY_SM_STATE_OTA_STANDBY, 4 BATTERY_SM_STATE_RESISTANCE_ESTIMATION, 7 BATTERY_SM_STATE_SHORTED_CELL_TEST, ... |
| VCFRONT_homelinkV2Response1 | `16\|8@1+` | 1 | 0 | 0 to 255 |  | only when VCFRONT_statusIndex = 2 |
| VCFRONT_minEvapHeatRejection | `16\|8@1+` | 10 | 0 | 0 to 2500 | W | only when VCFRONT_statusIndex = 3 |
| VCFRONT_vbatMonitorVoltage | `16\|12@1+` | 0.00544368 | 0 | 0 to 22.2864 | V | only when VCFRONT_statusIndex = 5; 4095 SNA |
| VCFRONT_wiperState | `16\|4@1+` | 1 | 0 | 0 to 12 |  | only when VCFRONT_statusIndex = 0; 9 WIPER_STATE_CONT_FAST, 10 WIPER_STATE_CONT_SLOW, 3 WIPER_STATE_DELAYED_REST, 2 WIPER_STATE_FAULT, 7 WIPER_STATE_INTERMITTENT_HIGH, 8 WIPER_STATE_INTERMITTENT_LOW, 12 WIPER_STATE_INT_AUTO_HIGH, 11 WIPER_STATE_INT_AUTO_LOW, ... |
| VCFRONT_crashDetectedType | `20\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_statusIndex = 0; 1 CRASH_DETECTED_TYPE_MINOR_1, 2 CRASH_DETECTED_TYPE_MINOR_2, 0 CRASH_DETECTED_TYPE_NONE, 3 CRASH_DETECTED_TYPE_SEVERE |
| VCFRONT_voltageDropCounter | `20\|4@1+` | 1 | 0 | 0 to 15 |  | only when VCFRONT_statusIndex = 4 |
| VCFRONT_crashState | `22\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_statusIndex = 0; 0 CRASH_STATE_IDLE, 1 CRASH_STATE_MINOR_1, 2 CRASH_STATE_MINOR_2, 3 CRASH_STATE_SEVERE |
| VCFRONT_crashUnlockOverrideSet | `24\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 0 |
| VCFRONT_freezeEvapITerm | `24\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 3 |
| VCFRONT_homelinkV2Response2 | `24\|8@1+` | 1 | 0 | 0 to 255 |  | only when VCFRONT_statusIndex = 2 |
| VCFRONT_timeSpentSleeping | `24\|8@1+` | 1 | 0 | 0 to 255 | s | only when VCFRONT_statusIndex = 1 |
| VCFRONT_voltageFloorReachedCount | `24\|4@1+` | 1 | 0 | 0 to 15 |  | only when VCFRONT_statusIndex = 4 |
| VCFRONT_airCompressorStatus | `25\|3@1+` | 1 | 0 | 0 to 7 |  | only when VCFRONT_statusIndex = 0; 4 VCFRONT_AIR_COMPRESSOR_STATUS_FAULT, 0 VCFRONT_AIR_COMPRESSOR_STATUS_OFF, 1 VCFRONT_AIR_COMPRESSOR_STATUS_ON, 5 VCFRONT_AIR_COMPRESSOR_STATUS_RETRY_AVAILABLE, 7 VCFRONT_AIR_COMPRESSOR_STATUS_SNA, 2 VCFRONT_AIR_COMPRESSOR_STATUS_TURNING_OFF, 3 VCFRONT_AIR_COMPRESSOR_STATUS_TURNING_ON |
| VCFRONT_isEvapOperationAllowed | `25\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 3 |
| VCFRONT_chillerDemandActive | `26\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 3 |
| VCFRONT_compPerfRecoveryLimited | `27\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 3 |
| VCFRONT_AS8510Voltage | `28\|12@1+` | 0.00544368 | 0 | 0 to 22.2864 | V | only when VCFRONT_statusIndex = 5; 4095 SNA |
| VCFRONT_headlightLeftVPosition | `28\|10@1+` | 1 | 0 | 0 to 1023 | ticks | only when VCFRONT_statusIndex = 0 |
| VCFRONT_hvacModeNotAttainable | `28\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 3 |
| VCFRONT_voltageProfile | `28\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_statusIndex = 4; 3 VOLTAGE_PROFILE_ALWAYS_CLOSED_CONTACTORS, 0 VOLTAGE_PROFILE_CHARGE, 1 VOLTAGE_PROFILE_FLOAT, 2 VOLTAGE_PROFILE_REDUCED_FLOAT |
| VCFRONT_hasLowRefrigerant | `29\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 3 |
| VCFRONT_isColdStartRunning | `30\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 3 |
| VCFRONT_reverseBatteryFault | `30\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 4 |
| VCFRONT_isHeatPumpOilPurgeActive | `31\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 3 |
| VCFRONT_homelinkV2Response3 | `32\|8@1+` | 1 | 0 | 0 to 255 |  | only when VCFRONT_statusIndex = 2 |
| VCFRONT_pressureRefrigSuction | `32\|7@1+` | 0.125 | 0 | 0 to 11.5 | bar | only when VCFRONT_statusIndex = 3; 127 SNA |
| VCFRONT_silentWakeIBSCurrent | `32\|12@1-` | 0.1 | -204.7 | -409.5 to 0 | mA | only when VCFRONT_statusIndex = 4 |
| VCFRONT_sleepCurrent | `32\|12@1-` | 0.1 | -204.7 | -409.5 to 0 | mA | only when VCFRONT_statusIndex = 1 |
| VCFRONT_headlightRightVPosition | `38\|10@1+` | 1 | 0 | 0 to 1023 | ticks | only when VCFRONT_statusIndex = 0 |
| VCFRONT_homelinkV2Response4 | `40\|8@1+` | 1 | 0 | 0 to 255 |  | only when VCFRONT_statusIndex = 2 |
| VCFRONT_pressureRefrigDischarge | `40\|8@1+` | 0.125 | 0 | 0 to 31.75 | bar | only when VCFRONT_statusIndex = 3; 255 SNA |
| VCFRONT_vbatProt | `40\|12@1+` | 0.00544368 | 0 | 0 to 22.2919 | V | only when VCFRONT_statusIndex = 5 |
| VCFRONT_shortedCellFaultCounter | `44\|3@1+` | 1 | 0 | 0 to 7 |  | only when VCFRONT_statusIndex = 4 |
| VCFRONT_frunkInteriorRelSwitch | `48\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 0 |
| VCFRONT_homelinkCommStatus | `48\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_statusIndex = 2; 3 HOMELINK_COMM_STATUS_FAULT, 1 HOMELINK_COMM_STATUS_OFF, 2 HOMELINK_COMM_STATUS_ON, 0 HOMELINK_COMM_STATUS_SNA |
| VCFRONT_hvacPerfTestCommand | `48\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_statusIndex = 3; 2 BLOW, 1 INIT, 0 NOT_STARTED, 3 STOP |
| VCFRONT_anyClosureOpen | `49\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 0 |
| VCFRONT_anyDoorOpen | `50\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 0 |
| VCFRONT_coolantFillRoutineStatus | `50\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_statusIndex = 3; 3 FAULTED, 1 MOVING_TO_FILL_POSITION, 0 NOT_READY, 2 READY_TO_FILL |
| VCFRONT_hornOn | `51\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 0 |
| VCFRONT_radarHeaterState | `52\|3@1+` | 1 | 0 | 0 to 4 |  | only when VCFRONT_statusIndex = 0; 4 HEATER_STATE_FAULT, 2 HEATER_STATE_OFF, 3 HEATER_STATE_OFF_UNAVAILABLE, 1 HEATER_STATE_ON, 0 HEATER_STATE_SNA |
| VCFRONT_refrigFillRoutineStatus | `52\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_statusIndex = 3; 3 FAULTED, 1 MOVING_TO_FILL_POSITION, 0 NOT_READY, 2 READY_TO_FILL |
| VCFRONT_passengerBuckleStatus | `57\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 0; 1 BUCKLED, 0 UNBUCKLED |
| VCFRONT_frunkLatchType | `58\|2@1+` | 1 | 0 | 0 to 2 |  | only when VCFRONT_statusIndex = 0; 1 FRUNK_LATCH_TYPE_DOUBLE_ACTUATOR, 2 FRUNK_LATCH_TYPE_DOUBLE_PULL, 0 FRUNK_LATCH_TYPE_UNKNOWN |
| VCFRONT_headlampLeftFanStatus | `60\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 0 |
| VCFRONT_headlampRightFanStatus | `61\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 0 |
| VCFRONT_frunkAccessPost | `62\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 0 |
| VCFRONT_isActiveHeatingBattery | `63\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_statusIndex = 0 |

</details>

### 0x381 (897) ID381VCFRONT_logging1Hz

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>168 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCFRONT_logging1HzIndex | `0\|5@1+` | 1 | 0 | 0 to 19 |  | selects which signals the frame carries; 18 BODY_CONTROL, 0 COOLANT, 19 COOLANT_2, 2 COOLANT_VALVE, 20 END, 1 FAN_DEMAND_CONDENSER_AND_FET_TEMPS, 3 HCML_LED_TEMPS, 4 HCMR_LED_TEMPS, ... |
| VCFRONT_calibratedPositionHCML | `5\|10@1+` | 1 | 0 | 0 to 1023 | Steps | only when VCFRONT_logging1HzIndex = 6 |
| VCFRONT_chillerExvRange | `5\|9@1+` | 3 | 0 | 0 to 1500 | ticks | only when VCFRONT_logging1HzIndex = 7 |
| VCFRONT_coolantValveRecalReason | `5\|3@1+` | 1 | 0 | 0 to 7 |  | only when VCFRONT_logging1HzIndex = 2; 3 CALIBRATION_FAULT_NO_TRAVEL, 2 GENERAL_FAULT, 1 MAX_TRAVEL, 5 MOTOR_FEEDBACK_INTERRUPTED, 6 NVRAM_LOSS, 4 SELF_TEST, 7 SYSTEM_LEVEL_FAULT_RESPONSE, 0 UNDEFINED |
| VCFRONT_drlMode | `5\|2@1+` | 1 | 0 | 0 to 2 |  | only when VCFRONT_logging1HzIndex = 18; 2 DRL_MODE_DRL, 0 DRL_MODE_OFF, 1 DRL_MODE_POSITION |
| VCFRONT_estPressureLiq | `5\|7@1+` | 0.25 | 0 | 0 to 31.75 | bar | only when VCFRONT_logging1HzIndex = 10 |
| VCFRONT_exteriorQuietModeEnabled | `5\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 9 |
| VCFRONT_hpForceScavenge | `5\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 16 |
| VCFRONT_hpGeneral | `5\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_passiveSeriesRegOn | `5\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 19 |
| VCFRONT_radPassiveRejectEstimate | `5\|14@1+` | 1 | 0 | 0 to 15000 | W | only when VCFRONT_logging1HzIndex = 13 |
| VCFRONT_subcoolActual | `5\|7@1-` | 0.4 | 15.2 | -10 to 40 | C | only when VCFRONT_logging1HzIndex = 8 |
| VCFRONT_battOverStagUpperLimit | `6\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 16 |
| VCFRONT_exteriorQuietModeAllowed | `6\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 9 |
| VCFRONT_hpAmbientSource | `6\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_CCQdotFdFrwrdTarget | `7\|7@1+` | 80 | 0 | 0 to 10100 | W | only when VCFRONT_logging1HzIndex = 9 |
| VCFRONT_battUnderStagUpperLimit | `7\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 16 |
| VCFRONT_hpCabinHeatScavengeOnly | `7\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_HCML_lowBeamSpotTemp | `8\|8@1-` | 1 | 67 | -60 to 194 | C | only when VCFRONT_logging1HzIndex = 3; 128 SNA |
| VCFRONT_HCMR_lowBeamSpotTemp | `8\|8@1-` | 1 | 67 | -60 to 194 | C | only when VCFRONT_logging1HzIndex = 4; 128 SNA |
| VCFRONT_ambientColderThanBatt | `8\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 16 |
| VCFRONT_battDissipation | `8\|8@1+` | 140 | 0 | 0 to 35000 | W | only when VCFRONT_logging1HzIndex = 12 |
| VCFRONT_chillerExvCalibOffset | `8\|8@1-` | 4 | 0 | -510 to 510 | ticks | only when VCFRONT_logging1HzIndex = 11 |
| VCFRONT_condenserPressureLimit | `8\|6@1+` | 0.16 | 10 | 10 to 20 | bar | only when VCFRONT_logging1HzIndex = 1 |
| VCFRONT_coolantValveCountRange | `8\|10@1+` | 1 | 375 | 375 to 1375 | ticks | only when VCFRONT_logging1HzIndex = 2; 1023 SNA |
| VCFRONT_dischargePressureTarget | `8\|7@1+` | 0.25 | 0 | 0 to 26 | bar | only when VCFRONT_logging1HzIndex = 14 |
| VCFRONT_feedFwdMDotEvaporator | `8\|8@1+` | 0.005 | 0 | 0 to 1 | - | only when VCFRONT_logging1HzIndex = 15 |
| VCFRONT_homelinkRegionCode | `8\|4@1+` | 1 | 0 | 0 to 9 |  | only when VCFRONT_logging1HzIndex = 5; 5 HOMELINK_REGION_CODE_AMERICAS, 9 HOMELINK_REGION_CODE_CHINA, 1 HOMELINK_REGION_CODE_EUROPE, 8 HOMELINK_REGION_CODE_REST_OF_WORLD, 0 HOMELINK_REGION_CODE_UNKNOWN |
| VCFRONT_hpCabinHeatAmbientSource | `8\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_modeTransitionID | `8\|6@1+` | 1 | 0 | 0 to 40 |  | only when VCFRONT_logging1HzIndex = 0; 23 ENTER_AMBIENTSOURCE, 24 EXIT_AMBIENTSOURCE, 20 INIT, 21 OVERRIDE, 6 PARALLEL_2_drive_batteryWantsHeat, 7 PARALLEL_3_drive_batteryWantsCool, 8 PARALLEL_4_drive_batteryNeedsCool, 11 PARALLEL_5_charge_batteryWantsHeat, ... |
| VCFRONT_passiveDemandRadBypass | `8\|7@1+` | 1 | 0 | 0 to 100 | % | only when VCFRONT_logging1HzIndex = 19 |
| VCFRONT_ambientSourcingAvailable | `9\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 16 |
| VCFRONT_hpCabinHeatReheatScaveng | `9\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_hpCabinHeatReheatAmbient | `10\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_hpMode | `10\|5@1+` | 1 | 0 | 0 to 19 |  | only when VCFRONT_logging1HzIndex = 16; 2 AMBIENT_SOURCE, 15 BATTERY_COOL, 17 BATTERY_COOL_CABIN_CONDENSER, 16 BATTERY_COOL_CABIN_CONDENSER_REHEAT, 18 BATTERY_COOL_CABIN_REHEAT, 19 BATTERY_COOL_EVAPORATOR, 13 BATTERY_HEAT_AMBIENT_SOURCE, 14 BATTERY_HEAT_COP1, ... |
| VCFRONT_hpCabinHeatBlend | `11\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_estPressureSuct | `12\|7@1+` | 0.125 | 0 | 0 to 11.5 | bar | only when VCFRONT_logging1HzIndex = 10 |
| VCFRONT_hpCabinHeatCOP1 | `12\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_hpSubcoolTarget | `12\|5@1+` | 1 | 0 | 0 to 31 | C | only when VCFRONT_logging1HzIndex = 8 |
| VCFRONT_hpCabinHeatBatteryHeatRe | `13\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_CCQdotFdbk | `14\|7@1-` | 80 | 0 | -5000 to 5000 | W | only when VCFRONT_logging1HzIndex = 9 |
| VCFRONT_evapExvRange | `14\|9@1+` | 3 | 0 | 0 to 1500 | ticks | only when VCFRONT_logging1HzIndex = 7 |
| VCFRONT_fanDemandCondenser | `14\|7@1+` | 1 | 0 | 0 to 100 | % | only when VCFRONT_logging1HzIndex = 1 |
| VCFRONT_hpCabinHeatBatteryCoolRe | `14\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_modeDesired | `14\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_logging1HzIndex = 0; 3 AMBIENT_SOURCE, 2 BLEND, 1 PARALLEL, 0 SERIES |
| VCFRONT_battLoopWorthCooling | `15\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 16 |
| VCFRONT_evapDisabledLowPsCutout | `15\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 14 |
| VCFRONT_hpCabinCoolEvaporator | `15\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_HCML_highBeamTemp | `16\|8@1-` | 1 | 67 | -60 to 194 | C | only when VCFRONT_logging1HzIndex = 3; 128 SNA |
| VCFRONT_HCMR_highBeamTemp | `16\|8@1-` | 1 | 67 | -60 to 194 | C | only when VCFRONT_logging1HzIndex = 4; 128 SNA |
| VCFRONT_calibratedPositionHCMR | `16\|10@1+` | 1 | 0 | 0 to 1023 | Steps | only when VCFRONT_logging1HzIndex = 6 |
| VCFRONT_diDissipation | `16\|8@1+` | 80 | 0 | 0 to 20000 | W | only when VCFRONT_logging1HzIndex = 12 |
| VCFRONT_evapExvCalibOffset | `16\|8@1-` | 4 | 0 | -510 to 510 | ticks | only when VCFRONT_logging1HzIndex = 11 |
| VCFRONT_feedFwdMDotCabinCondense | `16\|8@1+` | 0.005 | 0 | 0 to 1 | - | only when VCFRONT_logging1HzIndex = 15 |
| VCFRONT_hpCabinCoolEvaporatorReh | `16\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_lccActiveCoolTarget | `16\|7@1+` | 1 | 0 | 0 to 100 | C | only when VCFRONT_logging1HzIndex = 19 |
| VCFRONT_minFlowPDCont | `16\|8@1+` | 0.5 | 0 | 0 to 100 | % | only when VCFRONT_logging1HzIndex = 14 |
| VCFRONT_ptLoopWorthCooling | `16\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 16 |
| VCFRONT_targetPTActiveCool | `16\|8@1+` | 1 | -40 | -40 to 120 | C | only when VCFRONT_logging1HzIndex = 0 |
| VCFRONT_CMPDischargeSuperheat | `17\|5@1-` | 1 | 6 | -10 to 21 | C | only when VCFRONT_logging1HzIndex = 8 |
| VCFRONT_estCompRefrigMassflow | `17\|6@1+` | 4 | 0 | 0 to 251 | g/s | only when VCFRONT_logging1HzIndex = 16 |
| VCFRONT_hpBatteryHeatAmbientSour | `17\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_coolantValveAngleDrift | `18\|10@1+` | 0.25 | -127 | -127 to 127 | degrees | only when VCFRONT_logging1HzIndex = 2 |
| VCFRONT_hpBatteryHeatCOP1 | `18\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_estPressureDisch | `19\|7@1+` | 0.25 | 0 | 0 to 31.75 | bar | only when VCFRONT_logging1HzIndex = 10 |
| VCFRONT_hpBatteryCool | `19\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_lccInletTempEstimate | `19\|8@1-` | 1 | 0 | -40 to 85 | C | only when VCFRONT_logging1HzIndex = 13 |
| VCFRONT_hpBatteryCoolCabinConden | `20\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_CCQdotActual | `21\|7@1+` | 80 | 0 | 0 to 10100 | W | only when VCFRONT_logging1HzIndex = 9 |
| VCFRONT_fanDemandRadiator | `21\|7@1+` | 1 | 0 | 0 to 100 | % | only when VCFRONT_logging1HzIndex = 1 |
| VCFRONT_hpBatteryCoolCabinReheat | `21\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_hpBatteryCoolEvaporator | `22\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_hpCOP | `22\|6@1+` | 0.1 | 0 | 0 to 6 | - | only when VCFRONT_logging1HzIndex = 8 |
| VCFRONT_recircExvRange | `23\|9@1+` | 3 | 0 | 0 to 1500 | ticks | only when VCFRONT_logging1HzIndex = 7 |
| VCFRONT_HCML_turnTemp | `24\|8@1-` | 1 | 67 | -60 to 194 | C | only when VCFRONT_logging1HzIndex = 3; 128 SNA |
| VCFRONT_HCMR_turnTemp | `24\|8@1-` | 1 | 67 | -60 to 194 | C | only when VCFRONT_logging1HzIndex = 4; 128 SNA |
| VCFRONT_PDischargeControllerOutp | `24\|8@1+` | 0.5 | 0 | 0 to 100 | % | only when VCFRONT_logging1HzIndex = 14 |
| VCFRONT_chillerPassiveCoolPower | `24\|8@1-` | 60 | 7560 | 0 to 15000 | W | only when VCFRONT_logging1HzIndex = 12 |
| VCFRONT_coolantValveOdometer | `24\|10@1+` | 500 | 0 | 0 to 500000 | degrees | only when VCFRONT_logging1HzIndex = 19 |
| VCFRONT_feedBackEvapTempControll | `24\|7@1+` | 0.01 | -0.5 | -0.5 to 0.5 | - | only when VCFRONT_logging1HzIndex = 15 |
| VCFRONT_pressureRefrigDischEst | `24\|5@1+` | 1 | 0 | 0 to 31 | bar | only when VCFRONT_logging1HzIndex = 16 |
| VCFRONT_recircExvCalibOffset | `24\|8@1-` | 4 | 0 | -510 to 510 | ticks | only when VCFRONT_logging1HzIndex = 11 |
| VCFRONT_suctionSuperheatEstTsSNA | `24\|4@1+` | 2 | 0 | 0 to 30 | C | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_targetPTPassive | `24\|8@1+` | 1 | -40 | -40 to 120 | C | only when VCFRONT_logging1HzIndex = 0 |
| VCFRONT_currentPositionHCML | `26\|10@1+` | 1 | 0 | 0 to 1023 | Steps | only when VCFRONT_logging1HzIndex = 6 |
| VCFRONT_estTempLiq | `26\|8@1-` | 0.8 | 68.8 | -34 to 170 | C | only when VCFRONT_logging1HzIndex = 10 |
| VCFRONT_chillerInletTempEstimate | `27\|8@1-` | 1 | 0 | -40 to 85 | C | only when VCFRONT_logging1HzIndex = 13 |
| VCFRONT_coolantValveRecalCount | `28\|16@1+` | 1 | 0 | 0 to 65535 |  | only when VCFRONT_logging1HzIndex = 2 |
| VCFRONT_evapFdFrwrdTarget | `28\|7@1+` | 80 | 0 | 0 to 10100 | W | only when VCFRONT_logging1HzIndex = 9 |
| VCFRONT_hpBattStagTarget | `28\|7@1+` | 1 | -40 | -40 to 80 | C | only when VCFRONT_logging1HzIndex = 8 |
| VCFRONT_tempRefrigSuction | `28\|8@1+` | 0.5 | -40 | -40 to 85 | C | only when VCFRONT_logging1HzIndex = 1; 255 SNA |
| VCFRONT_tempRefrigDischargeEst | `29\|6@1+` | 2 | 0 | 0 to 125 | C | only when VCFRONT_logging1HzIndex = 16 |
| VCFRONT_HCML_bladeTemp | `32\|8@1-` | 1 | 67 | -60 to 194 | C | only when VCFRONT_logging1HzIndex = 3; 128 SNA |
| VCFRONT_HCMR_bladeTemp | `32\|8@1-` | 1 | 67 | -60 to 194 | C | only when VCFRONT_logging1HzIndex = 4; 128 SNA |
| VCFRONT_feedBackDuctTempControll | `32\|8@1+` | 1 | -100 | -100 to 100 | - | only when VCFRONT_logging1HzIndex = 15 |
| VCFRONT_lccExvCalibOffset | `32\|8@1-` | 4 | 0 | -510 to 510 | ticks | only when VCFRONT_logging1HzIndex = 11 |
| VCFRONT_lccExvRange | `32\|9@1+` | 3 | 0 | 0 to 1500 | ticks | only when VCFRONT_logging1HzIndex = 7 |
| VCFRONT_lccPassiveHeatPower | `32\|8@1+` | 60 | 0 | 0 to 15000 | W | only when VCFRONT_logging1HzIndex = 12 |
| VCFRONT_suctionPressureTarget | `32\|6@1+` | 0.15 | 0 | 0 to 8 | bar | only when VCFRONT_logging1HzIndex = 14 |
| VCFRONT_targetBatActiveCool | `32\|7@1+` | 1 | 0 | 0 to 100 | C | only when VCFRONT_logging1HzIndex = 0 |
| VCFRONT_tempRefrigSuctionEst | `32\|6@1+` | 1 | 0 | 0 to 63 | C | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_coolantValveDailyAngleTr | `34\|10@1+` | 20 | 0 | 0 to 20000 | degrees | only when VCFRONT_logging1HzIndex = 19 |
| VCFRONT_estTempSuct | `34\|6@1-` | 1 | 2 | -30 to 33 | C | only when VCFRONT_logging1HzIndex = 10 |
| VCFRONT_compEnergyDuringDrive | `35\|7@1+` | 150 | 0 | 0 to 19000 | Wh | only when VCFRONT_logging1HzIndex = 8 |
| VCFRONT_estCompPower | `35\|8@1+` | 50 | 0 | 0 to 12750 | W | only when VCFRONT_logging1HzIndex = 16 |
| VCFRONT_evapFdbk | `35\|7@1-` | 80 | 0 | -5000 to 5000 | W | only when VCFRONT_logging1HzIndex = 9 |
| VCFRONT_feedFwdFanDemand | `35\|7@1+` | 1 | 0 | 0 to 100 | % | only when VCFRONT_logging1HzIndex = 13 |
| VCFRONT_currentPositionHCMR | `36\|10@1+` | 1 | 0 | 0 to 1023 | Steps | only when VCFRONT_logging1HzIndex = 6 |
| VCFRONT_pumpBatteryFETTemp | `36\|8@1+` | 1 | -40 | -40 to 150 | C | only when VCFRONT_logging1HzIndex = 1; 255 SNA |
| VCFRONT_ambientSourcingDisabled | `38\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 14 |
| VCFRONT_hpBattOverTempHvacDisabl | `38\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_chillerLiftDisabledLowPs | `39\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 14 |
| VCFRONT_hpDiagLouverCalib | `39\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 17 |
| VCFRONT_HCML_diffuseTemp | `40\|8@1-` | 1 | 67 | -60 to 194 | C | only when VCFRONT_logging1HzIndex = 3; 128 SNA |
| VCFRONT_HCMR_diffuseTemp | `40\|8@1-` | 1 | 67 | -60 to 194 | C | only when VCFRONT_logging1HzIndex = 4; 128 SNA |
| VCFRONT_PSuctionControllerOutput | `40\|8@1+` | 0.5 | 0 | 0 to 100 | % | only when VCFRONT_logging1HzIndex = 14 |
| VCFRONT_ccLeftExvCalibOffset | `40\|8@1-` | 4 | 0 | -510 to 510 | ticks | only when VCFRONT_logging1HzIndex = 11 |
| VCFRONT_estTempDisch | `40\|8@1-` | 0.8 | 68.8 | -34 to 170 | C | only when VCFRONT_logging1HzIndex = 10 |
| VCFRONT_maxAllowedEvapPowerInSer | `40\|8@1+` | 40 | 0 | 0 to 10000 | W | only when VCFRONT_logging1HzIndex = 12 |
| VCFRONT_maxChillerCoolingPower | `40\|8@1+` | 100 | 0 | 0 to 20000 | W | only when VCFRONT_logging1HzIndex = 15 |
| VCFRONT_targetBatPassive | `40\|7@1+` | 1 | -20 | -20 to 80 | C | only when VCFRONT_logging1HzIndex = 0 |
| VCFRONT_ccLeftExvRange | `41\|9@1+` | 3 | 0 | 0 to 1500 | ticks | only when VCFRONT_logging1HzIndex = 7 |
| VCFRONT_DIQdotA | `42\|7@1+` | 80 | 0 | 0 to 10000 | W | only when VCFRONT_logging1HzIndex = 9 |
| VCFRONT_cabinHeatEnergyDuringDri | `42\|7@1+` | 150 | 0 | 0 to 19000 | Wh | only when VCFRONT_logging1HzIndex = 8 |
| VCFRONT_feedFwdPumpDemand | `42\|7@1+` | 1 | 0 | 0 to 100 | % | only when VCFRONT_logging1HzIndex = 13 |
| VCFRONT_hpCompPowerIndex | `43\|7@1+` | 1 | 0 | 0 to 127 | - | only when VCFRONT_logging1HzIndex = 16 |
| VCFRONT_coolantValveWindupEstL | `44\|6@1+` | 2 | 0 | 0 to 126 | ticks | only when VCFRONT_logging1HzIndex = 2 |
| VCFRONT_pumpPowertrainFETTemp | `44\|8@1+` | 1 | -40 | -40 to 150 | C | only when VCFRONT_logging1HzIndex = 1; 255 SNA |
| VCFRONT_ccRightExvCalibOffset | `48\|8@1-` | 4 | 0 | -510 to 510 | ticks | only when VCFRONT_logging1HzIndex = 11 |
| VCFRONT_dischargePressureLimit | `48\|7@1+` | 0.25 | 0 | 0 to 26 | bar | only when VCFRONT_logging1HzIndex = 19 |
| VCFRONT_estCompressorRpm | `48\|6@1+` | 400 | 0 | 0 to 25200 | rpm | only when VCFRONT_logging1HzIndex = 10 |
| VCFRONT_fanControlRadCanCool | `48\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 15 |
| VCFRONT_minAllowedChillerPowerIn | `48\|8@1+` | 40 | 0 | 0 to 10000 | W | only when VCFRONT_logging1HzIndex = 12 |
| VCFRONT_minAllowedSuctionPressur | `48\|7@1+` | 0.02 | 0 | 0 to 2.5 | bar | only when VCFRONT_logging1HzIndex = 14 |
| VCFRONT_targetBatActiveHeat | `48\|7@1+` | 1 | -40 | -40 to 60 | C | only when VCFRONT_logging1HzIndex = 0 |
| VCFRONT_wiperCycles | `48\|16@1+` | 100 | 0 | 0 to 6553500 | Cycles | only when VCFRONT_logging1HzIndex = 18 |
| VCFRONT_evapFdFrwrdTargetMinimum | `49\|7@1+` | 80 | 0 | 0 to 10000 | W | only when VCFRONT_logging1HzIndex = 9 |
| VCFRONT_fanControlFeedfwdActive | `49\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 15 |
| VCFRONT_lowSideLiftEnergyDrive | `49\|7@1+` | 150 | 0 | 0 to 19000 | Wh | only when VCFRONT_logging1HzIndex = 8 |
| VCFRONT_radActiveRejectEstimate | `49\|15@1+` | 1 | 0 | 0 to 30000 | W | only when VCFRONT_logging1HzIndex = 13 |
| VCFRONT_ccRightExvRange | `50\|9@1+` | 3 | 0 | 0 to 1500 | ticks | only when VCFRONT_logging1HzIndex = 7 |
| VCFRONT_coolantValveWindupEstR | `50\|6@1+` | 2 | 0 | 0 to 126 | ticks | only when VCFRONT_logging1HzIndex = 2 |
| VCFRONT_fanControlRadiatorUa | `50\|7@1+` | 8 | 0 | 0 to 1000 | W/C | only when VCFRONT_logging1HzIndex = 15 |
| VCFRONT_hpAtSteadyState | `50\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 16 |
| VCFRONT_pressureRefrigSuctionEst | `51\|7@1+` | 0.12 | 0 | 0 to 14.36 | bar | only when VCFRONT_logging1HzIndex = 16 |
| VCFRONT_radiatorFanFETTemp | `52\|8@1+` | 1 | -40 | -40 to 150 | C | only when VCFRONT_logging1HzIndex = 1; 255 SNA |
| VCFRONT_estQLift | `54\|7@1+` | 100 | 0 | 0 to 12700 | W | only when VCFRONT_logging1HzIndex = 10 |
| VCFRONT_coolantLevelVoltage | `55\|9@1+` | 0.01 | 0 | 0 to 5 | V | only when VCFRONT_logging1HzIndex = 0 |
| VCFRONT_chillerExvCalibFailed | `56\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 11 |
| VCFRONT_coolantValveRadBypass | `56\|7@1+` | 1 | 0 | 0 to 100 | % | only when VCFRONT_logging1HzIndex = 2; 127 SNA |
| VCFRONT_hpCompPowerIndexFiltered | `56\|7@1+` | 1 | 0 | 0 to 127 | - | only when VCFRONT_logging1HzIndex = 12 |
| VCFRONT_lowSideWattsLift | `56\|7@1+` | 60 | 0 | 0 to 7600 | W | only when VCFRONT_logging1HzIndex = 8 |
| VCFRONT_maxCompressorRPMAllowed | `56\|7@1+` | 90 | 0 | 0 to 11430 | rpm | only when VCFRONT_logging1HzIndex = 14 |
| VCFRONT_passiveCoolingState | `56\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_logging1HzIndex = 9; 3 CannotCoolBattery, 2 ChillerAndRadCoolSeriesLoop, 1 ChillerCoolsParallelBattLoop, 0 ChillerCoolsSeriesLoop |
| VCFRONT_evapExvCalibFailed | `57\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 11 |
| VCFRONT_fanControlRadiatorInletT | `57\|6@1-` | 1.8 | 36 | -20 to 90 | C | only when VCFRONT_logging1HzIndex = 15 |
| VCFRONT_recircExvCalibFailed | `58\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 11 |
| VCFRONT_suctionSuperheatEstPsSNA | `58\|4@1+` | 2 | 0 | 0 to 30 | C | only when VCFRONT_logging1HzIndex = 16 |
| VCFRONT_totalLoadCoolingDominant | `58\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 9 |
| VCFRONT_feedfwdLoadCoolingDomina | `59\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 9 |
| VCFRONT_lccExvCalibFailed | `59\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 11 |
| VCFRONT_ccLeftExvCalibFailed | `60\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 11 |
| VCFRONT_modelLoadCoolingDominant | `60\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 9 |
| VCFRONT_radiatorFanRunReason | `60\|4@1+` | 1 | 0 | 0 to 8 |  | only when VCFRONT_logging1HzIndex = 1; 1 ACTIVE_MANAGER, 2 AMBIENT_SNIFF, 5 COAST_MODE, 4 HEAT_PUMP, 6 MIN_ON_GLOBAL, 7 MIN_ON_NVH, 0 NONE, 3 NVH_MASKING, ... |
| VCFRONT_ccRightExvCalibFailed | `61\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 11 |
| VCFRONT_cycleModelConverged | `61\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 10 |
| VCFRONT_hpPotentialLowRefrig | `61\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_logging1HzIndex = 9 |
| VCFRONT_hpRefrigerantPurgeState | `62\|2@1+` | 1 | 0 | 0 to 2 |  | only when VCFRONT_logging1HzIndex = 9; 2 COMPLETE, 1 EVAP_PURGE, 0 IDLE |

</details>

### 0x318 (792) ID318SystemTimeUTC

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UTCyear318 | `0\|8@1+` | 1 | 0 |  | yr | Year |
| UTCmonth318 | `8\|8@1+` | 1 | 0 |  | mo | Month |
| UTCseconds318 | `16\|8@1+` | 1 | 0 |  | sec | Seconds |
| UTChour318 | `24\|8@1+` | 1 | 0 |  | hr | Hour |
| UTCday318 | `32\|8@1+` | 1 | 0 |  | dy | Day |
| UTCminutes318 | `40\|8@1+` | 1 | 0 |  | min | Minute |

</details>

### 0x528 (1320) ID528UnixTime

4 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>1 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| UnixTimeSeconds528 | `7\|32@0+` | 1 | 0 | 0 to 4294970000 | sec | Unix Time |

</details>

### 0x3C2 (962) ID3C2VCLEFT_switchStatus

8 bytes, every 50 ms, sender in the file: VehicleBus.

<details><summary>61 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCLEFT_switchStatusIndex | `0\|2@1+` | 1 | 0 | 0 to 2 |  | selects which signals the frame carries; 0 VCLEFT_SWITCH_STATUS_INDEX_0, 1 VCLEFT_SWITCH_STATUS_INDEX_1, 2 VCLEFT_SWITCH_STATUS_INDEX_INVALID |
| VCLEFT_hornSwitchPressed | `2\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_hazardButtonPressed | `3\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_swcLeftTiltRight | `3\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 1; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_brakeSwitchPressed | `4\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_rightMirrorTilt | `5\|3@1+` | 1 | 0 | 0 to 4 |  | only when VCLEFT_switchStatusIndex = 0; 1 MIRROR_TILT_DOWN, 4 MIRROR_TILT_LEFT, 3 MIRROR_TILT_RIGHT, 0 MIRROR_TILT_STOP, 2 MIRROR_TILT_UP |
| VCLEFT_swcLeftPressed | `5\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 1; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_frontSeatTrackBack | `8\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_swcRightTiltLeft | `8\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 1; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_frontSeatTrackForward | `10\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_swcRightTiltRight | `10\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 1; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_frontSeatTiltDown | `12\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_swcRightPressed | `12\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 1; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_frontSeatTiltUp | `14\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_swcLeftTiltLeft | `14\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 1; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_frontSeatLiftDown | `16\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_swcLeftScrollTicks | `16\|6@1-` | 1 | 0 | -32 to 31 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_frontSeatLiftUp | `18\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_frontSeatBackrestBack | `20\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_frontSeatBackrestForward | `22\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_frontSeatLumbarDown | `24\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_swcRightScrollTicks | `24\|6@1-` | 1 | 0 | -32 to 31 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_frontSeatLumbarUp | `26\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_frontSeatLumbarIn | `28\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_frontSeatLumbarOut | `30\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_btnWindowSwPackUpLF | `32\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowUpLR | `32\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_btnWindowAutoUpLR | `33\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_btnWindowSwPackAutoUpLF | `33\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowDownLR | `34\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_btnWindowSwPackDownLF | `34\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowAutoDownLR | `35\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_btnWindowSwPackAutoDownLF | `35\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_2RowSeatReclineSwitch | `36\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_btnWindowSwPackUpLR | `36\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_2RowSeatCenterSwitch | `37\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_btnWindowSwPackAutoUpLR | `37\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_2RowSeatLeftFoldFlatSwitc | `38\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_btnWindowSwPackDownLR | `38\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_2RowSeatRightFoldFlatSwit | `39\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_btnWindowSwPackAutoDownLR | `39\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_2RowSeatBothFoldFlatSwitc | `40\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_btnWindowSwPackUpRF | `40\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowSwPackAutoUpRF | `41\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_swcLeftDoublePress | `41\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_btnWindowSwPackDownRF | `42\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_swcRightDoublePress | `42\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_btnWindowSwPackAutoDownRF | `43\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowSwPackUpRR | `44\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowSwPackAutoUpRR | `45\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowSwPackDownRR | `46\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowSwPackAutoDownRR | `47\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_frontBuckleSwitch | `48\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_frontOccupancySwitch | `50\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_rearLeftBuckleSwitch | `52\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_rearCenterOccupancySwitch | `54\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_rearLeftOccupancySwitch | `56\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_rearRightOccupancySwitch | `58\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |
| VCLEFT_brakePressed | `60\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_rearHVACButtonPressed | `61\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_rearCenterBuckleSwitch | `62\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 3 SWITCH_FAULT, 1 SWITCH_OFF, 2 SWITCH_ON, 0 SWITCH_SNA |

</details>

### 0x321 (801) ID321VCFRONT_sensors

8 bytes, every 1000 ms, sender in the file: VehicleBus.

<details><summary>9 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCFRONT_tempCoolantBatInlet | `0\|10@1+` | 0.125 | -40 | -40 to 85 | C | 1023 SNA; Battery Coolant Temp |
| VCFRONT_tempCoolantPTInlet | `10\|11@1+` | 0.125 | -40 | -40 to 200 | C | 2047 SNA; Powertrain Coolant Temp |
| VCFRONT_coolantLevel | `21\|1@1+` | 1 | 0 | 0 to 1 |  | 1 FILLED, 0 NOT_OK |
| VCFRONT_brakeFluidLevel | `22\|2@1+` | 1 | 0 | 0 to 2 |  | 1 LOW, 2 NORMAL, 0 SNA |
| VCFRONT_tempAmbient | `24\|8@1+` | 0.5 | -40 | -40 to 80 | C | 0 SNA |
| VCFRONT_washerFluidLevel | `32\|2@1+` | 1 | 0 | 0 to 2 |  | 1 LOW, 2 NORMAL, 0 SNA |
| VCFRONT_tempAmbientFiltered | `40\|8@1+` | 0.5 | -40 | -40 to 80 | C | 0 SNA; Outside Temperature |
| VCFRONT_battSensorIrrational | `48\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_ptSensorIrrational | `49\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x301 (769) ID301VCFRONT_info

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>21 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCFRONT_infoIndex | `0\|8@1+` | 1 | 0 | 0 to 255 |  | selects which signals the frame carries; 13 BC_INFO_APP_CRC, 17 BC_INFO_APP_GITHASH, 15 BC_INFO_BOOTLOADER_CRC, 18 BC_INFO_BOOTLOADER_GITHASH, 14 BC_INFO_BOOTLOADER_SVN, 10 BC_INFO_BUILD_HWID_COMPONENTID, 0 BC_INFO_DEPRECATED_0, 1 BC_INFO_DEPRECATED_1, ... |
| VCFRONT_infoAppCrc | `8\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when VCFRONT_infoIndex = 13 |
| VCFRONT_infoAppGitHash | `8\|56@1+` | 1 | 0 | 0 to 72057600000000000 |  | only when VCFRONT_infoIndex = 17 |
| VCFRONT_infoBootGitHash | `8\|56@1+` | 1 | 0 | 0 to 72057600000000000 |  | only when VCFRONT_infoIndex = 18 |
| VCFRONT_infoBootUdsProtoVersion | `8\|16@1+` | 1 | 0 | 0 to 65535 |  | only when VCFRONT_infoIndex = 20 |
| VCFRONT_infoBuildType | `8\|3@1+` | 1 | 0 | 0 to 4 |  | only when VCFRONT_infoIndex = 10; 2 INFO_LOCAL_BUILD, 4 INFO_MFG_BUILD, 1 INFO_PLATFORM_BUILD, 3 INFO_TRACEABLE_CI_BUILD, 0 INFO_UNKNOWN_BUILD |
| VCFRONT_infoPcbaId | `8\|8@1+` | 1 | 0 | 0 to 255 |  | only when VCFRONT_infoIndex = 11 |
| VCFRONT_infoPlatformType | `8\|8@1+` | 1 | 0 | 0 to 255 |  | only when VCFRONT_infoIndex = 19 |
| VCFRONT_infoAssemblyId | `16\|8@1+` | 1 | 0 | 0 to 255 |  | only when VCFRONT_infoIndex = 11; 1 ASSEMBLY1, 255 ASSEMBLY_SNA |
| VCFRONT_infoBuildConfigId | `16\|16@1+` | 1 | 0 | 0 to 65535 |  | only when VCFRONT_infoIndex = 10 |
| VCFRONT_infoBootCrc | `24\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when VCFRONT_infoIndex = 20 |
| VCFRONT_infoUsageId | `24\|16@1+` | 1 | 0 | 0 to 65535 |  | only when VCFRONT_infoIndex = 11 |
| VCFRONT_hcmlAppCRC | `32\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when VCFRONT_infoIndex = 16 |
| VCFRONT_hcmrAppCRC | `32\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when VCFRONT_infoIndex = 23 |
| VCFRONT_infoHardwareId | `32\|16@1+` | 1 | 0 | 0 to 65535 |  | only when VCFRONT_infoIndex = 10 |
| VCFRONT_infoSubcomponent3 | `32\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when VCFRONT_infoIndex = 24 |
| VCFRONT_infoSubcomponent4 | `32\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when VCFRONT_infoIndex = 31 |
| VCFRONT_infoSubcomponent5 | `32\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when VCFRONT_infoIndex = 32 |
| VCFRONT_infoSubcomponent6 | `32\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when VCFRONT_infoIndex = 33 |
| VCFRONT_infoSubUsageId | `40\|16@1+` | 1 | 0 | 0 to 65535 |  | only when VCFRONT_infoIndex = 11 |
| VCFRONT_infoComponentId | `48\|16@1+` | 1 | 0 | 0 to 65535 |  | only when VCFRONT_infoIndex = 10 |

</details>

### 0x201 (513) ID201VCFRONT_loggingAndVitals10Hz

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>48 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCFRONT_loggingAndVitals10HzInde | `0\|3@1+` | 1 | 0 | 0 to 7 |  | selects which signals the frame carries; 7 END, 3 EXV_FLOW, 5 EXV_FLOW_TARGET, 6 EXV_STATE, 4 HP_STATE, 2 STATES_AND_SENSORS, 0 TARGETS_AND_ACTUALS_0, 1 TARGETS_SENSORS_AND_ACTUALS_1 |
| VCFRONT_chillerExvFlow | `3\|10@1+` | 0.1 | 0 | 0 to 100 | % | only when VCFRONT_loggingAndVitals10HzInde = 3 |
| VCFRONT_chillerExvFlowTarget | `3\|10@1+` | 0.1 | 0 | 0 to 100 | % | only when VCFRONT_loggingAndVitals10HzInde = 5 |
| VCFRONT_chillerExvState | `3\|4@1+` | 1 | 0 | 0 to 9 |  | only when VCFRONT_loggingAndVitals10HzInde = 6; 8 CALIB_CLOSE, 9 CALIB_CLOSE_OVERDRIVE, 4 FAULTED, 2 INIT_CLOSE, 1 INIT_OPEN, 6 OVERDRIVING_SHUT, 3 READY, 7 READY_SHUT, ... |
| VCFRONT_hpHighSideHX | `3\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_loggingAndVitals10HzInde = 4; 3 BOTH, 2 CC, 1 LCC, 0 NONE |
| VCFRONT_pumpBatteryRPMActual | `3\|10@1+` | 10 | 0 | 0 to 10000 | rpm | only when VCFRONT_loggingAndVitals10HzInde = 0; 1023 SNA |
| VCFRONT_tempRefrigDischarge | `3\|11@1+` | 0.125 | -40 | -40 to 150 | C | only when VCFRONT_loggingAndVitals10HzInde = 2; 2047 SNA |
| VCFRONT_hpLowSideHX | `5\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_loggingAndVitals10HzInde = 4; 3 BOTH, 1 CHILLER, 2 EVAP, 0 NONE |
| VCFRONT_activeLouverOpenPosTarg | `8\|7@1+` | 1 | 0 | 0 to 100 | % | only when VCFRONT_loggingAndVitals10HzInde = 1 |
| VCFRONT_evapExvState | `8\|4@1+` | 1 | 0 | 0 to 9 |  | only when VCFRONT_loggingAndVitals10HzInde = 6; 8 CALIB_CLOSE, 9 CALIB_CLOSE_OVERDRIVE, 4 FAULTED, 2 INIT_CLOSE, 1 INIT_OPEN, 6 OVERDRIVING_SHUT, 3 READY, 7 READY_SHUT, ... |
| VCFRONT_hpDominantLoad | `8\|3@1+` | 1 | 0 | 0 to 6 |  | only when VCFRONT_loggingAndVitals10HzInde = 4; 5 CC, 2 CHILLER, 1 EVAP, 6 HIGH_BOTH, 4 LCC, 3 LOW_BOTH, 0 NONE |
| VCFRONT_hpBlendType | `11\|2@1+` | 1 | 0 | 0 to 2 |  | only when VCFRONT_loggingAndVitals10HzInde = 4; 2 HP_FULL, 0 HP_NONE, 1 HP_PARTIAL |
| VCFRONT_recircExvState | `12\|4@1+` | 1 | 0 | 0 to 9 |  | only when VCFRONT_loggingAndVitals10HzInde = 6; 8 CALIB_CLOSE, 9 CALIB_CLOSE_OVERDRIVE, 4 FAULTED, 2 INIT_CLOSE, 1 INIT_OPEN, 6 OVERDRIVING_SHUT, 3 READY, 7 READY_SHUT, ... |
| VCFRONT_evapExvFlow | `13\|10@1+` | 0.1 | 0 | 0 to 100 | % | only when VCFRONT_loggingAndVitals10HzInde = 3 |
| VCFRONT_evapExvFlowTarget | `13\|10@1+` | 0.1 | 0 | 0 to 100 | % | only when VCFRONT_loggingAndVitals10HzInde = 5 |
| VCFRONT_hpQuietModeEnabled | `13\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCFRONT_loggingAndVitals10HzInde = 4 |
| VCFRONT_pumpPowertrainRPMActual | `13\|10@1+` | 10 | 0 | 0 to 10000 | rpm | only when VCFRONT_loggingAndVitals10HzInde = 0; 1023 SNA |
| VCFRONT_hpCabinLoadType | `14\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_loggingAndVitals10HzInde = 4; 1 CC, 3 EVAP, 0 NONE, 2 REHEAT |
| VCFRONT_activeLouverOpenPos | `16\|7@1+` | 1 | 0 | 0 to 100 | % | only when VCFRONT_loggingAndVitals10HzInde = 1 |
| VCFRONT_fanDemand | `16\|7@1+` | 1 | 0 | 0 to 100 | % | only when VCFRONT_loggingAndVitals10HzInde = 2 |
| VCFRONT_hpBatteryLoadType | `16\|2@1+` | 1 | 0 | 0 to 2 |  | only when VCFRONT_loggingAndVitals10HzInde = 4; 2 BATT_COOL, 1 BATT_HEAT, 0 NONE |
| VCFRONT_lccExvState | `16\|4@1+` | 1 | 0 | 0 to 9 |  | only when VCFRONT_loggingAndVitals10HzInde = 6; 8 CALIB_CLOSE, 9 CALIB_CLOSE_OVERDRIVE, 4 FAULTED, 2 INIT_CLOSE, 1 INIT_OPEN, 6 OVERDRIVING_SHUT, 3 READY, 7 READY_SHUT, ... |
| VCFRONT_hpReqCoolantMode | `18\|3@1+` | 1 | 0 | 0 to 4 |  | only when VCFRONT_loggingAndVitals10HzInde = 4; 4 AMBIENT_SOURCE, 0 ANY, 3 PARALLEL, 2 SERIES_BYPASS, 1 SERIES_NO_BYPASS |
| VCFRONT_cclExvState | `20\|4@1+` | 1 | 0 | 0 to 9 |  | only when VCFRONT_loggingAndVitals10HzInde = 6; 8 CALIB_CLOSE, 9 CALIB_CLOSE_OVERDRIVE, 4 FAULTED, 2 INIT_CLOSE, 1 INIT_OPEN, 6 OVERDRIVING_SHUT, 3 READY, 7 READY_SHUT, ... |
| VCFRONT_ccrExvState | `24\|4@1+` | 1 | 0 | 0 to 9 |  | only when VCFRONT_loggingAndVitals10HzInde = 6; 8 CALIB_CLOSE, 9 CALIB_CLOSE_OVERDRIVE, 4 FAULTED, 2 INIT_CLOSE, 1 INIT_OPEN, 6 OVERDRIVING_SHUT, 3 READY, 7 READY_SHUT, ... |
| VCFRONT_compressorState | `24\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_loggingAndVitals10HzInde = 2; 3 FAULT, 1 READY, 2 RUNNING, 0 STANDBY |
| VCFRONT_radiatorFanRPMActual | `24\|10@1+` | 10 | 0 | 0 to 10000 | rpm | only when VCFRONT_loggingAndVitals10HzInde = 0; 1023 SNA |
| VCFRONT_recircExvFlow | `24\|10@1+` | 0.1 | 0 | 0 to 100 | % | only when VCFRONT_loggingAndVitals10HzInde = 3 |
| VCFRONT_recircExvFlowTarget | `24\|10@1+` | 0.1 | 0 | 0 to 100 | % | only when VCFRONT_loggingAndVitals10HzInde = 5 |
| VCFRONT_tempRefrigLiquid | `24\|11@1+` | 0.125 | -40 | -40 to 150 | C | only when VCFRONT_loggingAndVitals10HzInde = 1; 2047 SNA |
| VCFRONT_compDemandEvap | `26\|7@1+` | 1 | 0 | 0 to 100 | % | only when VCFRONT_loggingAndVitals10HzInde = 2 |
| VCFRONT_exvState | `33\|4@1+` | 1 | 0 | 0 to 9 |  | only when VCFRONT_loggingAndVitals10HzInde = 2; 8 CALIB_CLOSE, 9 CALIB_CLOSE_OVERDRIVE, 4 FAULTED, 2 INIT_CLOSE, 1 INIT_OPEN, 6 OVERDRIVING_SHUT, 3 READY, 7 READY_SHUT, ... |
| VCFRONT_lccExvFlow | `34\|10@1+` | 0.1 | 0 | 0 to 100 | % | only when VCFRONT_loggingAndVitals10HzInde = 3 |
| VCFRONT_lccExvFlowTarget | `34\|10@1+` | 0.1 | 0 | 0 to 100 | % | only when VCFRONT_loggingAndVitals10HzInde = 5 |
| VCFRONT_tempSuperheatActual | `34\|10@1+` | 0.1 | -20 | -20 to 80 | C | only when VCFRONT_loggingAndVitals10HzInde = 0; 1023 SNA |
| VCFRONT_solenoidEvapState | `37\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_loggingAndVitals10HzInde = 2; 2 CLOSED, 3 FAULTED, 1 OPENED, 0 UNDEFINED |
| VCFRONT_compDemandChiller | `39\|7@1+` | 1 | 0 | 0 to 100 | % | only when VCFRONT_loggingAndVitals10HzInde = 2 |
| VCFRONT_pressureRefrigLiquid | `40\|8@1+` | 0.125 | 0 | 0 to 31.75 | bar | only when VCFRONT_loggingAndVitals10HzInde = 1; 255 SNA |
| VCFRONT_cclExvFlow | `44\|10@1+` | 0.1 | 0 | 0 to 100 | % | only when VCFRONT_loggingAndVitals10HzInde = 3 |
| VCFRONT_cclExvFlowTarget | `44\|10@1+` | 0.1 | 0 | 0 to 100 | % | only when VCFRONT_loggingAndVitals10HzInde = 5 |
| VCFRONT_tempSuperheatTarget | `44\|10@1+` | 0.1 | 0 | 0 to 60 | C | only when VCFRONT_loggingAndVitals10HzInde = 0 |
| VCFRONT_pressureRefrigSuctionVit | `46\|7@1+` | 0.125 | 0 | 0 to 11.5 | bar | only when VCFRONT_loggingAndVitals10HzInde = 2; 127 SNA |
| VCFRONT_tempSuperheatActFiltered | `48\|8@1-` | 0.25 | 26.5 | -5 to 58 | C | only when VCFRONT_loggingAndVitals10HzInde = 1 |
| VCFRONT_pressureRefrigDischargeV | `53\|8@1+` | 0.125 | 0 | 0 to 31.75 | bar | only when VCFRONT_loggingAndVitals10HzInde = 2; 255 SNA |
| VCFRONT_ccrExvFlow | `54\|10@1+` | 0.1 | 0 | 0 to 100 | % | only when VCFRONT_loggingAndVitals10HzInde = 3 |
| VCFRONT_ccrExvFlowTarget | `54\|10@1+` | 0.1 | 0 | 0 to 100 | % | only when VCFRONT_loggingAndVitals10HzInde = 5 |
| VCFRONT_exvFlowTarget | `54\|10@1+` | 0.1 | 0 | 0 to 100 | % | only when VCFRONT_loggingAndVitals10HzInde = 0 |
| VCFRONT_coolantValveMode | `61\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_loggingAndVitals10HzInde = 2; 3 AMBIENT_SOURCE, 2 BLEND, 1 PARALLEL, 0 SERIES |

</details>

### 0x261 (609) ID261_12vBattStatus

8 bytes, every 100 ms, sender in the file: VehicleBus.

<details><summary>29 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCFRONT_12VBatteryStatusIndex | `0\|2@1+` | 1 | 0 |  |  | selects which signals the frame carries |
| v12vBattAH261 | `2\|14@1-` | 0.005 | 0 | -40.96 to 40.955 | Ah | only when VCFRONT_12VBatteryStatusIndex = 2; 12V Battery Capacity |
| VCFRONT_voltageProfile | `2\|2@1+` | 1 | 0 |  |  | only when VCFRONT_12VBatteryStatusIndex = 0; 0 CHARGE, 1 FLOAT, 2 REDUCED_FLOAT, 3 ALWAYS_CLOSED_CONTACTORS |
| VCFRONT_IBSFault | `2\|1@1+` | 1 | 0 |  |  | only when VCFRONT_12VBatteryStatusIndex = 1 |
| VCFRONT_batterySupportRequest | `3\|1@1+` | 1 | 0 |  |  | only when VCFRONT_12VBatteryStatusIndex = 1 |
| VCFRONT_batterySMState | `4\|4@1+` | 1 | 0 |  |  | only when VCFRONT_12VBatteryStatusIndex = 1; 0 INIT, 1 CHARGE, 2 DISCHARGE, 3 STANDBY, 4 RESISTANCE_ESTIMATION, 5 OTA_STANDBY, 6 DISCONNECTED_BATTERY_TEST, 7 SHORTED_CELL_TEST, ... |
| VCFRONT_12VOverchargeCounter | `4\|4@1+` | 1 | 0 |  |  | only when VCFRONT_12VBatteryStatusIndex = 0 |
| VCFRONT_targetCurrent | `8\|8@1+` | 0.125 | 0 | 0 to 31.875 | A | only when VCFRONT_12VBatteryStatusIndex = 1 |
| VCFRONT_voltageDropCounter | `8\|4@1+` | 1 | 0 |  |  | only when VCFRONT_12VBatteryStatusIndex = 0 |
| VCFRONT_isVehicleSupported | `12\|1@1+` | 1 | 0 |  |  | only when VCFRONT_12VBatteryStatusIndex = 0 |
| VCFRONT_shortedCellFaultCounter | `13\|3@1+` | 1 | 0 |  |  | only when VCFRONT_12VBatteryStatusIndex = 0 |
| v12vBattCurrent261 | `16\|16@1-` | 0.005 | 0 | -163.84 to 163.835 | A | only when VCFRONT_12VBatteryStatusIndex = 0; 12V Battery Current |
| VCFRONT_IBSCurrent | `16\|16@1-` | 0.005 | 0 | -163.84 to 163.835 | A | only when VCFRONT_12VBatteryStatusIndex = 1 |
| v12vBattTemp261 | `16\|16@1-` | 0.01 | 0 | -327.68 to 327.67 | C | only when VCFRONT_12VBatteryStatusIndex = 2; 12V Battery Temp |
| VCFRONT_silentWakeIBSCurrent | `32\|12@1-` | 0.1 | -204.7 | -409.5 to 2.8421709430404e-14 | mA | only when VCFRONT_12VBatteryStatusIndex = 0 |
| v12vBattVoltage261 | `32\|12@1+` | 0.00544368 | 0 | 0 to 22.2918696 | V | only when VCFRONT_12VBatteryStatusIndex = 1; 12V Battery Voltage |
| VCFRONT_12VBatteryTargetVoltage | `32\|10@1+` | 0.01 | 9 | 9 to 19.23 | V | only when VCFRONT_12VBatteryStatusIndex = 2 |
| VCFRONT_firstChargeOTA | `44\|1@1+` | 1 | 0 |  |  | only when VCFRONT_12VBatteryStatusIndex = 0 |
| VCFRONT_PCSMia | `44\|1@1+` | 1 | 0 |  |  | only when VCFRONT_12VBatteryStatusIndex = 1 |
| VCFRONT_firstChargePOR | `45\|1@1+` | 1 | 0 |  |  | only when VCFRONT_12VBatteryStatusIndex = 0 |
| VCFRONT_chargeNeeded | `45\|1@1+` | 1 | 0 |  |  | only when VCFRONT_12VBatteryStatusIndex = 1 |
| VCFRONT_good12VforUpdate | `46\|1@1+` | 1 | 0 |  |  |  |
| VCFRONT_LVLoadRequest | `47\|1@1+` | 1 | 0 |  |  |  |
| VCFRONT_voltageFloorReachedCount | `48\|4@1+` | 1 | 0 |  |  | only when VCFRONT_12VBatteryStatusIndex = 0 |
| VCFRONT_reverseBatteryFault | `48\|1@1+` | 1 | 0 |  |  | only when VCFRONT_12VBatteryStatusIndex = 1 |
| VCFRONT_LVBatterySupported | `49\|1@1+` | 1 | 0 |  |  | only when VCFRONT_12VBatteryStatusIndex = 1 |
| VCFRONT_LVBatteryDisconnected | `50\|1@1+` | 1 | 0 |  |  | only when VCFRONT_12VBatteryStatusIndex = 1 |
| VCFRONT_12VBatteryStatusCounter | `52\|4@1+` | 1 | 0 |  |  |  |
| VCFRONT_12VBatteryStatusChecksum | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x405 (1029) ID405VIN

8 bytes, every 205 ms, sender in the file: VehicleBus.

<details><summary>4 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| mux405 | `0\|8@1+` | 1 | 0 | 0 to 255 |  | selects which signals the frame carries |
| VINB405 | `8\|56@1+` | 1 | 0 | 0 to 72057600000000000 |  | only when mux405 = 17; VIN3, last 7 of VIN (ASCII) |
| VINC405 | `8\|56@1+` | 1 | 0 | 0 to 72057600000000000 |  | only when mux405 = 18; VIN2, part two of VIN (ASCII) |
| VINA405 | `8\|56@1+` | 1 | 0 | 0 to 72057600000000000 |  | only when mux405 = 16; VIN1, four zeros then first 3 characters of VIN |

</details>

### 0x3B6 (950) ID3B6odometer

4 bytes, every 1000 ms, sender in the file: VehicleBus.

<details><summary>1 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| Odometer3B6 | `0\|32@1+` | 0.001 | 0 | 0 to 4294970 | KM | 4294967 SNA; Odometer |

</details>

### 0x31F (799) ID31FTPMSsensors

8 bytes, every 1000 ms, sender in the file: ChassisBus.

<details><summary>8 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| TPMSFLpressure31F | `0\|8@1+` | 0.025 | 0 | 0 to 6.375 | bar |  |
| TPMSFLtemp31F | `8\|8@1+` | 1 | -40 | -40 to 215 | C |  |
| TPMSFRpressure31F | `16\|8@1+` | 0.025 | 0 | 0 to 6.375 | bar |  |
| TPMSFRtemp31F | `24\|8@1+` | 1 | -40 | -40 to 215 | C |  |
| TPMSRLpressure31F | `32\|8@1+` | 0.025 | 0 | 0 to 6.375 | bar |  |
| TPMSRLtemp31F | `40\|8@1+` | 1 | -40 | -40 to 215 | C |  |
| TPMSRRpressure31F | `48\|8@1+` | 0.025 | 0 | 0 to 6.375 | bar |  |
| TPMSRRtemp31F | `56\|8@1+` | 1 | -40 | -40 to 215 | C |  |

</details>

### 0x7FF (2047) ID7FFcarConfig

8 bytes, every 100 ms, sender in the file: VehicleBus.

<details><summary>73 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| GTW_carConfigMultiplexer | `0\|8@1+` | 1 | 0 | 0 to 255 |  | selects which signals the frame carries |
| GTW_birthday | `8\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when GTW_carConfigMultiplexer = 4 |
| GTW_deliveryStatus | `8\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 1; 1 DELIVERED, 0 NOT_DELIVERED |
| GTW_mapRegion | `8\|4@1+` | 1 | 0 | 0 to 10 |  | only when GTW_carConfigMultiplexer = 3; 4 AU, 3 CN, 1 EU, 9 HK, 5 JP, 7 KR, 8 ME, 10 MO, ... |
| GTW_epasType | `9\|1@1+` | 1 | 0 |  |  | only when GTW_carConfigMultiplexer = 1; 0 MANDO_VGR69_GEN3 |
| GTW_frontSeatHeaters | `9\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 1 KONGSBERG_LOW_POWER, 0 NONE |
| GTW_drivetrainType | `10\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 1; 1 AWD, 0 RWD |
| GTW_rearSeatHeaters | `10\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 1 KONGSBERG_LOW_POWER, 0 NONE |
| GTW_rightHandDrive | `11\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 1; 0 LEFT, 1 RIGHT |
| GTW_tpmsType | `11\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 0 CONTI_2, 1 TESLA_BLE |
| GTW_performancePackage | `12\|3@1+` | 1 | 0 | 0 to 3 |  | only when GTW_carConfigMultiplexer = 3; 0 BASE, 3 BASE_PLUS, 4 BASE_PLUS_AWD, 2 LUDICROUS, 1 PERFORMANCE |
| GTW_rearLightType | `12\|2@1+` | 1 | 0 | 0 to 2 |  | only when GTW_carConfigMultiplexer = 1; 1 EU_CN, 2 GLOBAL, 0 NA |
| GTW_homelinkType | `13\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 1 HOMELINK_V_OPT_2, 0 NONE |
| GTW_headlamps | `14\|2@1+` | 1 | 0 | 0 to 2 |  | only when GTW_carConfigMultiplexer = 1; 0 BASE, 1 PREMIUM |
| GTW_vdcType | `14\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 0 BOSCH_VDC, 1 TESLA_VDC |
| GTW_towPackage | `15\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 3; 0 NONE, 1 TESLA_REV1 |
| GTW_xcpIbst | `15\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 0 FALSE, 1 TRUE |
| GTW_country | `16\|16@1+` | 1 | 0 | 0 to 65535 |  | only when GTW_carConfigMultiplexer = 1 |
| GTW_xcpESP | `16\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 0 FALSE, 1 TRUE |
| GTW_coolantPumpType | `17\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 3; 0 DUAL, 1 SINGLE_PUMP_BATT |
| GTW_memoryMirrors | `17\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 0 NOT_INSTALLED, 1 SMR |
| GTW_chassisType | `18\|3@1+` | 1 | 0 | 0 to 4 |  | only when GTW_carConfigMultiplexer = 3; 2 MODEL_3_CHASSIS, 0 MODEL_S_CHASSIS, 1 MODEL_X_CHASSIS, 3 MODEL_Y_CHASSIS; Model |
| GTW_powerSteeringColumn | `18\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 0 NOT_INSTALLED, 1 TK |
| GTW_frontFogLamps | `20\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 1 INSTALLED, 0 NOT_INSTALLED |
| GTW_airSuspension | `22\|2@1+` | 1 | 0 | 0 to 2 |  | only when GTW_carConfigMultiplexer = 3; 0 NONE, 2 TESLA_ADAPTIVE, 1 TESLA_STANDARD |
| GTW_lumbarECUType | `23\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 1 ALFMEIER, 0 NONE |
| GTW_passengerOccupancySensorType | `24\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 3; 0 OCS, 1 RESISTIVE_PAD |
| GTW_autopilotCameraType | `26\|1@1+` | 1 | 0 |  |  | only when GTW_carConfigMultiplexer = 3; 0 RCCB_CAMERAS |
| GTW_auxParkLamps | `26\|2@1+` | 1 | 0 | 0 to 3 |  | only when GTW_carConfigMultiplexer = 2; 2 EU, 0 NA_BASE, 1 NA_PREMIUM, 3 NONE |
| GTW_connectivityPackage | `27\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 3; 0 BASE, 1 PREMIUM |
| GTW_plcSupportType | `28\|2@1+` | 1 | 0 | 0 to 2 |  | only when GTW_carConfigMultiplexer = 3; 2 NATIVE_CHARGE_PORT, 0 NONE, 1 ONBOARD_ADAPTER |
| GTW_hvacPanelVaneType | `29\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 1 CONVERGENT_V1, 0 PARALLEL_V1 |
| GTW_audioType | `30\|2@1+` | 1 | 0 | 0 to 2 |  | only when GTW_carConfigMultiplexer = 3; 0 BASE, 2 BASE_WITH_PREMIUM200, 1 PREMIUM |
| GTW_cabinPTCHeaterType | `31\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 0 BORGWARNER, 1 NONE |
| GTW_eBuckConfig | `32\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 1 DEV_BUCK, 0 NONE |
| GTW_packEnergy | `32\|5@1+` | 1 | 0 | 0 to 2 |  | only when GTW_carConfigMultiplexer = 3; 3 PACK_100_KWH, 0 PACK_50_KWH, 2 PACK_62_KWH, 1 PACK_74_KWH, 4 PACK_75_KWH; Battery Pack Size |
| GTW_tireType | `32\|5@1+` | 1 | 0 | 0 to 21 |  | only when GTW_carConfigMultiplexer = 1; 4 CONTI_ALL_SEASON_19, 17 GOODYEAR_ALL_SEASON_20, 3 HANKOOK_SUMMER_19, 1 MICHELIN_ALL_SEASON_18, 19 MICHELIN_ALL_SEASON_21, 2 MICHELIN_SUMMER_18, 5 MICHELIN_SUMMER_20, 18 PIRELLI_SUMMER_21, ... |
| GTW_windshieldType | `33\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 1 EASTMAN_ACOUSTIC, 0 SEKISUI_ACOUSTIC |
| GTW_activeHighBeam | `34\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 1 ACTIVE, 0 NOT_ACTIVE |
| GTW_airbagCutoffSwitch | `35\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 0 CUTOFF_SWITCH_DISABLED, 1 CUTOFF_SWITCH_ENABLED |
| GTW_intrusionSensorType | `36\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 0 NOT_INSTALLED, 1 VODAFONE |
| GTW_frontSeatReclinerHardware | `37\|2@1+` | 1 | 0 | 0 to 3 |  | only when GTW_carConfigMultiplexer = 3; 3 LEFT_RIGHT_SEAT_REDUCED_RANGE, 2 LEFT_SEAT_REDUCED_RANGE, 1 RIGHT_SEAT_REDUCED_RANGE, 0 STANDARD_RANGE |
| GTW_spoilerType | `37\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 0 NOT_INSTALLED, 1 PASSIVE |
| GTW_rearGlassType | `38\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 0 NX, 1 TSA5_NOPET |
| GTW_brakeLineSwitchType | `39\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 3; 0 DI_VC_SHARED, 1 VC_ONLY |
| GTW_rearFogLamps | `39\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 1 INSTALLED, 0 NOT_INSTALLED |
| GTW_dasHw | `40\|3@1+` | 1 | 0 | 3 to 4 |  | only when GTW_carConfigMultiplexer = 1; 3 PARKER_PASCAL_2_5, 4 TESLA_AP3 |
| GTW_eCallEnabled | `40\|2@1+` | 1 | 0 | 0 to 2 |  | only when GTW_carConfigMultiplexer = 4; 0 DISABLED, 1 ENABLED_OHC_SOS, 2 ENABLED_UI_SOS |
| GTW_espValveType | `40\|2@1+` | 1 | 0 | 0 to 2 |  | only when GTW_carConfigMultiplexer = 3; 0 UNKNOWN, 1 VALVE_TYPE_1, 2 VALVE_TYPE_2 |
| GTW_roofType | `40\|1@1+` | 1 | 0 | 1 to 1 |  | only when GTW_carConfigMultiplexer = 2; 1 FIXED_GLASS, 0 METAL, 2 PANORAMIC |
| GTW_autopilot | `42\|3@1+` | 1 | 0 | 0 to 4 |  | only when GTW_carConfigMultiplexer = 2; 4 BASIC, 2 ENHANCED, 1 HIGHWAY, 0 NONE, 3 SELF_DRIVING |
| GTW_softRange | `42\|3@1+` | 1 | 0 | 0 to 2 |  | only when GTW_carConfigMultiplexer = 3; 1 RANGE_220_MILES, 2 RANGE_93_MILES, 0 STANDARD |
| GTW_passengerAirbagType | `43\|2@1+` | 1 | 0 | 0 to 2 |  | only when GTW_carConfigMultiplexer = 4; 2 EUROW, 0 FULL_SUPPRESSION, 1 SAFETY_VENT |
| GTW_refrigerantType | `45\|2@1+` | 1 | 0 | 0 to 2 |  | only when GTW_carConfigMultiplexer = 3; 0 Default, 2 R1234YF, 1 R134A |
| GTW_superchargingAccess | `45\|2@1+` | 1 | 0 | 0 to 2 |  | only when GTW_carConfigMultiplexer = 2; 1 ALLOWED, 0 NOT_ALLOWED, 2 PAY_AS_YOU_GO |
| GTW_compressorType | `46\|2@1+` | 1 | 0 | 0 to 3 |  | only when GTW_carConfigMultiplexer = 4; 2 DENSO_41CC_11K, 1 DENSO_41CC_8K, 0 HANON_33CC |
| GTW_headlightLevelerType | `47\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 3; 1 GEN1, 0 NONE |
| GTW_efficiencyPackage | `48\|3@1+` | 1 | 0 | 0 to 5 |  | only when GTW_carConfigMultiplexer = 4; 0 DEFAULT, 2 M3_LR_2020, 3 M3_LR_PERFORMANCE_2020, 1 M3_SR_PLUS_2020 |
| GTW_exteriorColor | `48\|3@1+` | 1 | 0 | 0 to 6 |  | only when GTW_carConfigMultiplexer = 2; 5 DEEP_BLUE, 3 MIDNIGHT_SILVER, 6 PEARL_WHITE, 0 RED_MULTICOAT, 2 SILVER_METALLIC, 1 SOLID_BLACK |
| GTW_restraintsHardwareType | `48\|8@1+` | 1 | 0 | 21 to 163 |  | only when GTW_carConfigMultiplexer = 1; 22 EUROW_ECALL_M3, 33 EUROW_ECALL_MY, 23 EUROW_NO_ECALL_M3, 34 EUROW_NO_ECALL_MY, 21 NA_M3, 32 NA_MY, 31 NA_MY_OLD |
| GTW_wheelType | `48\|7@1+` | 1 | 0 | 0 to 20 |  | only when GTW_carConfigMultiplexer = 3; 4 GEMINI_19_SQUARE, 5 GEMINI_19_STAGGERED, 0 PINWHEEL_18, 18 PINWHEEL_18_CAP_KIT, 1 STILETTO_19, 2 STILETTO_20, 14 STILETTO_20_DARK_SQUARE, 3 STILETTO_20_DARK_STAGGERED, ... |
| GTW_numberHVILNodes | `51\|2@1+` | 1 | 0 | 2 to 3 |  | only when GTW_carConfigMultiplexer = 2; 0 HVIL_NODES_0, 1 HVIL_NODES_1, 2 HVIL_NODES_2, 3 HVIL_NODES_3, 4 HVIL_NODES_4, 5 HVIL_NODES_5 |
| GTW_steeringColumnMotorType | `52\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 4; 0 BOSCH, 1 JE |
| GTW_pedestrianWarningSound | `54\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 0 NONE, 1 SPEAKER |
| GTW_radarHeaterType | `55\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 3; 1 BECKER_THIN_3M, 0 NONE |
| GTW_steeringColumnUJointType | `55\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 0 B_SAMPLE_PHASING, 1 C_SAMPLE_PHASING |
| GTW_bPillarNFCParam | `56\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 0 MODEL_3, 1 MODEL_Y |
| GTW_immersiveAudio | `56\|2@1+` | 1 | 0 | 0 to 2 |  | only when GTW_carConfigMultiplexer = 3; 1 BASE, 0 DISABLED, 2 PREMIUM |
| GTW_interiorLighting | `57\|2@1+` | 1 | 0 | 0 to 2 |  | only when GTW_carConfigMultiplexer = 2; 0 BASE, 1 PREMIUM, 2 PREMIUM_NO_POCKET_LIGHT |
| GTW_brakeHWType | `59\|2@1+` | 1 | 0 | 0 to 3 |  | only when GTW_carConfigMultiplexer = 2; 1 BREMBO_LARGE_P42_BREMBO_44MOC, 3 BREMBO_LARGE_P42_BREMBO_LARGE_44MOC, 2 BREMBO_LARGE_P42_MANDO_43MOC, 0 BREMBO_P42_MANDO_43MOC |
| GTW_frontSeatType | `60\|3@1+` | 1 | 0 | 0 to 4 |  | only when GTW_carConfigMultiplexer = 3; 0 BASE_TESLA, 3 PREMIUM_L_TESLA_R_YANFENG, 2 PREMIUM_L_YANFENG_R_TESLA, 1 PREMIUM_TESLA, 4 PREMIUM_YANFENG |
| GTW_roofGlassType | `61\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 2; 0 TSA3_PET, 1 TSA5_NOPET |
| GTW_twelveVBatteryType | `63\|1@1+` | 1 | 0 | 0 to 1 |  | only when GTW_carConfigMultiplexer = 3; 0 ATLASBX_B24_FLOODED, 1 CLARIOS_B24_FLOODED |

</details>

## Model 3, from opendbc (comma.ai), Model 3 vehicle bus

File: [`tesla_model_3_body_controllers_opendbc_vehicle.dbc`](tesla_model_3_body_controllers_opendbc_vehicle.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x3C2 | 962 | VCLEFT_switchStatus | 8 |  | 53 |
| 0x103 | 259 | VCRIGHT_doorStatus | 8 |  | 21 |
| 0x343 | 835 | VCRIGHT_status | 8 |  | 10 |
| 0x102 | 258 | VCLEFT_doorStatus | 8 |  | 20 |
| 0x3F5 | 1013 | ID3F5VCFRONT_lighting | 8 |  | 28 |

### 0x3C2 (962) VCLEFT_switchStatus

8 bytes, send rate not in the file, sender in the file: VEH.

<details><summary>53 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCLEFT_switchStatusIndex | `0\|2@1+` | 1 | 0 | 0 to 2 |  | selects which signals the frame carries; 1 VCLEFT_SWITCH_STATUS_INDEX_1, 2 VCLEFT_SWITCH_STATUS_INDEX_INVALID, 0 VCLEFT_SWITCH_STATUS_INDEX_0 |
| VCLEFT_hornSwitchPressed | `2\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_swcLeftTiltRight | `3\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 1; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_hazardButtonPressed | `3\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_driverPresent | `4\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_rightMirrorTilt | `5\|3@1+` | 1 | 0 | 0 to 4 |  | only when VCLEFT_switchStatusIndex = 0; 4 MIRROR_TILT_LEFT, 2 MIRROR_TILT_UP, 3 MIRROR_TILT_RIGHT, 0 MIRROR_TILT_STOP, 1 MIRROR_TILT_DOWN |
| VCLEFT_swcLeftPressed | `5\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 1; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_frontSeatTrackBack | `8\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_swcRightTiltLeft | `8\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 1; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_swcRightTiltRight | `10\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 1; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_frontSeatTrackForward | `10\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_frontSeatTiltDown | `12\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_swcRightPressed | `12\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 1; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_swcLeftTiltLeft | `14\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 1; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_frontSeatTiltUp | `14\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_swcLeftScrollTicks | `16\|6@1-` | 1 | 0 | -32 to 31 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_frontSeatLiftDown | `16\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_frontSeatLiftUp | `18\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_frontSeatBackrestBack | `20\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_frontSeatBackrestForward | `22\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_frontSeatLumbarDown | `24\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_swcRightScrollTicks | `24\|6@1-` | 1 | 0 | -32 to 31 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_frontSeatLumbarUp | `26\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_frontSeatLumbarIn | `28\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_frontSeatLumbarOut | `30\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_btnWindowSwPackUpLF | `32\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowUpLR | `32\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_btnWindowSwPackAutoUpLF | `33\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowAutoUpLR | `33\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_btnWindowSwPackDownLF | `34\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowDownLR | `34\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_btnWindowSwPackAutoDownLF | `35\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowAutoDownLR | `35\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 1 |
| VCLEFT_btnWindowSwPackUpLR | `36\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowSwPackAutoUpLR | `37\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowSwPackDownLR | `38\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowSwPackAutoDownLR | `39\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowSwPackUpRF | `40\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowSwPackAutoUpRF | `41\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowSwPackDownRF | `42\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowSwPackAutoDownRF | `43\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowSwPackUpRR | `44\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowSwPackAutoUpRR | `45\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowSwPackDownRR | `46\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_btnWindowSwPackAutoDownRR | `47\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_frontBuckleSwitch | `48\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_frontOccupancySwitch | `50\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_rearLeftBuckleSwitch | `52\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_rearCenterOccupancySwitch | `54\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_rearLeftOccupancySwitch | `56\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_rearRightOccupancySwitch | `58\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCLEFT_switchStatusIndex = 0; 2 SWITCH_ON, 0 SWITCH_SNA, 3 SWITCH_FAULT, 1 SWITCH_OFF |
| VCLEFT_brakePressed | `60\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |
| VCLEFT_rearHVACButtonPressed | `61\|1@1+` | 1 | 0 | 0 to 1 |  | only when VCLEFT_switchStatusIndex = 0 |

</details>

### 0x103 (259) VCRIGHT_doorStatus

8 bytes, send rate not in the file, sender in the file: VEH.

<details><summary>21 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCRIGHT_frontLatchStatus | `0\|4@1+` | 1 | 0 | 0 to 8 |  | 8 LATCH_FAULT, 2 LATCH_CLOSED, 1 LATCH_OPENED, 3 LATCH_CLOSING, 7 LATCH_DEFAULT, 4 LATCH_OPENING, 5 LATCH_AJAR, 6 LATCH_TIMEOUT, ... |
| VCRIGHT_rearLatchStatus | `4\|4@1+` | 1 | 0 | 0 to 8 |  | 8 LATCH_FAULT, 2 LATCH_CLOSED, 1 LATCH_OPENED, 3 LATCH_CLOSING, 7 LATCH_DEFAULT, 4 LATCH_OPENING, 5 LATCH_AJAR, 6 LATCH_TIMEOUT, ... |
| VCRIGHT_frontLatchSwitch | `8\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_rearLatchSwitch | `9\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_frontHandlePulled | `10\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_rearHandlePulled | `11\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_frontRelActuatorSwitch | `12\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_rearRelActuatorSwitch | `13\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_frontHandlePWM | `14\|7@1+` | 1 | 0 | 0 to 100 | % |  |
| VCRIGHT_rearHandlePWM | `21\|7@1+` | 1 | 0 | 0 to 100 | % |  |
| VCRIGHT_reservedForBackCompat | `28\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| VCRIGHT_frontHandlePulledPersist | `30\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_frontIntSwitchPressed | `31\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_rearIntSwitchPressed | `32\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_mirrorTiltXPosition | `33\|8@1+` | 0.02 | 0 | 0 to 5 | V |  |
| VCRIGHT_mirrorTiltYPosition | `41\|8@1+` | 0.02 | 0 | 0 to 5 | V |  |
| VCRIGHT_mirrorState | `49\|3@1+` | 1 | 0 | 0 to 4 |  | 3 MIRROR_STATE_FOLD_UNFOLD, 1 MIRROR_STATE_TILT_X, 0 MIRROR_STATE_IDLE, 2 MIRROR_STATE_TILT_Y, 4 MIRROR_STATE_RECALL |
| VCRIGHT_mirrorFoldState | `52\|3@1+` | 1 | 0 | 0 to 4 |  | 4 MIRROR_FOLD_STATE_UNFOLDING, 1 MIRROR_FOLD_STATE_FOLDED, 3 MIRROR_FOLD_STATE_FOLDING, 0 MIRROR_FOLD_STATE_UNKNOWN, 2 MIRROR_FOLD_STATE_UNFOLDED |
| VCRIGHT_trunkLatchStatus | `56\|4@1+` | 1 | 0 | 0 to 8 |  | 8 LATCH_FAULT, 2 LATCH_CLOSED, 1 LATCH_OPENED, 3 LATCH_CLOSING, 7 LATCH_DEFAULT, 4 LATCH_OPENING, 5 LATCH_AJAR, 6 LATCH_TIMEOUT, ... |
| VCRIGHT_mirrorRecallState | `60\|3@1+` | 1 | 0 | 0 to 5 |  | 5 MIRROR_RECALL_STATE_RECALLING_STOPPED, 2 MIRROR_RECALL_STATE_RECALLING_AXIS_2, 0 MIRROR_RECALL_STATE_INIT, 3 MIRROR_RECALL_STATE_RECALLING_COMPLETE, 4 MIRROR_RECALL_STATE_RECALLING_FAILED, 1 MIRROR_RECALL_STATE_RECALLING_AXIS_1 |
| VCRIGHT_mirrorDipped | `63\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x343 (835) VCRIGHT_status

8 bytes, send rate not in the file, sender in the file: VEH.

<details><summary>10 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCRIGHT_loadShedPriority | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| VCRIGHT_vehiclePowerStateDBG | `8\|2@1+` | 1 | 0 | 0 to 3 |  | 3 VEHICLE_POWER_STATE_DRIVE, 1 VEHICLE_POWER_STATE_CONDITIONING, 2 VEHICLE_POWER_STATE_ACCESSORY, 0 VEHICLE_POWER_STATE_OFF |
| VCRIGHT_swEnStatus | `10\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_rearDefrostState | `11\|3@1+` | 1 | 0 | 0 to 4 |  | 2 HEATER_STATE_OFF, 4 HEATER_STATE_FAULT, 1 HEATER_STATE_ON, 0 HEATER_STATE_SNA, 3 HEATER_STATE_OFF_UNAVAILABLE |
| VCRIGHT_mirrorHeatState | `14\|3@1+` | 1 | 0 | 0 to 4 |  | 2 HEATER_STATE_OFF, 4 HEATER_STATE_FAULT, 1 HEATER_STATE_ON, 0 HEATER_STATE_SNA, 3 HEATER_STATE_OFF_UNAVAILABLE |
| VCRIGHT_OTAState | `17\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCRIGHT_5AVoltage | `18\|10@1+` | 0.005443676098 | 0 | 0 to 5.56888 | V |  |
| VCRIGHT_vbatProt | `28\|12@1+` | 0.005443676098 | 0 | 0 to 22.29185 | V |  |
| VCRIGHT_footwellLightCurrent | `40\|12@1-` | 0.1 | 0 | -204.8 to 204.7 | mA |  |
| VCRIGHT_pcbaTemperature | `52\|11@1+` | 0.125 | -40 | -40 to 150 | degC |  |

</details>

### 0x102 (258) VCLEFT_doorStatus

8 bytes, send rate not in the file, sender in the file: VEH.

<details><summary>20 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCLEFT_frontLatchStatus | `0\|4@1+` | 1 | 0 | 0 to 8 |  | 8 LATCH_FAULT, 2 LATCH_CLOSED, 1 LATCH_OPENED, 3 LATCH_CLOSING, 7 LATCH_DEFAULT, 4 LATCH_OPENING, 5 LATCH_AJAR, 6 LATCH_TIMEOUT, ... |
| VCLEFT_rearLatchStatus | `4\|4@1+` | 1 | 0 | 0 to 8 |  | 8 LATCH_FAULT, 2 LATCH_CLOSED, 1 LATCH_OPENED, 3 LATCH_CLOSING, 7 LATCH_DEFAULT, 4 LATCH_OPENING, 5 LATCH_AJAR, 6 LATCH_TIMEOUT, ... |
| VCLEFT_frontLatchSwitch | `8\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_rearLatchSwitch | `9\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_frontHandlePulled | `10\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_rearHandlePulled | `11\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_frontRelActuatorSwitch | `12\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_rearRelActuatorSwitch | `13\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_frontHandlePWM | `16\|7@1+` | 1 | 0 | 0 to 100 | % |  |
| VCLEFT_rearHandlePWM | `24\|7@1+` | 1 | 0 | 0 to 100 | % |  |
| VCLEFT_frontIntSwitchPressed | `31\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_rearIntSwitchPressed | `32\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_mirrorTiltXPosition | `33\|8@1+` | 0.02 | 0 | 0 to 5 | V |  |
| VCLEFT_mirrorTiltYPosition | `41\|8@1+` | 0.02 | 0 | 0 to 5 | V |  |
| VCLEFT_mirrorState | `49\|3@1+` | 1 | 0 | 0 to 4 |  | 3 MIRROR_STATE_FOLD_UNFOLD, 1 MIRROR_STATE_TILT_X, 0 MIRROR_STATE_IDLE, 2 MIRROR_STATE_TILT_Y, 4 MIRROR_STATE_RECALL |
| VCLEFT_mirrorFoldState | `52\|3@1+` | 1 | 0 | 0 to 4 |  | 4 MIRROR_FOLD_STATE_UNFOLDING, 1 MIRROR_FOLD_STATE_FOLDED, 3 MIRROR_FOLD_STATE_FOLDING, 0 MIRROR_FOLD_STATE_UNKNOWN, 2 MIRROR_FOLD_STATE_UNFOLDED |
| VCLEFT_mirrorRecallState | `55\|3@1+` | 1 | 0 | 0 to 5 |  | 5 MIRROR_RECALL_STATE_RECALLING_STOPPED, 2 MIRROR_RECALL_STATE_RECALLING_AXIS_2, 0 MIRROR_RECALL_STATE_INIT, 3 MIRROR_RECALL_STATE_RECALLING_COMPLETE, 4 MIRROR_RECALL_STATE_RECALLING_FAILED, 1 MIRROR_RECALL_STATE_RECALLING_AXIS_1 |
| VCLEFT_mirrorHeatState | `58\|3@1+` | 1 | 0 | 0 to 4 |  | 2 HEATER_STATE_OFF, 4 HEATER_STATE_FAULT, 1 HEATER_STATE_ON, 0 HEATER_STATE_SNA, 3 HEATER_STATE_OFF_UNAVAILABLE |
| VCLEFT_mirrorDipped | `61\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCLEFT_frontHandlePulledPersist | `62\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x3F5 (1013) ID3F5VCFRONT_lighting

8 bytes, send rate not in the file, sender in the file: VEH.

<details><summary>28 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCFRONT_indicatorLeftRequest | `0\|2@1+` | 1 | 0 | 0 to 2 |  | 2 TURN_SIGNAL_ACTIVE_HIGH, 1 TURN_SIGNAL_ACTIVE_LOW, 0 TURN_SIGNAL_OFF |
| VCFRONT_indicatorRightRequest | `2\|2@1+` | 1 | 0 | 0 to 2 |  | 2 TURN_SIGNAL_ACTIVE_HIGH, 1 TURN_SIGNAL_ACTIVE_LOW, 0 TURN_SIGNAL_OFF |
| VCFRONT_hazardLightRequest | `4\|4@1+` | 1 | 0 | 0 to 8 |  | 1 HAZARD_REQUEST_BUTTON, 6 HAZARD_REQUEST_CAR_ALARM, 5 HAZARD_REQUEST_CRASH, 7 HAZARD_REQUEST_DAS, 2 HAZARD_REQUEST_LOCK, 4 HAZARD_REQUEST_MISLOCK, 0 HAZARD_REQUEST_NONE, 8 HAZARD_REQUEST_UDS, ... |
| VCFRONT_ambientLightingBrightnes | `8\|8@1+` | 0.5 | 0 | 0 to 127 | % | 255 SNA |
| VCFRONT_switchLightingBrightness | `16\|8@1+` | 0.5 | 0 | 0 to 127 | % | 255 SNA |
| VCFRONT_courtesyLightingRequest | `24\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_approachLightingRequest | `25\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_seeYouHomeLightingReq | `26\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_hazardSwitchBacklight | `27\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_lowBeamLeftStatus | `28\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_lowBeamRightStatus | `30\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_highBeamLeftStatus | `32\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_highBeamRightStatus | `34\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_DRLLeftStatus | `36\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_DRLRightStatus | `38\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_fogLeftStatus | `40\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_fogRightStatus | `42\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_sideMarkersStatus | `44\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_sideRepeaterLeftStatus | `46\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_sideRepeaterRightStatus | `48\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_turnSignalLeftStatus | `50\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_turnSignalRightStatus | `52\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_parkLeftStatus | `54\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_parkRightStatus | `56\|2@1+` | 1 | 0 | 0 to 3 |  | 2 LIGHT_FAULT, 0 LIGHT_OFF, 1 LIGHT_ON, 3 LIGHT_SNA |
| VCFRONT_highBeamSwitchActive | `58\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_simLatchingStalk | `59\|2@1+` | 1 | 0 | 0 to 3 |  | 0 SIMULATED_LATCHING_STALK_IDLE, 1 SIMULATED_LATCHING_STALK_LEFT, 2 SIMULATED_LATCHING_STALK_RIGHT, 3 SIMULATED_LATCHING_STALK_SNA |
| VCFRONT_lowBeamsOnForDRL | `61\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| VCFRONT_lowBeamsCalibrated | `62\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

## Model 3, from opendbc (comma.ai), Model 3 party bus

File: [`tesla_model_3_body_controllers_opendbc_party.dbc`](tesla_model_3_body_controllers_opendbc_party.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x221 | 545 | VCFRONT_LVPowerState | 8 |  | 31 |

### 0x221 (545) VCFRONT_LVPowerState

8 bytes, send rate not in the file, sender in the file: CH.

<details><summary>31 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| VCFRONT_LVPowerStateIndex | `0\|5@1+` | 1 | 0 | 0 to 1 |  | selects which signals the frame carries; 0 Mux0, 1 Mux1 |
| VCFRONT_vehiclePowerState | `5\|2@1+` | 1 | 0 | 0 to 3 |  | 3 VEHICLE_POWER_STATE_DRIVE, 1 VEHICLE_POWER_STATE_CONDITIONING, 2 VEHICLE_POWER_STATE_ACCESSORY, 0 VEHICLE_POWER_STATE_OFF |
| VCFRONT_parkLVState | `8\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_cpLVRequest | `8\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 1; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_epasLVState | `10\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 1; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_espLVState | `10\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_hvcLVRequest | `12\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 1; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_radcLVState | `12\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_hvacCompLVState | `14\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_tasLVState | `14\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 1; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_pcsLVState | `16\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 1; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_ptcLVRequest | `16\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_sccmLVRequest | `18\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_tpmsLVRequest | `20\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_rcmLVRequest | `22\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_iBoosterLVState | `24\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_tunerLVRequest | `26\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_amplifierLVRequest | `28\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_das1HighCurrentLVState | `30\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_das2HighCurrentLVState | `32\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_diLVRequest | `34\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_disLVState | `36\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_oilPumpFrontLVState | `38\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_oilPumpRearLVRequest | `40\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_ocsLVRequest | `42\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_vcleftHiCurrentLVState | `44\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_vcrightHiCurrentLVState | `46\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_uiHiCurrentLVState | `48\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_uiAudioLVState | `50\|2@1+` | 1 | 0 | 0 to 3 |  | only when VCFRONT_LVPowerStateIndex = 0; 1 LV_ON, 2 LV_GOING_DOWN, 3 LV_FAULT, 0 LV_OFF |
| VCFRONT_LVPowerStateCounter | `52\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| VCFRONT_LVPowerStateChecksum | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

## Model S, from opendbc (comma.ai), Model S

File: [`tesla_model_s_body_controllers_opendbc.dbc`](tesla_model_s_body_controllers_opendbc.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x201 | 513 | SDM1 | 5 |  | 2 |
| 0x318 | 792 | GTW_carState | 8 |  | 20 |
| 0x283 | 643 | BODY_R1 | 8 |  | 31 |
| 0x348 | 840 | GTW_status | 8 |  | 14 |
| 0x398 | 920 | GTW_carConfig | 8 |  | 24 |
| 0x30C | 780 | DriverSeat | 8 |  | 2 |

### 0x201 (513) SDM1

5 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>2 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| SDM_bcklDrivStatus | `5\|2@0+` | 1 | 0 | 0 to 3 |  |  |
| SDM_bcklPassStatus | `3\|2@0+` | 1 | 0 | 0 to 3 |  |  |

</details>

### 0x318 (792) GTW_carState

8 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>20 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| YEAR | `0\|7@1+` | 1 | 2000 | 2000 to 2127 | Year | 126 Init, 127 SNA |
| CERRD | `7\|1@1+` | 1 | 0 | 0 to 1 |  | 1 CAN error detect, 0 no Can error detected |
| MONTH | `8\|4@1+` | 1 | 0 | 1 to 12 | Month | 1 Init, 15 SNA |
| DOOR_STATE_FL | `12\|2@1+` | 1 | 0 | 0 to 3 |  | 2 Init, 3 SNA, 0 closed, 1 open |
| DOOR_STATE_FR | `14\|2@1+` | 1 | 0 | 0 to 3 |  | 2 Init, 3 SNA, 0 closed, 1 open |
| SECOND | `16\|6@1+` | 1 | 0 | 0 to 59 | s | 62 Init, 63 SNA |
| DOOR_STATE_RL | `22\|2@1+` | 1 | 0 | 0 to 3 |  | 2 Init, 3 SNA, 0 closed, 1 open |
| Hour | `24\|5@1+` | 1 | 0 | 0 to 23 | h | 30 Init, 31 SNA |
| DOOR_STATE_RR | `29\|2@1+` | 1 | 0 | 0 to 3 |  | 2 Init, 3 SNA, 0 closed, 1 open |
| DAY | `32\|5@1+` | 1 | 0 | 0 to 31 |  | 1 Init, 0 SNA |
| MINUTE | `40\|6@1+` | 1 | 0 | 0 to 59 | min | 62 Init, 63 SNA |
| BOOT_STATE | `46\|2@1+` | 1 | 0 | 0 to 3 |  | 2 Init, 3 SNA, 0 closed, 1 open |
| GTW_updateInProgress | `48\|2@1+` | 1 | 0 | 0 to 3 |  | 1 IN_PROGRESS, 2 IN_PROGRESS_NOT_USED, 3 IN_PROGRESS_SNA, 0 NOT_IN_PROGRESS |
| BC_headLightLStatus | `55\|2@0+` | 1 | 0 | 0 to 3 |  |  |
| DOOR_STATE_FrontTrunk | `50\|2@1+` | 1 | 0 | 0 to 3 |  | 2 Init, 3 SNA, 0 closed, 1 open |
| MCU_transportModeOn | `53\|1@0+` | 1 | 0 | 0 to 1 |  | 0 NORMAL_MODE |
| MCU_factoryMode | `52\|1@1+` | 1 | 0 | 0 to 1 |  | 1 FACTORY_MODE, 0 NORMAL_MODE |
| BC_indicatorRStatus | `61\|2@0+` | 1 | 0 | 0 to 3 |  |  |
| BC_indicatorLStatus | `59\|2@0+` | 1 | 0 | 0 to 3 |  |  |
| BC_headLightRStatus | `57\|2@0+` | 1 | 0 | 0 to 3 |  |  |

</details>

### 0x283 (643) BODY_R1

8 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>31 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DrRLtch_RR_Stat | `7\|2@0+` | 1 | 0 | -1 to 4 |  | 1 CLS, 0 NDEF0, 2 OPN, 3 SNA |
| DrRLtch_RL_Stat | `5\|2@0+` | 1 | 0 | -1 to 4 |  | 1 CLS, 0 NDEF0, 2 OPN, 3 SNA |
| DrRLtch_FR_Stat | `3\|2@0+` | 1 | 0 | -1 to 4 |  | 1 CLS, 0 NDEF0, 2 OPN, 3 SNA |
| DrRLtch_FL_Stat | `1\|2@0+` | 1 | 0 | -1 to 4 |  | 1 CLS, 0 NDEF0, 2 OPN, 3 SNA |
| VTA_Alm_Actv | `13\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| EngHd_Stat | `11\|2@0+` | 1 | 0 | -1 to 4 |  | 1 CLS, 0 NDEF0, 2 OPN, 3 SNA |
| DL_RLtch_Stat | `9\|2@0+` | 1 | 0 | -1 to 4 |  | 1 CLS, 0 NDEF0, 2 OPN, 3 SNA |
| ADL_LoBm_On_Rq | `23\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| LgtSens_Night | `22\|1@0+` | 1 | 0 | -1 to 2 |  | 0 DAY, 1 NIGHT |
| LgtSens_Flt | `21\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| LgtSens_Tunnel | `20\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| LgtSens_SNA | `19\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| LgtSens_Twlgt | `18\|3@0+` | 1 | 0 | 0 to 7 | Steps |  |
| WprOutsdPkPosn | `29\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| MPkBrk_Stat | `28\|1@0+` | 1 | 0 | -1 to 2 |  | 1 ENGG, 0 RELS |
| Term54_Actv | `27\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| Hrn_On | `26\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| Trlr_Stat | `25\|2@0+` | 1 | 0 | -1 to 4 |  | 2 NDEF2, 0 NONE, 1 OK, 3 SNA |
| RevGr_Engg | `39\|2@0+` | 1 | 0 | -1 to 4 |  | 0 DISENGG, 1 ENGG, 2 NDEF2, 3 SNA |
| LoBm_P_Rt_Flt | `37\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| LoBm_D_Lt_Flt | `36\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| IrLmp_P_Rt_Flt | `35\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| IrLmp_D_Lt_Flt | `34\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| HiBm_On | `33\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| LoBm_On_Rq | `32\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| AirTemp_Insd | `47\|8@0+` | 0.25 | 0 | 0 to 63.5 | C | 255 SNA |
| StW_Cond_Stat | `55\|2@0+` | 1 | 0 | -1 to 4 |  | 3 BLINK, 1 NDEF1, 0 OFF, 2 ON |
| Bckl_Sw_RM_Stat_SAM_R | `53\|2@0+` | 1 | 0 | -1 to 4 |  | 2 FLT, 1 NOT, 0 OK, 3 SNA |
| Bckl_Sw_RR_Stat_SAM_R | `51\|2@0+` | 1 | 0 | -1 to 4 |  | 2 FLT, 1 NOT, 0 OK, 3 SNA |
| Bckl_Sw_RL_Stat_SAM_R | `49\|2@0+` | 1 | 0 | -1 to 4 |  | 2 FLT, 1 NOT, 0 OK, 3 SNA |
| AirTemp_Outsd | `63\|8@0+` | 0.5 | -40 | -40 to 86.5 | C | 254 INIT, 255 SNA |

</details>

### 0x348 (840) GTW_status

8 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>14 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| GTW_driveGoingDown | `7\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| GTW_accGoingDown | `6\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| GTW_driverIsLeaving | `5\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| GTW_icPowerOff | `4\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| GTW_notEnough12VForDrive | `3\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| GTW_driverPresent | `2\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| GTW_brakePressed | `1\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| GTW_driveRailReq | `0\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| GTW_hvacGoingDown | `11\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| GTW_preconditionRequest | `10\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| GTW_hvacRailReq | `9\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| GTW_accRailReq | `8\|1@0+` | 1 | 0 | 0 to 1 |  |  |
| GTW_statusCounter | `51\|4@0+` | 1 | 0 | 0 to 15 |  |  |
| GTW_statusChecksum | `63\|8@0+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x398 (920) GTW_carConfig

8 bytes, send rate not in the file, sender in the file: GTW.

<details><summary>24 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| GTW_dasHw | `7\|2@0+` | 1 | 0 |  |  |  |
| GTW_unknown1 | `5\|1@0+` | 1 | 0 |  |  |  |
| GTW_fourWheelDrive | `4\|2@0+` | 1 | 0 |  |  |  |
| GTW_performanceConfig | `2\|3@0+` | 1 | 0 |  |  |  |
| GTW_unknown2 | `15\|1@0+` | 1 | 0 |  |  |  |
| GTW_airSuspensionInstalled | `14\|3@0+` | 1 | 0 |  |  |  |
| GTW_forwardRadarHw | `11\|2@0+` | 1 | 0 |  |  |  |
| GTW_parkAssistInstalled | `9\|2@0+` | 1 | 0 |  |  |  |
| GTW_country | `23\|16@0+` | 1 | 0 |  |  |  |
| GTW_radarPosition | `39\|4@0+` | 1 | 0 |  |  |  |
| GTW_bodyControlsType | `35\|1@0+` | 1 | 0 |  |  |  |
| GTW_rhd | `34\|1@0+` | 1 | 0 |  |  |  |
| GTW_parkSensorGeometryType | `33\|2@0+` | 1 | 0 |  |  |  |
| GTW_chassisType | `47\|2@0+` | 1 | 0 | 0 to 2 |  |  |
| GTW_epasType | `45\|2@0+` | 1 | 0 |  |  |  |
| GTW_frontCornerRadarHw | `43\|2@0+` | 1 | 0 |  |  |  |
| GTW_rearCornerRadarHw | `41\|2@0+` | 1 | 0 |  |  |  |
| GTW_rearSeatControllerMask | `55\|3@0+` | 1 | 0 | 0 to 7 |  |  |
| GTW_wheelType | `52\|5@0+` | 1 | 0 |  |  |  |
| GTW_unknown3 | `63\|2@0+` | 1 | 0 |  |  |  |
| GTW_autopilot | `61\|2@0+` | 1 | 0 |  |  |  |
| GTW_brakeHwType | `59\|2@0+` | 1 | 0 | 0 to 2 |  |  |
| GTW_foldingMirrorsInstalled | `57\|1@0+` | 1 | 0 |  |  |  |
| GTW_euVehicle | `56\|1@0+` | 1 | 0 |  |  |  |

</details>

### 0x30C (780) DriverSeat

8 bytes, send rate not in the file, sender in the file: XXX.

<details><summary>2 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| occupancyStatus | `16\|3@1+` | 1 | 0 | 0 to 7 |  | 1 OCCUPIED, 0 UNOCCUPIED |
| buckleStatus | `19\|2@1+` | 1 | 0 | 0 to 3 |  | 1 LATCHED, 0 UNLATCHED |

</details>
