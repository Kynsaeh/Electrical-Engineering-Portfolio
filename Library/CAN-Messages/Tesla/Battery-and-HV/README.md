# Tesla: Battery and HV

Battery management (BMS) and HV contactors: pack voltage and current, charge level, cell and brick limits.

Made by [`Tools/build_can_library.py`](../../Tools/build_can_library.py). Don't edit it by hand: change the script or the original files and run the script again.

| File | Car | Taken from | Messages | Signals |
|---|---|---|---|---|
| [`tesla_model_3_battery_hv_model3dbc.dbc`](tesla_model_3_battery_hv_model3dbc.dbc) | Model 3/Y | [model3dbc (Josh Wardell), Model 3/Y vehicle and chassis buses](https://github.com/joshwardell/model3dbc) | 17 | 274 |

**How to read a signal's layout:** `32|16@1-` means it starts at bit 32, is 16 bits
long, is little-endian (`@1`; `@0` is big-endian) and signed (`-`; `+` is unsigned).
The value is raw × scale + offset. IDs are the same number twice: hex as a sniffer
prints it, decimal as the DBC file writes it.

## Model 3/Y, from model3dbc (Josh Wardell), Model 3/Y vehicle and chassis buses

File: [`tesla_model_3_battery_hv_model3dbc.dbc`](tesla_model_3_battery_hv_model3dbc.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x20A | 522 | ID20AHVP_contactorState | 6 |  | 22 |
| 0x22A | 554 | ID22AHVP_pcsControl | 4 |  | 5 |
| 0x232 | 562 | ID232BMS_contactorRequest | 8 |  | 7 |
| 0x300 | 768 | ID300BMS_info | 8 |  | 15 |
| 0x212 | 530 | ID212BMS_status | 8 | 100 ms | 22 |
| 0x3D2 | 978 | ID3D2TotalChargeDischarge | 8 | 1000 ms | 2 |
| 0x3F2 | 1010 | ID3F2BMSCounters | 8 |  | 21 |
| 0x2D2 | 722 | ID2D2BMSVAlimits | 8 | 100 ms | 4 |
| 0x352 | 850 | ID352BMS_energyStatus | 8 | 1000 ms | 7 |
| 0x392 | 914 | ID392BMS_packConfig | 8 |  | 5 |
| 0x252 | 594 | ID252BMS_powerAvailable | 8 | 100 ms | 6 |
| 0x312 | 786 | ID312BMSthermal | 8 | 1000 ms | 9 |
| 0x292 | 658 | ID292BMS_SOC | 8 | 100 ms | 6 |
| 0x132 | 306 | ID132HVBattAmpVolt | 8 | 10 ms | 4 |
| 0x72A | 1834 | ID72ABMS_serialNumber | 8 |  | 15 |
| 0x332 | 818 | ID332BattBrickMinMax | 6 |  | 11 |
| 0x401 | 1025 | ID401BrickVoltages | 8 |  | 113 |

### 0x20A (522) ID20AHVP_contactorState

6 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>22 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| HVP_packContNegativeState | `0\|3@1+` | 1 | 0 | 0 to 7 |  | 3 CONTACTOR_STATE_BLOCKED, 6 CONTACTOR_STATE_ECONOMIZED, 1 CONTACTOR_STATE_OPEN, 5 CONTACTOR_STATE_OPENING, 2 CONTACTOR_STATE_PRECHARGE, 4 CONTACTOR_STATE_PULLED_IN, 0 CONTACTOR_STATE_SNA, 7 CONTACTOR_STATE_WELDED |
| HVP_packContPositiveState | `3\|3@1+` | 1 | 0 | 0 to 7 |  | 3 CONTACTOR_STATE_BLOCKED, 6 CONTACTOR_STATE_ECONOMIZED, 1 CONTACTOR_STATE_OPEN, 5 CONTACTOR_STATE_OPENING, 2 CONTACTOR_STATE_PRECHARGE, 4 CONTACTOR_STATE_PULLED_IN, 0 CONTACTOR_STATE_SNA, 7 CONTACTOR_STATE_WELDED |
| HVP_fcContPositiveAuxOpen | `6\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| HVP_fcContNegativeAuxOpen | `7\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| HVP_packContactorSetState | `8\|4@1+` | 1 | 0 | 0 to 9 |  | 3 CONTACTOR_SET_STATE_BLOCKED, 5 CONTACTOR_SET_STATE_CLOSED, 2 CONTACTOR_SET_STATE_CLOSING, 9 CONTACTOR_SET_STATE_NEGATIVE_CLOSED, 1 CONTACTOR_SET_STATE_OPEN, 4 CONTACTOR_SET_STATE_OPENING, 6 CONTACTOR_SET_STATE_PARTIAL_WELD, 8 CONTACTOR_SET_STATE_POSITIVE_CLOSED, ... |
| HVP_fcContNegativeState | `12\|3@1+` | 1 | 0 | 0 to 7 |  | 3 CONTACTOR_STATE_BLOCKED, 6 CONTACTOR_STATE_ECONOMIZED, 1 CONTACTOR_STATE_OPEN, 5 CONTACTOR_STATE_OPENING, 2 CONTACTOR_STATE_PRECHARGE, 4 CONTACTOR_STATE_PULLED_IN, 0 CONTACTOR_STATE_SNA, 7 CONTACTOR_STATE_WELDED |
| HVP_fcContPositiveState | `16\|3@1+` | 1 | 0 | 0 to 7 |  | 3 CONTACTOR_STATE_BLOCKED, 6 CONTACTOR_STATE_ECONOMIZED, 1 CONTACTOR_STATE_OPEN, 5 CONTACTOR_STATE_OPENING, 2 CONTACTOR_STATE_PRECHARGE, 4 CONTACTOR_STATE_PULLED_IN, 0 CONTACTOR_STATE_SNA, 7 CONTACTOR_STATE_WELDED |
| HVP_fcContactorSetState | `19\|4@1+` | 1 | 0 | 0 to 9 |  | 3 CONTACTOR_SET_STATE_BLOCKED, 5 CONTACTOR_SET_STATE_CLOSED, 2 CONTACTOR_SET_STATE_CLOSING, 9 CONTACTOR_SET_STATE_NEGATIVE_CLOSED, 1 CONTACTOR_SET_STATE_OPEN, 4 CONTACTOR_SET_STATE_OPENING, 6 CONTACTOR_SET_STATE_PARTIAL_WELD, 8 CONTACTOR_SET_STATE_POSITIVE_CLOSED, ... |
| HVP_fcCtrsRequestStatus | `24\|2@1+` | 1 | 0 | 0 to 2 |  | 1 REQUEST_ACTIVE, 2 REQUEST_COMPLETED, 0 REQUEST_NOT_ACTIVE |
| HVP_fcCtrsResetRequestRequired | `26\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| HVP_fcCtrsOpenNowRequested | `27\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| HVP_fcCtrsOpenRequested | `28\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| HVP_fcCtrsClosingAllowed | `29\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| HVP_packCtrsRequestStatus | `30\|2@1+` | 1 | 0 | 0 to 2 |  | 1 REQUEST_ACTIVE, 2 REQUEST_COMPLETED, 0 REQUEST_NOT_ACTIVE |
| HVP_packCtrsResetRequestRequired | `32\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| HVP_packCtrsOpenNowRequested | `33\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| HVP_packCtrsOpenRequested | `34\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| HVP_packCtrsClosingAllowed | `35\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| HVP_dcLinkAllowedToEnergize | `36\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| HVP_pyroTestInProgress | `37\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| HVP_hvilStatus | `40\|4@1+` | 1 | 0 | 0 to 9 |  | 2 CURRENT_SOURCE_FAULT, 3 INTERNAL_OPEN_FAULT, 8 NO_12V_SUPPLY, 5 PENTHOUSE_LID_OPEN_FAULT, 1 STATUS_OK, 0 UNKNOWN, 6 UNKNOWN_LOCATION_OPEN_FAULT, 7 VEHICLE_NODE_FAULT, ... |
| HVP_fcLinkAllowedToEnergize | `44\|2@1+` | 1 | 0 | 0 to 2 |  | 1 FC_LINK_ENERGY_AC, 2 FC_LINK_ENERGY_DC, 0 FC_LINK_ENERGY_NONE |

</details>

### 0x22A (554) ID22AHVP_pcsControl

4 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>5 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| HVP_dcLinkVoltageRequest | `0\|16@1-` | 0.1 | 0 | -550 to 550 | V |  |
| HVP_pcsControlRequest | `16\|2@1+` | 1 | 0 | 0 to 3 |  | 3 DISCHARGE, 2 PRECHARGE, 0 SHUTDOWN, 1 SUPPORT |
| HVP_pcsChargeHwEnabled | `18\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| HVP_pcsDcdcHwEnabled | `19\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| HVP_dcLinkVoltageFiltered | `20\|11@1-` | 1 | 0 | -550 to 550 | V | 550 SNA |

</details>

### 0x232 (562) ID232BMS_contactorRequest

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>7 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| BMS_fcContactorRequest | `0\|3@1+` | 1 | 0 | 0 to 5 |  | 1 SET_REQUEST_CLOSE, 4 SET_REQUEST_CLOSE_NEGATIVE_ONLY, 5 SET_REQUEST_CLOSE_POSITIVE_ONLY, 2 SET_REQUEST_OPEN, 3 SET_REQUEST_OPEN_IMMEDIATELY, 0 SET_REQUEST_SNA |
| BMS_packContactorRequest | `3\|3@1+` | 1 | 0 | 0 to 5 |  | 1 SET_REQUEST_CLOSE, 4 SET_REQUEST_CLOSE_NEGATIVE_ONLY, 5 SET_REQUEST_CLOSE_POSITIVE_ONLY, 2 SET_REQUEST_OPEN, 3 SET_REQUEST_OPEN_IMMEDIATELY, 0 SET_REQUEST_SNA |
| BMS_gpoHasCompleted | `6\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| BMS_ensShouldBeActiveForDrive | `7\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| BMS_pcsPwmDisable | `8\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| BMS_internalHvilSenseV | `16\|16@1+` | 0.001 | 0 | 0 to 65.534 | V | 65535 SNA |
| BMS_fcLinkOkToEnergizeRequest | `32\|2@1+` | 1 | 0 | 0 to 2 |  | 1 FC_LINK_ENERGY_AC, 2 FC_LINK_ENERGY_DC, 0 FC_LINK_ENERGY_NONE |

</details>

### 0x300 (768) ID300BMS_info

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>15 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| BMS_infoIndex | `0\|8@1+` | 1 | 0 | 0 to 255 |  | selects which signals the frame carries; 13 INFO_APP_CRC, 17 INFO_APP_GITHASH, 15 INFO_BOOTLOADER_CRC, 18 INFO_BOOTLOADER_GITHASH, 14 INFO_BOOTLOADER_SVN, 10 INFO_BUILD_HWID_COMPONENTID, 0 INFO_DEPRECATED_0, 1 INFO_DEPRECATED_1, ... |
| BMS_appGitHash | `8\|56@1+` | 1 | 0 | 0 to 72057600000000000 |  | only when BMS_infoIndex = 17 |
| BMS_bootGitHash | `8\|56@1+` | 1 | 0 | 0 to 72057600000000000 |  | only when BMS_infoIndex = 18 |
| BMS_bootUdsProtoVersion | `8\|8@1+` | 1 | 0 | 0 to 255 |  | only when BMS_infoIndex = 20 |
| BMS_buildType | `8\|3@1+` | 1 | 0 | 0 to 4 |  | only when BMS_infoIndex = 10; 2 INFO_LOCAL_BUILD, 4 INFO_MFG_BUILD, 1 INFO_PLATFORM_BUILD, 3 INFO_TRACEABLE_CI_BUILD, 0 INFO_UNKNOWN_BUILD |
| BMS_platformType | `8\|8@1+` | 1 | 0 | 0 to 255 |  | only when BMS_infoIndex = 13 |
| BMS_buildConfigId | `16\|16@1+` | 1 | 0 | 0 to 65535 |  | only when BMS_infoIndex = 10 |
| BMS_pcbaId | `16\|8@1+` | 1 | 0 | 0 to 255 |  | only when BMS_infoIndex = 11 |
| BMS_assemblyId | `24\|8@1+` | 1 | 0 | 0 to 255 |  | only when BMS_infoIndex = 11 |
| BMS_appCrc | `32\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when BMS_infoIndex = 13 |
| BMS_bootCrc | `32\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when BMS_infoIndex = 20 |
| BMS_hardwareId | `32\|16@1+` | 1 | 0 | 0 to 65535 |  | only when BMS_infoIndex = 10 |
| BMS_usageId | `32\|16@1+` | 1 | 0 | 0 to 65535 |  | only when BMS_infoIndex = 11 |
| BMS_componentId | `48\|16@1+` | 1 | 0 | 0 to 65535 |  | only when BMS_infoIndex = 10 |
| BMS_subUsageId | `48\|16@1+` | 1 | 0 | 0 to 65535 |  | only when BMS_infoIndex = 11 |

</details>

### 0x212 (530) ID212BMS_status

8 bytes, every 100 ms, sender in the file: VehicleBus.

<details><summary>22 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| BMS_hvacPowerRequest | `0\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| BMS_notEnoughPowerForDrive | `1\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| BMS_notEnoughPowerForSupport | `2\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| BMS_preconditionAllowed | `3\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| BMS_updateAllowed | `4\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| BMS_activeHeatingWorthwhile | `5\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| BMS_cpMiaOnHvs | `6\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| BMS_pcsPwmEnabled | `7\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| BMS_contactorState | `8\|3@1+` | 1 | 0 | 0 to 6 |  | 6 BMS_CTRSET_BLOCKED, 4 BMS_CTRSET_CLOSED, 3 BMS_CTRSET_CLOSING, 1 BMS_CTRSET_OPEN, 2 BMS_CTRSET_OPENING, 0 BMS_CTRSET_SNA, 5 BMS_CTRSET_WELDED |
| BMS_uiChargeStatus | `11\|3@1+` | 1 | 0 | 0 to 5 |  | 2 BMS_ABOUT_TO_CHARGE, 4 BMS_CHARGE_COMPLETE, 5 BMS_CHARGE_STOPPED, 3 BMS_CHARGING, 0 BMS_DISCONNECTED, 1 BMS_NO_POWER |
| BMS_ecuLogUploadRequest | `14\|2@1+` | 1 | 0 | 0 to 3 |  | 1 REQUEST_PRIORITY_1, 2 REQUEST_PRIORITY_2, 3 REQUEST_PRIORITY_3, 0 REQUEST_PRIORITY_NONE |
| BMS_hvState | `16\|3@1+` | 1 | 0 | 0 to 6 |  | 1 HV_COMING_UP, 0 HV_DOWN, 2 HV_GOING_DOWN, 6 HV_UP, 4 HV_UP_FOR_CHARGE, 5 HV_UP_FOR_DC_CHARGE, 3 HV_UP_FOR_DRIVE |
| BMS_isolationResistance | `19\|10@1+` | 10 | 0 | 0 to 10000 | kOhm | 1023 SNA |
| BMS_chargeRequest | `29\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| BMS_keepWarmRequest | `30\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| BMS_state | `32\|4@1+` | 1 | 0 | 0 to 10 |  | 3 BMS_CHARGE, 5 BMS_CLEAR_FAULT, 10 BMS_DIAG, 1 BMS_DRIVE, 6 BMS_FAULT, 4 BMS_FEIM, 9 BMS_SNA, 0 BMS_STANDBY, ... |
| BMS_diLimpRequest | `36\|1@1+` | 1 | 0 | 0 to 1 |  | 0 LIMP_REQUEST_NONE, 1 LIMP_REQUEST_WELDED |
| BMS_okToShipByAir | `37\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| BMS_okToShipByLand | `38\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| BMS_chgPowerAvailable | `40\|11@1+` | 0.125 | 0 | 0 to 255.75 | kW | 2047 SNA |
| BMS_chargeRetryCount | `51\|3@1+` | 1 | 0 | 0 to 7 |  |  |
| BMS_smStateRequest | `56\|4@1+` | 1 | 0 | 0 to 9 |  | 3 BMS_CHARGE, 5 BMS_CLEAR_FAULT, 10 BMS_DIAG, 1 BMS_DRIVE, 6 BMS_FAULT, 4 BMS_FEIM, 9 BMS_SNA, 0 BMS_STANDBY, ... |

</details>

### 0x3D2 (978) ID3D2TotalChargeDischarge

8 bytes, every 1000 ms, sender in the file: VehicleBus.

<details><summary>2 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| TotalDischargeKWh3D2 | `0\|32@1+` | 0.001 | 0 | 0 to 4294970 | kWh | Lifetime Discharge |
| TotalChargeKWh3D2 | `32\|32@1+` | 0.001 | 0 | 0 to 4294970 | kWh | Lifetime Charge |

</details>

### 0x3F2 (1010) ID3F2BMSCounters

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>21 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| BMS_kwhCounter_Id | `0\|4@1+` | 1 | 0 |  |  | selects which signals the frame carries |
| BMS_kwhAcChargeTotalModule3 | `8\|28@1-` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 9 |
| BMS_kwhDischargeTotalModule2 | `8\|28@1-` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 6 |
| BMS_kwhAcChargeTotalModule2 | `8\|28@1-` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 7 |
| BMS_kwhDischargeTotalModule4 | `8\|28@1-` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 10 |
| BMS_kwhAcChargeTotalModule4 | `8\|28@1-` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 11 |
| BMS_kwhAcChargeTotalModule1 | `8\|28@1-` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 5 |
| BMS_kwhDriveDischargeTotal | `8\|32@1+` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 3 |
| BMS_dcChargerKwhTotal | `8\|32@1+` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 1 |
| BMS_kwhDischargeTotalModule1 | `8\|28@1-` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 4 |
| BMS_acChargerKwhTotal | `8\|32@1+` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 0 |
| BMS_kwhRegenChargeTotal | `8\|32@1+` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 2 |
| BMS_kwhDischargeTotalModule3 | `8\|28@1-` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 8 |
| BMS_kwhDcChargeTotalModule3 | `36\|28@1+` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 9 |
| BMS_kwhChargeTotalModule2 | `36\|28@1+` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 6 |
| BMS_kwhDcChargeTotalModule2 | `36\|28@1+` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 7 |
| BMS_kwhChargeTotalModule4 | `36\|28@1+` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 10 |
| BMS_kwhDcChargeTotalModule4 | `36\|28@1+` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 11 |
| BMS_kwhDcChargeTotalModule1 | `36\|28@1+` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 5 |
| BMS_kwhChargeTotalModule1 | `36\|28@1+` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 4 |
| BMS_kwhChargeTotalModule3 | `36\|28@1+` | 0.001 | 0 |  | KWh | only when BMS_kwhCounter_Id = 8 |

</details>

### 0x2D2 (722) ID2D2BMSVAlimits

8 bytes, every 100 ms, sender in the file: VehicleBus.

<details><summary>4 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| MinVoltage2D2 | `0\|16@1+` | 0.01 | 0 | 0 to 430 | V | BMS Min Voltage |
| MaxVoltage2D2 | `16\|16@1+` | 0.01 | 0 | 0 to 430 | V | BMS Max Voltage |
| MaxChargeCurrent2D2 | `32\|14@1+` | 0.1 | 0 | 0 to 1638.2 | A | BMS Max Charge Current |
| MaxDischargeCurrent2D2 | `48\|14@1+` | 0.128 | 0 | 0 to 2096.9 | A | BMS Max Discharge Current |

</details>

### 0x352 (850) ID352BMS_energyStatus

8 bytes, every 1000 ms, sender in the file: VehicleBus.

<details><summary>7 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| BMS_nominalFullPackEnergy | `0\|11@1+` | 0.1 | 0 | 0 to 204.6 | KWh | 2047 SNA; Batt Full kWh |
| BMS_nominalEnergyRemaining | `11\|11@1+` | 0.1 | 0 | 0 to 204.6 | KWh | 2047 SNA; Batt Remaining kWh |
| BMS_expectedEnergyRemaining | `22\|11@1+` | 0.1 | 0 | 0 to 204.6 | KWh | 2047 SNA |
| BMS_idealEnergyRemaining | `33\|11@1+` | 0.1 | 0 | 0 to 204.6 | KWh | 2047 SNA |
| BMS_energyToChargeComplete | `44\|11@1+` | 0.1 | 0 | 0 to 204.6 | KWh | 2047 SNA; Charge Remaining kWh |
| BMS_energyBuffer | `55\|8@1+` | 0.1 | 0 | 0 to 25.4 | KWh | 255 SNA; Battery Buffer kWh |
| BMS_fullChargeComplete | `63\|1@1+` | 1 | 0 | 0 to 1 |  | Charge Complete |

</details>

### 0x392 (914) ID392BMS_packConfig

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>5 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| BMS_packConfigMultiplexer | `0\|8@1+` | 1 | 0 | 0 to 1 |  | selects which signals the frame carries; 0 Mux0, 1 Mux1 |
| BMS_moduleType | `8\|3@1+` | 1 | 0 | 0 to 4 |  | only when BMS_packConfigMultiplexer = 1; 0 UNKNOWN, 1 E3_NCT, 2 E1_NCT, 3 E3_CT, 4 E1_CT, 5 E1_CP |
| BMS_reservedConfig_0 | `8\|5@1+` | 1 | 0 | 0 to 31 |  | only when BMS_packConfigMultiplexer = 0; 0 BMS_CONFIG_0, 1 BMS_CONFIG_1, 10 BMS_CONFIG_10, 11 BMS_CONFIG_11, 12 BMS_CONFIG_12, 13 BMS_CONFIG_13, 14 BMS_CONFIG_14, 15 BMS_CONFIG_15, ... |
| BMS_packMass | `16\|8@1+` | 1 | 300 | 342 to 469 | kg | only when BMS_packConfigMultiplexer = 1 |
| BMS_platformMaxBusVoltage | `24\|10@1+` | 0.1 | 375 |  | V | only when BMS_packConfigMultiplexer = 1 |

</details>

### 0x252 (594) ID252BMS_powerAvailable

8 bytes, every 100 ms, sender in the file: VehicleBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| BMS_maxRegenPower | `0\|16@1+` | 0.01 | 0 | 0 to 655.35 | kW | BMS Max Regen Power |
| BMS_maxDischargePower | `16\|16@1+` | 0.013 | 0 | 0 to 655.35 | kW | BMS Max Discharge Power |
| BMS_maxStationaryHeatPower | `32\|10@1+` | 0.01 | 0 | 0 to 10.23 | kW | BMS Max Waste Heat Power |
| BMS_notEnoughPowerForHeatPump | `42\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| BMS_powerLimitsState | `48\|1@1+` | 1 | 0 | 0 to 1 |  | 1 POWER_CALCULATED_FOR_DRIVE, 0 POWER_NOT_CALCULATED_FOR_DRIVE |
| BMS_hvacPowerBudget | `50\|10@1+` | 0.02 | 0 | 0 to 20.46 | kW | BMS Max HVAC Power |

</details>

### 0x312 (786) ID312BMSthermal

8 bytes, every 1000 ms, sender in the file: VehicleBus.

<details><summary>9 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| BMSdissipation312 | `0\|10@1+` | 0.02 | 0 | 0 to 20 | kW | Battery Dissipation |
| BMSflowRequest312 | `10\|7@1+` | 0.3 | 0 | 0 to 30 | LPM |  |
| BMSinletActiveCoolTarget312 | `17\|9@1+` | 0.25 | -25 | -25 to 100 | C | Battery Cool Target |
| BMSinletPassiveTarget312 | `26\|9@1+` | 0.25 | -25 | -25 to 100 | C |  |
| BMSinletActiveHeatTarget312 | `35\|9@1+` | 0.25 | -25 | -25 to 100 | C | Battery Heat Target |
| BMSminPackTemperature | `44\|9@1+` | 0.25 | -25 | -25 to 100 | C | Min Battery Temp |
| BMSmaxPackTemperature | `53\|9@1+` | 0.25 | -25 | -25 to 100 | C | Max Battery Temp |
| BMSpcsNoFlowRequest312 | `62\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| BMSnoFlowRequest312 | `63\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x292 (658) ID292BMS_SOC

8 bytes, every 100 ms, sender in the file: VehicleBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| SOCmin292 | `0\|10@1+` | 0.1 | 0 | 0 to 102.3 | % | BMS Min SOC |
| SOCUI292 | `10\|10@1+` | 0.1 | 0 | 0 to 102.3 | % |  |
| SOCmax292 | `20\|10@1+` | 0.1 | 0 | 0 to 102.3 | % | BMS Max SOC |
| SOCave292 | `30\|10@1+` | 0.1 | 0 | 0 to 102.3 | % | BMS Ave SOC |
| BattBeginningOfLifeEnergy292 | `40\|10@1+` | 0.1 | 0 | 0 to 102.3 | kWh | 1023 SNA; HV Battery Original Energy |
| BMS_battTempPct | `50\|8@1+` | 0.4 | 0 | 0 to 100 | % | 255 SNA |

</details>

### 0x132 (306) ID132HVBattAmpVolt

8 bytes, every 10 ms, sender in the file: VehicleBus.

<details><summary>4 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| BattVoltage132 | `0\|16@1+` | 0.01 | 0 | 0 to 655.35 | V | HV Battery Voltage |
| SmoothBattCurrent132 | `16\|16@1-` | -0.1 | 0 | -3276.7 to 3276.7 | A | HV Battery Current |
| RawBattCurrent132 | `32\|16@1-` | -0.05 | 822 | -1138.35 to 2138.4 | A | HV Raw Current, old offset 1000 |
| ChargeHoursRemaining132 | `48\|12@1+` | 1 | 0 | 0 to 4095 | Min | Charge Time Remaining |

</details>

### 0x72A (1834) ID72ABMS_serialNumber

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>15 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| BMS_serialNumberMultiplexer | `0\|1@1+` | 1 | 0 | 0 to 1 |  | selects which signals the frame carries |
| BMS_packSerialNumberByte01 | `8\|8@1+` | 1 | 0 | 0 to 255 |  | only when BMS_serialNumberMultiplexer = 0 |
| BMS_packSerialNumberByte08 | `8\|8@1+` | 1 | 0 | 0 to 255 |  | only when BMS_serialNumberMultiplexer = 1 |
| BMS_packSerialNumberByte02 | `16\|8@1+` | 1 | 0 | 0 to 255 |  | only when BMS_serialNumberMultiplexer = 0 |
| BMS_packSerialNumberByte09 | `16\|8@1+` | 1 | 0 | 0 to 255 |  | only when BMS_serialNumberMultiplexer = 1 |
| BMS_packSerialNumberByte03 | `24\|8@1+` | 1 | 0 | 0 to 255 |  | only when BMS_serialNumberMultiplexer = 0 |
| BMS_packSerialNumberByte10 | `24\|8@1+` | 1 | 0 | 0 to 255 |  | only when BMS_serialNumberMultiplexer = 1 |
| BMS_packSerialNumberByte04 | `32\|8@1+` | 1 | 0 | 0 to 255 |  | only when BMS_serialNumberMultiplexer = 0 |
| BMS_packSerialNumberByte11 | `32\|8@1+` | 1 | 0 | 0 to 255 |  | only when BMS_serialNumberMultiplexer = 1 |
| BMS_packSerialNumberByte05 | `40\|8@1+` | 1 | 0 | 0 to 255 |  | only when BMS_serialNumberMultiplexer = 0 |
| BMS_packSerialNumberByte12 | `40\|8@1+` | 1 | 0 | 0 to 255 |  | only when BMS_serialNumberMultiplexer = 1 |
| BMS_packSerialNumberByte06 | `48\|8@1+` | 1 | 0 | 0 to 255 |  | only when BMS_serialNumberMultiplexer = 0 |
| BMS_packSerialNumberByte13 | `48\|8@1+` | 1 | 0 | 0 to 255 |  | only when BMS_serialNumberMultiplexer = 1 |
| BMS_packSerialNumberByte07 | `56\|8@1+` | 1 | 0 | 0 to 255 |  | only when BMS_serialNumberMultiplexer = 0 |
| BMS_packSerialNumberByte14 | `56\|8@1+` | 1 | 0 | 0 to 255 |  | only when BMS_serialNumberMultiplexer = 1 |

</details>

### 0x332 (818) ID332BattBrickMinMax

6 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>11 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| BattBrickMultiplexer332 | `0\|2@1+` | 1 | 0 |  |  | selects which signals the frame carries |
| BattBrickempMaxNum332 | `2\|4@1+` | 1 | 0 |  |  | only when BattBrickMultiplexer332 = 0 |
| BattBrickVoltageMax332 | `2\|12@1+` | 0.002 | 0 |  | V | only when BattBrickMultiplexer332 = 1; Max Batt Brick V |
| BattBrickTempMinNum332 | `8\|4@1+` | 1 | 0 |  |  | only when BattBrickMultiplexer332 = 0 |
| BattBrickTempMax332 | `16\|8@1+` | 0.5 | -40 |  | C | only when BattBrickMultiplexer332 = 0; Max Batt Brick Temp |
| BattBrickVoltageMin332 | `16\|12@1+` | 0.002 | 0 |  | V | only when BattBrickMultiplexer332 = 1; Min Batt Brick V |
| BattBrickTempMin332 | `24\|8@1+` | 0.5 | -40 |  | C | only when BattBrickMultiplexer332 = 0; Min Batt Brick Temp |
| BattBrickModelTMax332 | `32\|8@1+` | 0.5 | -40 |  | C | only when BattBrickMultiplexer332 = 0 |
| BattBrickVoltageMaxNum332 | `32\|7@1+` | 1 | 1 |  |  | only when BattBrickMultiplexer332 = 1 |
| BattBrickModelTMin332 | `40\|8@1+` | 0.5 | -40 |  | C | only when BattBrickMultiplexer332 = 0 |
| BattBrickVoltageMinNum332 | `40\|7@1+` | 1 | 1 |  |  | only when BattBrickMultiplexer332 = 1 |

</details>

### 0x401 (1025) ID401BrickVoltages

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>113 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| MultiplexSelector | `0\|8@1+` | 1 | 0 |  |  | selects which signals the frame carries |
| StatusFlags | `8\|8@1+` | 1 | 0 |  |  |  |
| Brick0 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 0 |
| Brick3 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 1 |
| Brick6 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 2 |
| Brick9 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 3 |
| Brick12 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 4 |
| Brick15 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 5 |
| Brick18 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 6 |
| Brick21 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 7 |
| Brick24 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 8 |
| Brick27 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 9 |
| Brick30 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 10 |
| Brick34 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 11 |
| Brick36 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 12 |
| Brick39 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 13 |
| Brick42 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 14 |
| Brick45 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 15 |
| Brick48 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 16 |
| Brick51 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 17 |
| Brick54 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 18 |
| Brick57 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 19 |
| Brick60 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 20 |
| Brick63 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 21 |
| Brick66 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 22 |
| Brick69 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 23 |
| Brick72 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 24 |
| Brick75 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 25 |
| Brick78 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 26 |
| Brick81 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 27 |
| Brick84 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 28 |
| Brick87 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 29 |
| Brick90 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 30 |
| Brick93 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 31 |
| Brick96 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 32 |
| Brick99 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 33 |
| Brick102 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 34 |
| Brick105 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 35 |
| Brick108 | `16\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 36 |
| Brick1 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 0 |
| Brick4 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 1 |
| Brick7 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 2 |
| Brick10 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 3 |
| Brick13 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 4 |
| Brick16 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 5 |
| Brick19 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 6 |
| Brick22 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 7 |
| Brick25 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 8 |
| Brick28 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 9 |
| Brick31 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 10 |
| Brick33 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 11 |
| Brick37 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 12 |
| Brick40 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 13 |
| Brick43 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 14 |
| Brick46 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 15 |
| Brick49 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 16 |
| Brick52 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 17 |
| Brick55 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 18 |
| Brick58 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 19 |
| Brick61 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 20 |
| Brick64 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 21 |
| Brick67 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 22 |
| Brick70 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 23 |
| Brick73 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 24 |
| Brick76 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 25 |
| Brick79 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 26 |
| Brick82 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 27 |
| Brick85 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 28 |
| Brick88 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 29 |
| Brick91 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 30 |
| Brick94 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 31 |
| Brick97 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 32 |
| Brick100 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 33 |
| Brick103 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 34 |
| Brick106 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 35 |
| Brick109 | `32\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 36 |
| Brick2 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 0 |
| Brick5 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 1 |
| Brick8 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 2 |
| Brick11 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 3 |
| Brick14 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 4 |
| Brick17 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 5 |
| Brick20 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 6 |
| Brick23 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 7 |
| Brick26 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 8 |
| Brick29 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 9 |
| Brick32 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 10 |
| Brick35 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 11 |
| Brick38 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 12 |
| Brick41 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 13 |
| Brick44 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 14 |
| Brick47 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 15 |
| Brick50 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 16 |
| Brick53 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 17 |
| Brick56 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 18 |
| Brick59 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 19 |
| Brick62 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 20 |
| Brick65 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 21 |
| Brick68 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 22 |
| Brick71 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 23 |
| Brick74 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 24 |
| Brick77 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 25 |
| Brick80 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 26 |
| Brick83 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 27 |
| Brick86 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 28 |
| Brick89 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 29 |
| Brick92 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 30 |
| Brick95 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 31 |
| Brick98 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 32 |
| Brick101 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 33 |
| Brick104 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 34 |
| Brick107 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 35 |
| Brick110 | `48\|16@1+` | 0.0001 | 0 |  | V | only when MultiplexSelector = 36 |

</details>
