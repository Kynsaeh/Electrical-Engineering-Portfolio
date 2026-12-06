# Tesla: Drive Unit

Motors and inverters: torque, speed, temperatures, HV current, oil pump, drive state.

Made by [`Tools/build_can_library.py`](../../Tools/build_can_library.py). Don't edit it by hand: change the script or the original files and run the script again.

| File | Car | Taken from | Messages | Signals |
|---|---|---|---|---|
| [`tesla_model_3_drive_unit_model3dbc.dbc`](tesla_model_3_drive_unit_model3dbc.dbc) | Model 3/Y | [model3dbc (Josh Wardell), Model 3/Y vehicle and chassis buses](https://github.com/joshwardell/model3dbc) | 35 | 519 |
| [`tesla_model_3_drive_unit_opendbc_vehicle.dbc`](tesla_model_3_drive_unit_opendbc_vehicle.dbc) | Model 3 | [opendbc (comma.ai), Model 3 vehicle bus](https://github.com/commaai/opendbc) | 1 | 13 |
| [`tesla_model_3_drive_unit_opendbc_party.dbc`](tesla_model_3_drive_unit_opendbc_party.dbc) | Model 3 | [opendbc (comma.ai), Model 3 party bus](https://github.com/commaai/opendbc) | 5 | 50 |
| [`tesla_model_s_drive_unit_opendbc.dbc`](tesla_model_s_drive_unit_opendbc.dbc) | Model S | [opendbc (comma.ai), Model S](https://github.com/commaai/opendbc) | 3 | 33 |
| [`tesla_model_s_drive_unit_opendbc_powertrain.dbc`](tesla_model_s_drive_unit_opendbc_powertrain.dbc) | Model S | [opendbc (comma.ai), Model S powertrain bus](https://github.com/commaai/opendbc) | 3 | 33 |

**How to read a signal's layout:** `32|16@1-` means it starts at bit 32, is 16 bits
long, is little-endian (`@1`; `@0` is big-endian) and signed (`-`; `+` is unsigned).
The value is raw × scale + offset. IDs are the same number twice: hex as a sniffer
prints it, decimal as the DBC file writes it.

## Model 3/Y, from model3dbc (Josh Wardell), Model 3/Y vehicle and chassis buses

File: [`tesla_model_3_drive_unit_model3dbc.dbc`](tesla_model_3_drive_unit_model3dbc.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x016 | 22 | ID016DI_bmsRequest | 1 |  | 2 |
| 0x1D6 | 470 | ID1D6DI_limits | 5 |  | 38 |
| 0x267 | 615 | ID267DI_vehicleEstimates | 8 |  | 10 |
| 0x335 | 821 | ID335RearDIinfo | 8 |  | 19 |
| 0x656 | 1622 | ID656FrontDIinfo | 8 |  | 19 |
| 0x5D5 | 1493 | ID5D5RearDItemps | 5 |  | 5 |
| 0x556 | 1366 | ID556FrontDItemps | 7 |  | 7 |
| 0x557 | 1367 | ID557FrontThermalControl | 4 |  | 4 |
| 0x5D7 | 1495 | ID5D7RearThermalControl | 4 |  | 4 |
| 0x7D5 | 2005 | ID7D5DIR_debug | 8 |  | 131 |
| 0x757 | 1879 | ID757DIF_debug | 8 |  | 131 |
| 0x2B6 | 694 | ID2B6DI_chassisControlStatus | 2 |  | 8 |
| 0x186 | 390 | ID186DIF_torque | 8 |  | 7 |
| 0x396 | 918 | ID396FrontOilPump | 8 |  | 10 |
| 0x395 | 917 | ID395DIR_oilPump | 8 |  | 10 |
| 0x1D8 | 472 | ID1D8RearTorque | 8 |  | 5 |
| 0x1D4 | 468 | ID1D4FrontTorqueOld | 8 | 10 ms | 1 |
| 0x1D5 | 469 | ID1D5FrontTorque | 8 |  | 2 |
| 0x336 | 822 | ID336MaxPowerRating | 4 | 1000 ms | 3 |
| 0x268 | 616 | ID268SystemPower | 5 | 100 ms | 5 |
| 0x118 | 280 | ID118DriveSystemStatus | 8 | 10 ms | 14 |
| 0x257 | 599 | ID257DIspeed | 8 | 20 ms | 6 |
| 0x376 | 886 | ID376FrontInverterTemps | 8 | 1000 ms | 8 |
| 0x315 | 789 | ID315RearInverterTemps | 8 |  | 8 |
| 0x154 | 340 | ID154RearTorqueOld | 8 | 10 ms | 1 |
| 0x266 | 614 | ID266RearInverterPower | 8 | 10 ms | 6 |
| 0x2E5 | 741 | ID2E5FrontInverterPower | 8 | 1000 ms | 6 |
| 0x2E6 | 742 | ID2E6PlaidFrontPower | 8 |  | 6 |
| 0x269 | 617 | ID269LeftRearPower | 8 |  | 6 |
| 0x27C | 636 | ID27CRightRearPower | 8 |  | 6 |
| 0x108 | 264 | ID108DIR_torque | 8 | 10 ms | 7 |
| 0x126 | 294 | ID126RearHVStatus | 7 | 100 ms | 6 |
| 0x1A5 | 421 | ID1A5FrontHVStatus | 7 |  | 6 |
| 0x127 | 295 | ID127LeftRearHVStatus | 7 |  | 6 |
| 0x12A | 298 | ID12ARightRearHVStatus | 7 |  | 6 |

### 0x016 (22) ID016DI_bmsRequest

1 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>2 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_bmsRequestInterfaceVersion | `0\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DI_bmsOpenContactorsRequest | `4\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x1D6 (470) ID1D6DI_limits

5 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>38 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_limitPCBTemp | `0\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitInverterTemp | `1\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitStatorTemp | `2\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitPoleTemp | `3\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitLimpMode | `4\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitDeltaFluidTemp | `5\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitDischargePower | `6\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitRegenPower | `7\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitMotorCurrent | `8\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitMotorVoltage | `9\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitDriveTorque | `10\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitRegenTorque | `11\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitTCDrive | `12\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitTCRegen | `13\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitShift | `14\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitBaseSpeed | `15\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitIBat | `16\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitDcCapTemp | `17\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitVBatLow | `18\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitVBatHigh | `19\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitMotorSpeed | `20\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitVehicleSpeed | `21\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitDiff | `22\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitGracefulPowerOff | `23\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitIGBTJunctTemp | `24\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitShockTorque | `25\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitOilPumpFluidTemp | `26\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitStatorFrequency | `27\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitClutch | `28\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitObstacleDetection | `29\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitphaseOutBusbarTemp | `30\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitphaseOutBusBarWeldTemp | `31\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitphaseOutLugTemp | `32\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitdcLinkCapTemp | `33\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitnegDcBusbarTemp | `34\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitposDcBusbarTemp | `35\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limitRotorTemp | `36\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_limithvDcCableTemp | `37\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x267 (615) ID267DI_vehicleEstimates

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>10 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_mass | `0\|10@1+` | 5 | 1900 | 1900 to 7010 | kg | Estimated Mass |
| DI_tireFitment | `10\|2@1+` | 1 | 0 | 0 to 3 |  | 3 FITMENT_SNA, 0 FITMENT_SQUARE, 1 FITMENT_STAGGERED |
| DI_trailerDetected | `12\|1@1+` | 1 | 0 | 0 to 1 |  | 1 TRAILER_DETECTED, 0 TRAILER_NOT_DETECTED |
| DI_vehicleEstimatesCounter | `13\|3@1+` | 1 | 0 | 0 to 7 |  |  |
| DI_relativeTireTreadDepth | `16\|6@1-` | 0.2 | 0 | -6.2 to 6.2 | mm | 32 SNA |
| DI_massConfidence | `32\|1@1+` | 1 | 0 | 0 to 1 |  | 1 MASS_CONFIDED, 0 MASS_NOT_CONFIDED |
| DI_gradeEst | `33\|7@1-` | 1 | 0 | -40 to 40 | % | Estimated Grade |
| DI_vehicleEstimatesChecksum | `40\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| DI_gradeEstInternal | `48\|7@1-` | 1 | 0 | -40 to 40 | % |  |
| DI_steeringAngleOffset | `56\|8@1-` | 0.2 | 0 | -25.6 to 25.4 | Deg |  |

</details>

### 0x335 (821) ID335RearDIinfo

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>19 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DIR_infoIndex | `0\|8@1+` | 1 | 0 | 0 to 255 |  | selects which signals the frame carries; 13 DI_INFO_APP_CRC, 17 DI_INFO_APP_GITHASH, 15 DI_INFO_BOOTLOADER_CRC, 18 DI_INFO_BOOTLOADER_GITHASH, 14 DI_INFO_BOOTLOADER_SVN, 10 DI_INFO_BUILD_HWID_COMPONENTID, 0 DI_INFO_DEPRECATED_0, 1 DI_INFO_DEPRECATED_1, ... |
| DIR_appGitHash | `8\|56@1+` | 1 | 0 | 0 to 72057600000000000 |  | only when DIR_infoIndex = 17 |
| DIR_bootGitHash | `8\|56@1+` | 1 | 0 | 0 to 72057600000000000 |  | only when DIR_infoIndex = 18 |
| DIR_buildType | `8\|3@1+` | 1 | 0 | 0 to 4 |  | only when DIR_infoIndex = 10; 2 INFO_LOCAL_BUILD, 4 INFO_MFG_BUILD, 1 INFO_PLATFORM_BUILD, 3 INFO_TRACEABLE_CI_BUILD, 0 INFO_UNKNOWN_BUILD |
| DIR_infoBootLdUdsProtocolVersion | `8\|8@1+` | 1 | 0 | 0 to 255 |  | only when DIR_infoIndex = 20 |
| DIR_oilPumpBuildType | `8\|3@1+` | 1 | 0 | 0 to 4 |  | only when DIR_infoIndex = 16; 2 INFO_LOCAL_BUILD, 4 INFO_MFG_BUILD, 1 INFO_PLATFORM_BUILD, 3 INFO_TRACEABLE_CI_BUILD, 0 INFO_UNKNOWN_BUILD |
| DIR_platformTyp | `8\|8@1+` | 1 | 0 | 0 to 255 |  | only when DIR_infoIndex = 19 |
| DIR_subcomponentGitHash | `8\|56@1+` | 1 | 0 | 0 to 72057600000000000 |  | only when DIR_infoIndex = 31 |
| DIR_buildConfigurationId | `16\|16@1+` | 1 | 0 | 0 to 65535 |  | only when DIR_infoIndex = 10 |
| DIR_oilPumpAppCrc | `16\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when DIR_infoIndex = 16 |
| DIR_pcbaId | `16\|8@1+` | 1 | 0 | 0 to 255 |  | only when DIR_infoIndex = 11 |
| DIR_assemblyId | `24\|8@1+` | 1 | 0 | 0 to 255 |  | only when DIR_infoIndex = 11 |
| DIR_applicationCrc | `32\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when DIR_infoIndex = 13 |
| DIR_bootloaderCrc | `32\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when DIR_infoIndex = 20 |
| DIR_hardwareId | `32\|8@1+` | 1 | 0 | 0 to 252 |  | only when DIR_infoIndex = 10; 252 CONFIGURABLE_HWID_PLACEHOLDER |
| DIR_usageId | `32\|16@1+` | 1 | 0 | 0 to 65535 |  | only when DIR_infoIndex = 11 |
| DIR_FPGA_version | `48\|8@1+` | 1 | 0 | 0 to 255 |  | only when DIR_infoIndex = 16; 254 FPGA_VERSION_LOCAL_BUILD, 255 FPGA_VERSION_SNA |
| DIR_componentId | `48\|16@1+` | 1 | 0 | 0 to 65535 |  | only when DIR_infoIndex = 10 |
| DIR_subUsageId | `48\|16@1+` | 1 | 0 | 0 to 65535 |  | only when DIR_infoIndex = 11 |

</details>

### 0x656 (1622) ID656FrontDIinfo

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>19 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DIF_infoIndex | `0\|8@1+` | 1 | 0 | 0 to 255 |  | selects which signals the frame carries; 13 DI_INFO_APP_CRC, 17 DI_INFO_APP_GITHASH, 15 DI_INFO_BOOTLOADER_CRC, 18 DI_INFO_BOOTLOADER_GITHASH, 14 DI_INFO_BOOTLOADER_SVN, 10 DI_INFO_BUILD_HWID_COMPONENTID, 0 DI_INFO_DEPRECATED_0, 1 DI_INFO_DEPRECATED_1, ... |
| DIF_appGitHash | `8\|56@1+` | 1 | 0 | 0 to 72057600000000000 |  | only when DIF_infoIndex = 17 |
| DIF_bootGitHash | `8\|56@1+` | 1 | 0 | 0 to 72057600000000000 |  | only when DIF_infoIndex = 18 |
| DIF_buildType | `8\|3@1+` | 1 | 0 | 0 to 4 |  | only when DIF_infoIndex = 10; 2 INFO_LOCAL_BUILD, 4 INFO_MFG_BUILD, 1 INFO_PLATFORM_BUILD, 3 INFO_TRACEABLE_CI_BUILD, 0 INFO_UNKNOWN_BUILD |
| DIF_infoBootLdUdsProtocolVersion | `8\|8@1+` | 1 | 0 | 0 to 255 |  | only when DIF_infoIndex = 20 |
| DIF_oilPumpBuildType | `8\|3@1+` | 1 | 0 | 0 to 4 |  | only when DIF_infoIndex = 16; 2 INFO_LOCAL_BUILD, 4 INFO_MFG_BUILD, 1 INFO_PLATFORM_BUILD, 3 INFO_TRACEABLE_CI_BUILD, 0 INFO_UNKNOWN_BUILD |
| DIF_platformTyp | `8\|8@1+` | 1 | 0 | 0 to 255 |  | only when DIF_infoIndex = 19 |
| DIF_subcomponentGitHash | `8\|56@1+` | 1 | 0 | 0 to 72057600000000000 |  | only when DIF_infoIndex = 31 |
| DIF_buildConfigurationId | `16\|16@1+` | 1 | 0 | 0 to 65535 |  | only when DIF_infoIndex = 10 |
| DIF_oilPumpAppCrc | `16\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when DIF_infoIndex = 16 |
| DIF_pcbaId | `16\|8@1+` | 1 | 0 | 0 to 255 |  | only when DIF_infoIndex = 11 |
| DIF_assemblyId | `24\|8@1+` | 1 | 0 | 0 to 255 |  | only when DIF_infoIndex = 11 |
| DIF_applicationCrc | `32\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when DIF_infoIndex = 13 |
| DIF_bootloaderCrc | `32\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when DIF_infoIndex = 20 |
| DIF_hardwareId | `32\|8@1+` | 1 | 0 | 0 to 252 |  | only when DIF_infoIndex = 10; 252 CONFIGURABLE_HWID_PLACEHOLDER |
| DIF_usageId | `32\|16@1+` | 1 | 0 | 0 to 65535 |  | only when DIF_infoIndex = 11 |
| DIF_FPGA_version | `48\|8@1+` | 1 | 0 | 0 to 255 |  | only when DIF_infoIndex = 16; 254 FPGA_VERSION_LOCAL_BUILD, 255 FPGA_VERSION_SNA |
| DIF_componentId | `48\|16@1+` | 1 | 0 | 0 to 65535 |  | only when DIF_infoIndex = 10 |
| DIF_subUsageId | `48\|16@1+` | 1 | 0 | 0 to 65535 |  | only when DIF_infoIndex = 11 |

</details>

### 0x5D5 (1493) ID5D5RearDItemps

5 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>5 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_ph1Temp | `0\|8@1+` | 1 | -40 | -40 to 120 | C |  |
| DI_ph2Temp | `8\|8@1+` | 1 | -40 | -40 to 120 | C |  |
| DI_ph3Temp | `16\|8@1+` | 1 | -40 | -40 to 120 | C |  |
| DI_pcbTemp2 | `24\|8@1+` | 1 | -40 | -40 to 150 | C |  |
| DI_IGBTJunctTemp | `32\|8@1+` | 1 | -40 | -40 to 200 | C | 255 SNA |

</details>

### 0x556 (1366) ID556FrontDItemps

7 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>7 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DIF_ph1Temp | `0\|8@1+` | 1 | -40 | -40 to 120 | C |  |
| DIF_ph2Temp | `8\|8@1+` | 1 | -40 | -40 to 120 | C |  |
| DIF_ph3Temp | `16\|8@1+` | 1 | -40 | -40 to 120 | C |  |
| DIF_pcbTemp2 | `24\|8@1+` | 1 | -40 | -40 to 150 | C |  |
| DIF_IGBTJunctTemp | `32\|8@1+` | 1 | -40 | -40 to 200 | C | 255 SNA |
| DIF_lashAngle | `40\|10@1+` | 0.06 | 0 | 0 to 60 | Deg |  |
| DIF_lashCheckCount | `50\|6@1+` | 1 | 0 | 0 to 63 |  |  |

</details>

### 0x557 (1367) ID557FrontThermalControl

4 bytes, send rate not in the file, sender in the file: VehicleBus.
Note in the file: swapped with 5D7 in old firmware

<details><summary>4 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DIS_passiveInletTempReq | `0\|8@1+` | 1 | -40 | -40 to 120 | C |  |
| DIS_activeInletTempReq | `8\|8@1+` | 1 | -40 | -40 to 120 | C |  |
| DIS_coolantFlowReq | `16\|8@1+` | 0.2 | 0 | 0 to 50 | LPM |  |
| DIS_oilFlowReq | `24\|8@1+` | 0.06 | 0 | 0 to 15 | LPM |  |

</details>

### 0x5D7 (1495) ID5D7RearThermalControl

4 bytes, send rate not in the file, sender in the file: VehicleBus.
Note in the file: swapped with 557 in old firmware

<details><summary>4 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_passiveInletTempReq | `0\|8@1+` | 1 | -40 | -40 to 120 | C |  |
| DI_activeInletTempReq | `8\|8@1+` | 1 | -40 | -40 to 120 | C |  |
| DI_coolantFlowReq | `16\|8@1+` | 0.2 | 0 | 0 to 50 | LPM |  |
| DI_oilFlowReq | `24\|8@1+` | 0.06 | 0 | 0 to 15 | LPM |  |

</details>

### 0x7D5 (2005) ID7D5DIR_debug

8 bytes, send rate not in the file, sender in the file: VehicleBus.
Note in the file: swapped with 757 in old firmware

<details><summary>131 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DIR_debugSelector | `0\|8@1+` | 1 | 0 | 0 to 255 |  | selects which signals the frame carries |
| DIR_cpu10HzMin | `8\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 66 |
| DIR_cpu1kHzMin | `8\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 67 |
| DIR_dcCapTemp | `8\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIR_debugSelector = 64 |
| DIR_gainScale | `8\|8@1+` | 0.01 | 0 | 0 to 2.55 | scale | only when DIR_debugSelector = 37 |
| DIR_gateDriveSupplyState | `8\|2@1+` | 1 | 0 | 0 to 3 |  | only when DIR_debugSelector = 50; 0 PSTG_GD_SUPPLY_DOWN, 3 PSTG_GD_SUPPLY_FALLING, 1 PSTG_GD_SUPPLY_RISING, 2 PSTG_GD_SUPPLY_UP |
| DIR_hwFaultCount | `8\|4@1+` | 1 | 0 | 0 to 15 |  | only when DIR_debugSelector = 69 |
| DIR_lmScale | `8\|8@1+` | 0.004 | 0 | 0 to 1.02 | scale | only when DIR_debugSelector = 36 |
| DIR_motorType | `8\|6@1+` | 1 | 0 | 0 to 32 |  | only when DIR_debugSelector = 128; 8 DI_MOTOR_F1A, 10 DI_MOTOR_F1AC, 11 DI_MOTOR_F2AB, 12 DI_MOTOR_F2AC, 13 DI_MOTOR_F2AD, 14 DI_MOTOR_F2AE, 26 DI_MOTOR_F2AE_AL, 15 DI_MOTOR_F2APMSRM, ... |
| DIR_offsetA | `8\|8@1-` | 0.1 | 0 | -12.8 to 12.7 | A | only when DIR_debugSelector = 32 |
| DIR_offsetB | `8\|8@1-` | 0.1 | 0 | -12.8 to 12.7 | A | only when DIR_debugSelector = 33 |
| DIR_oilPumpMotorSpeed | `8\|8@1+` | 40 | 0 | 0 to 10200 | RPM | only when DIR_debugSelector = 46 |
| DIR_phaseOutBusbarTemp | `8\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIR_debugSelector = 70 |
| DIR_pwrSatChargeCurrent | `8\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 42 |
| DIR_pwrSatDischargeCurrent | `8\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 40 |
| DIR_resolverOffsetCos | `8\|8@1+` | 0.015 | 0 | 0 to 3.3 | V | only when DIR_debugSelector = 48 |
| DIR_rotorOffsetEst | `8\|12@1-` | 0.01 | 0 | -20 to 20 | deg | only when DIR_debugSelector = 43 |
| DIR_rotorOffsetLearningState | `8\|4@1+` | 1 | 0 | 0 to 9 |  | only when DIR_debugSelector = 63; 9 ROL_NUM_STATES, 2 ROL_STATE_ACCELERATE, 5 ROL_STATE_CORRECT, 8 ROL_STATE_DONE, 0 ROL_STATE_INIT, 4 ROL_STATE_MEASURE, 3 ROL_STATE_SHIFT, 6 ROL_STATE_VERIFY, ... |
| DIR_rsScale | `8\|8@1+` | 0.01 | 0 | 0 to 2.55 | scale | only when DIR_debugSelector = 34 |
| DIR_soptTimeToTrip | `8\|8@1+` | 0.05 | 0 | 0 to 10 | ms | only when DIR_debugSelector = 49 |
| DIR_ssmState | `8\|4@1+` | 1 | 0 | 0 to 8 |  | only when DIR_debugSelector = 38; 5 SSM_STATE_ABORT, 4 SSM_STATE_ENABLE, 8 SSM_STATE_FAULT, 2 SSM_STATE_IDLE, 7 SSM_STATE_RETRY, 3 SSM_STATE_STANDBY, 0 SSM_STATE_START, 1 SSM_STATE_UNAVAILABLE, ... |
| DIR_statorEndWindingTemp | `8\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIR_debugSelector = 72 |
| DIR_systemStack | `8\|8@1+` | 0.4 | 0 | 0 to 100 | % | only when DIR_debugSelector = 68 |
| DIR_tqSatThermal | `8\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 39 |
| DIR_tqScaleDifferential | `8\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 35 |
| DIR_veMassInvRaw | `8\|12@1+` | 1e-07 | 0.0001 | 0.0001 to 0.0005 | 1/kg | only when DIR_debugSelector = 41 |
| DIR_gateDriveState | `10\|3@1+` | 1 | 0 | 0 to 4 |  | only when DIR_debugSelector = 50; 3 PSTG_GD_STATE_CONFIGURED, 2 PSTG_GD_STATE_CONFIGURING, 0 PSTG_GD_STATE_INIT, 4 PSTG_GD_STATE_NOT_CONFIGURED, 1 PSTG_GD_STATE_SELFTEST |
| DIR_usmState | `12\|3@1+` | 1 | 0 | 0 to 7 |  | only when DIR_debugSelector = 38; 3 USM_STATE_ABORT, 4 USM_STATE_ENABLE, 5 USM_STATE_FAULT, 2 USM_STATE_RETRY, 1 USM_STATE_STANDBY, 0 USM_STATE_START, 6 USM_STATE_UNAVAILABLE, 7 USM_STATE_WAIT_FOR_RETRY |
| DIR_powerStageSafeState | `13\|2@1+` | 1 | 0 | 0 to 3 |  | only when DIR_debugSelector = 50; 2 PSTG_SAFESTATE_3PS_HIGH, 3 PSTG_SAFESTATE_3PS_LOW, 1 PSTG_SAFESTATE_ALL_OFF, 0 PSTG_SAFESTATE_NONE |
| DIR_busbarTemp | `16\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIR_debugSelector = 64 |
| DIR_cpu10HzAvg | `16\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 66 |
| DIR_cpu1HzMin | `16\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 128 |
| DIR_cpu1kHzAvg | `16\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 67 |
| DIR_cpuIDWord0 | `16\|16@1+` | 1 | 0 | 0 to 65535 |  | only when DIR_debugSelector = 131 |
| DIR_cpuIDWord1 | `16\|16@1+` | 1 | 0 | 0 to 65535 |  | only when DIR_debugSelector = 132 |
| DIR_dcCableCurrentEst | `16\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | A | only when DIR_debugSelector = 37 |
| DIR_fluxState | `16\|4@1+` | 1 | 0 | 0 to 10 |  | only when DIR_debugSelector = 42; 5 DI_FLUXSTATE_ENABLED, 9 DI_FLUXSTATE_FAULT, 4 DI_FLUXSTATE_FLUX_DOWN, 3 DI_FLUXSTATE_FLUX_UP, 6 DI_FLUXSTATE_ICONTROL, 2 DI_FLUXSTATE_STANDBY, 0 DI_FLUXSTATE_START, 10 DI_FLUXSTATE_STATIONARY_WASTE, ... |
| DIR_idleStack | `16\|8@1+` | 0.4 | 0 | 0 to 100 | % | only when DIR_debugSelector = 68 |
| DIR_motorIA | `16\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when DIR_debugSelector = 32 |
| DIR_oilPumpPhaseVoltage | `16\|8@1+` | 0.1 | 0 | 0 to 25.4 | V | only when DIR_debugSelector = 46; 255 SNA |
| DIR_peakIQref | `16\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when DIR_debugSelector = 38 |
| DIR_phaseOutBusbarWeldTemp | `16\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIR_debugSelector = 70 |
| DIR_pwrSatMaxDischargePower | `16\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 39 |
| DIR_resolverCosRmsSquared | `16\|8@1+` | 0.005 | 0 | 0 to 1 | 1 | only when DIR_debugSelector = 52 |
| DIR_resolverOffsetSin | `16\|8@1+` | 0.015 | 0 | 0 to 3.3 | V | only when DIR_debugSelector = 48 |
| DIR_rotorFlux | `16\|16@1+` | 0.0001 | 0 | 0 to 6.5535 | Wb | only when DIR_debugSelector = 47 |
| DIR_rotorMaxMagnetTemp | `16\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIR_debugSelector = 72 |
| DIR_soptTripDelay | `16\|8@1+` | 0.05 | 0 | 0 to 10 | ms | only when DIR_debugSelector = 49 |
| DIR_statorFluxRef | `16\|16@1+` | 0.0001 | 0 | 0 to 6.5535 | Wb | only when DIR_debugSelector = 35 |
| DIR_statorIDref | `16\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | A | only when DIR_debugSelector = 33 |
| DIR_statorIQref | `16\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | A | only when DIR_debugSelector = 34 |
| DIR_statorVDFiltered | `16\|16@1-` | 4e-05 | 0 | -1.31072 to 1.31068 | mindex | only when DIR_debugSelector = 63 |
| DIR_statorVQ | `16\|16@1-` | 4e-05 | 0 | -1.31072 to 1.31068 | mindex | only when DIR_debugSelector = 36 |
| DIR_sysHeatPowerOptimal | `16\|8@1+` | 0.08 | 0 | 0 to 20 | kW | only when DIR_debugSelector = 50 |
| DIR_tcMaxRequest | `16\|8@1+` | 5 | 0 | 0 to 1275 | Nm | only when DIR_debugSelector = 40; 255 SNA |
| DIR_rotorOffsetMean | `20\|12@1-` | 0.01 | 0 | -20 to 20 | deg | only when DIR_debugSelector = 43 |
| DIR_veResForce | `20\|12@1-` | 0.0005 | 0 | -1.024 to 1.0235 | G | only when DIR_debugSelector = 41 |
| DIR_cpu100HzMin | `24\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 66 |
| DIR_cpu1HzAvg | `24\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 128 |
| DIR_cpu20kHzMin | `24\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 67 |
| DIR_decodeHardwareStack | `24\|8@1+` | 0.4 | 0 | 0 to 100 | % | only when DIR_debugSelector = 68 |
| DIR_llsScale | `24\|8@1+` | 0.004 | 0 | 0 to 1.02 | scale | only when DIR_debugSelector = 42 |
| DIR_oilPumpPressureEstimateMax | `24\|8@1+` | 2 | 0 | 0 to 500 | kPa | only when DIR_debugSelector = 46; 255 SNA |
| DIR_pcsTemp | `24\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIR_debugSelector = 64 |
| DIR_phaseOutLugTemp | `24\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIR_debugSelector = 70 |
| DIR_pwrSatMaxRegenPower | `24\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 39 |
| DIR_resolverPhaseOffset | `24\|8@1+` | 0.1 | 7.5 | 7.5 to 32.5 | us | only when DIR_debugSelector = 48 |
| DIR_resolverSinRmsSquared | `24\|8@1+` | 0.005 | 0 | 0 to 1 | 1 | only when DIR_debugSelector = 52 |
| DIR_soptTimeToOff | `24\|11@1+` | 0.05 | 0 | 0 to 100 | ms | only when DIR_debugSelector = 49 |
| DIR_tcMinRequest | `24\|8@1+` | 5 | 0 | 0 to 1275 | Nm | only when DIR_debugSelector = 40; 255 SNA |
| DIR_cpu100HzAvg | `32\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 66 |
| DIR_cpu20kHzAvg | `32\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 67 |
| DIR_cpuIDWord2 | `32\|16@1+` | 1 | 0 | 0 to 65535 |  | only when DIR_debugSelector = 132 |
| DIR_crc | `32\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when DIR_debugSelector = 131 |
| DIR_currentLimit | `32\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when DIR_debugSelector = 41 |
| DIR_dcCableHeat | `32\|16@1+` | 0.001 | 0 | 0 to 65.535 | kA2s | only when DIR_debugSelector = 47 |
| DIR_dcLinkCapTemp | `32\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIR_debugSelector = 70 |
| DIR_driveUnitOdometer | `32\|32@1+` | 10 | 0 | 0 to 42949700000 | rev | only when DIR_debugSelector = 69 |
| DIR_eepromStack | `32\|8@1+` | 0.4 | 0 | 0 to 100 | % | only when DIR_debugSelector = 68 |
| DIR_llrScale | `32\|8@1+` | 0.015 | 0 | 0 to 3.825 | scale | only when DIR_debugSelector = 42 |
| DIR_loadAngleMargin | `32\|16@1-` | 0.0003 | 0 | -4 to 4 | rad | only when DIR_debugSelector = 37 |
| DIR_motorIAavg | `32\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | A | only when DIR_debugSelector = 38 |
| DIR_motorIB | `32\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when DIR_debugSelector = 32 |
| DIR_oilPumpPressureExpectedMin | `32\|8@1+` | 2 | 0 | 0 to 500 | kPa | only when DIR_debugSelector = 46; 255 SNA |
| DIR_resolverCommonGain | `32\|8@1+` | 0.025 | 0 | 0 to 5 | 1 | only when DIR_debugSelector = 48 |
| DIR_resolverCosFiltered | `32\|8@1-` | 0.01 | 0 | -1 to 1 | 1 | only when DIR_debugSelector = 52 |
| DIR_statorFluxFdb | `32\|16@1+` | 0.0001 | 0 | 0 to 6.5535 | Wb | only when DIR_debugSelector = 35 |
| DIR_statorIDfdb | `32\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | A | only when DIR_debugSelector = 33 |
| DIR_statorIQfdb | `32\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | A | only when DIR_debugSelector = 34 |
| DIR_statorTemp1 | `32\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIR_debugSelector = 64 |
| DIR_statorVD | `32\|16@1-` | 4e-05 | 0 | -1.31072 to 1.31068 | mindex | only when DIR_debugSelector = 36 |
| DIR_statorVQFiltered | `32\|16@1-` | 4e-05 | 0 | -1.31072 to 1.31068 | mindex | only when DIR_debugSelector = 63 |
| DIR_tqSatMotorVoltage | `32\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 39 |
| DIR_tqSatUiDriveTorque | `32\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 40 |
| DIR_controlStack | `40\|8@1+` | 0.4 | 0 | 0 to 100 | % | only when DIR_debugSelector = 67 |
| DIR_cpu10msMin | `40\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 66 |
| DIR_hvDcCableTemp | `40\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIR_debugSelector = 70 |
| DIR_loadAngle | `40\|16@1-` | 0.0003 | 0 | -4 to 4 | rad | only when DIR_debugSelector = 42 |
| DIR_resolverReady | `40\|1@1+` | 1 | 0 | 0 to 1 |  | only when DIR_debugSelector = 48 |
| DIR_resolverSinFiltered | `40\|8@1-` | 0.01 | 0 | -1 to 1 | 1 | only when DIR_debugSelector = 52 |
| DIR_soptMaxCurrentMagSqrd | `40\|16@1+` | 100 | 0 | 0 to 6553500 | A2 | only when DIR_debugSelector = 49 |
| DIR_statorTemp2 | `40\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIR_debugSelector = 64 |
| DIR_tqSatMotorCurrent | `40\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 39 |
| DIR_tqSatUiRegenTorque | `40\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 40 |
| DIR_udsStack | `40\|8@1+` | 0.4 | 0 | 0 to 100 | % | only when DIR_debugSelector = 68 |
| DIR_resolverNoCarrier | `41\|1@1+` | 1 | 0 | 0 to 1 |  | only when DIR_debugSelector = 48 |
| DIR_resolverNoPhaseLock | `42\|1@1+` | 1 | 0 | 0 to 1 |  | only when DIR_debugSelector = 48 |
| DIR_resolverClaMIA | `43\|1@1+` | 1 | 0 | 0 to 1 |  | only when DIR_debugSelector = 48 |
| DIR_cpuIDWord3 | `48\|16@1+` | 1 | 0 | 0 to 65535 |  | only when DIR_debugSelector = 132 |
| DIR_internalAngleFilt | `48\|16@1+` | 0.0003 | 0 | 0 to 8 | rad | only when DIR_debugSelector = 37 |
| DIR_magnetTempEst | `48\|8@1+` | 1 | -40 | -40 to 180 | C | only when DIR_debugSelector = 47; 0 SNA |
| DIR_module10HzStack | `48\|8@1+` | 0.4 | 0 | 0 to 100 | % | only when DIR_debugSelector = 66 |
| DIR_motorIBavg | `48\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | A | only when DIR_debugSelector = 38 |
| DIR_motorIC | `48\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when DIR_debugSelector = 32 |
| DIR_motorV | `48\|16@1+` | 2e-05 | 0 | 0 to 1.3107 | mindex | only when DIR_debugSelector = 34 |
| DIR_negDcBusbarTemp | `48\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIR_debugSelector = 70 |
| DIR_peakFlux | `48\|16@1+` | 0.0001 | 0 | 0 to 6.5535 | Wb | only when DIR_debugSelector = 36 |
| DIR_pwmState | `48\|2@1+` | 1 | 0 | 0 to 3 |  | only when DIR_debugSelector = 63; 1 PWMSTATE_DPWM2, 2 PWMSTATE_OPWM1, 3 PWMSTATE_OPWM2, 0 PWMSTATE_SVPWM |
| DIR_pwrSatMaxBusVoltage | `48\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 39 |
| DIR_resolverErrorRmsSquared | `48\|8@1+` | 0.005 | 0 | 0 to 1 | 1 | only when DIR_debugSelector = 52 |
| DIR_systemTorqueCommand | `48\|16@1-` | 0.035 | 0 | -1146.88 to 1146.85 | Nm | only when DIR_debugSelector = 35 |
| DIR_torquePerAmp | `48\|16@1+` | 0.0001 | 0 | 0 to 6.5535 | Nm/A | only when DIR_debugSelector = 33 |
| DIR_tqScaleMaxMotorSpeed | `48\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 40 |
| DIR_wasteCurrentLimit | `48\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when DIR_debugSelector = 41 |
| DIR_xcpStack | `48\|8@1+` | 0.4 | 0 | 0 to 100 | % | only when DIR_debugSelector = 68 |
| DIR_immobilizerStack | `56\|8@1+` | 0.4 | 0 | 0 to 100 | % | only when DIR_debugSelector = 68 |
| DIR_posDcBusbarTemp | `56\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIR_debugSelector = 70 |
| DIR_pwrSatMinBusVoltage | `56\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 39 |
| DIR_tqScaleShift | `56\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIR_debugSelector = 40 |
| DIR_brakeSwitchNO | `62\|1@1+` | 1 | 0 | 0 to 1 |  | only when DIR_debugSelector = 42 |
| DIR_brakeSwitchNC | `63\|1@1+` | 1 | 0 | 0 to 1 |  | only when DIR_debugSelector = 42 |

</details>

### 0x757 (1879) ID757DIF_debug

8 bytes, send rate not in the file, sender in the file: VehicleBus.
Note in the file: swapped with 7D5 in old firmware

<details><summary>131 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DIF_debugSelector | `0\|8@1+` | 1 | 0 | 0 to 255 |  | selects which signals the frame carries |
| DIF_cpu10HzMin | `8\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 66 |
| DIF_cpu1kHzMin | `8\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 67 |
| DIF_dcCapTemp | `8\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIF_debugSelector = 64 |
| DIF_gainScale | `8\|8@1+` | 0.01 | 0 | 0 to 2.55 | scale | only when DIF_debugSelector = 37 |
| DIF_gateDriveSupplyState | `8\|2@1+` | 1 | 0 | 0 to 3 |  | only when DIF_debugSelector = 50; 0 PSTG_GD_SUPPLY_DOWN, 3 PSTG_GD_SUPPLY_FALLING, 1 PSTG_GD_SUPPLY_RISING, 2 PSTG_GD_SUPPLY_UP |
| DIF_hwFaultCount | `8\|4@1+` | 1 | 0 | 0 to 15 |  | only when DIF_debugSelector = 69 |
| DIF_lmScale | `8\|8@1+` | 0.004 | 0 | 0 to 1.02 | scale | only when DIF_debugSelector = 36 |
| DIF_motorType | `8\|6@1+` | 1 | 0 | 0 to 32 |  | only when DIF_debugSelector = 128; 8 DI_MOTOR_F1A, 10 DI_MOTOR_F1AC, 11 DI_MOTOR_F2AB, 12 DI_MOTOR_F2AC, 13 DI_MOTOR_F2AD, 14 DI_MOTOR_F2AE, 26 DI_MOTOR_F2AE_AL, 15 DI_MOTOR_F2APMSRM, ... |
| DIF_offsetA | `8\|8@1-` | 0.1 | 0 | -12.8 to 12.7 | A | only when DIF_debugSelector = 32 |
| DIF_offsetB | `8\|8@1-` | 0.1 | 0 | -12.8 to 12.7 | A | only when DIF_debugSelector = 33 |
| DIF_oilPumpMotorSpeed | `8\|8@1+` | 40 | 0 | 0 to 10200 | RPM | only when DIF_debugSelector = 46 |
| DIF_phaseOutBusbarTemp | `8\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIF_debugSelector = 70 |
| DIF_pwrSatChargeCurrent | `8\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 42 |
| DIF_pwrSatDischargeCurrent | `8\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 40 |
| DIF_resolverOffsetCos | `8\|8@1+` | 0.015 | 0 | 0 to 3.3 | V | only when DIF_debugSelector = 48 |
| DIF_rotorOffsetEst | `8\|12@1-` | 0.01 | 0 | -20 to 20 | deg | only when DIF_debugSelector = 43 |
| DIF_rotorOffsetLearningState | `8\|4@1+` | 1 | 0 | 0 to 9 |  | only when DIF_debugSelector = 63; 9 ROL_NUM_STATES, 2 ROL_STATE_ACCELERATE, 5 ROL_STATE_CORRECT, 8 ROL_STATE_DONE, 0 ROL_STATE_INIT, 4 ROL_STATE_MEASURE, 3 ROL_STATE_SHIFT, 6 ROL_STATE_VERIFY, ... |
| DIF_rsScale | `8\|8@1+` | 0.01 | 0 | 0 to 2.55 | scale | only when DIF_debugSelector = 34 |
| DIF_soptTimeToTrip | `8\|8@1+` | 0.05 | 0 | 0 to 10 | ms | only when DIF_debugSelector = 49 |
| DIF_ssmState | `8\|4@1+` | 1 | 0 | 0 to 8 |  | only when DIF_debugSelector = 38; 5 SSM_STATE_ABORT, 4 SSM_STATE_ENABLE, 8 SSM_STATE_FAULT, 2 SSM_STATE_IDLE, 7 SSM_STATE_RETRY, 3 SSM_STATE_STANDBY, 0 SSM_STATE_START, 1 SSM_STATE_UNAVAILABLE, ... |
| DIF_statorEndWindingTemp | `8\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIF_debugSelector = 72 |
| DIF_systemStack | `8\|8@1+` | 0.4 | 0 | 0 to 100 | % | only when DIF_debugSelector = 68 |
| DIF_tqSatThermal | `8\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 39 |
| DIF_tqScaleDifferential | `8\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 35 |
| DIF_veMassInvRaw | `8\|12@1+` | 1e-07 | 0.0001 | 0.0001 to 0.0005 | 1/kg | only when DIF_debugSelector = 41 |
| DIF_gateDriveState | `10\|3@1+` | 1 | 0 | 0 to 4 |  | only when DIF_debugSelector = 50; 3 PSTG_GD_STATE_CONFIGURED, 2 PSTG_GD_STATE_CONFIGURING, 0 PSTG_GD_STATE_INIT, 4 PSTG_GD_STATE_NOT_CONFIGURED, 1 PSTG_GD_STATE_SELFTEST |
| DIF_usmState | `12\|3@1+` | 1 | 0 | 0 to 7 |  | only when DIF_debugSelector = 38; 3 USM_STATE_ABORT, 4 USM_STATE_ENABLE, 5 USM_STATE_FAULT, 2 USM_STATE_RETRY, 1 USM_STATE_STANDBY, 0 USM_STATE_START, 6 USM_STATE_UNAVAILABLE, 7 USM_STATE_WAIT_FOR_RETRY |
| DIF_powerStageSafeState | `13\|2@1+` | 1 | 0 | 0 to 3 |  | only when DIF_debugSelector = 50; 2 PSTG_SAFESTATE_3PS_HIGH, 3 PSTG_SAFESTATE_3PS_LOW, 1 PSTG_SAFESTATE_ALL_OFF, 0 PSTG_SAFESTATE_NONE |
| DIF_busbarTemp | `16\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIF_debugSelector = 64 |
| DIF_cpu10HzAvg | `16\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 66 |
| DIF_cpu1HzMin | `16\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 128 |
| DIF_cpu1kHzAvg | `16\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 67 |
| DIF_cpuIDWord0 | `16\|16@1+` | 1 | 0 | 0 to 65535 |  | only when DIF_debugSelector = 131 |
| DIF_cpuIDWord1 | `16\|16@1+` | 1 | 0 | 0 to 65535 |  | only when DIF_debugSelector = 132 |
| DIF_dcCableCurrentEst | `16\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | A | only when DIF_debugSelector = 37 |
| DIF_fluxState | `16\|4@1+` | 1 | 0 | 0 to 10 |  | only when DIF_debugSelector = 42; 5 DI_FLUXSTATE_ENABLED, 9 DI_FLUXSTATE_FAULT, 4 DI_FLUXSTATE_FLUX_DOWN, 3 DI_FLUXSTATE_FLUX_UP, 6 DI_FLUXSTATE_ICONTROL, 2 DI_FLUXSTATE_STANDBY, 0 DI_FLUXSTATE_START, 10 DI_FLUXSTATE_STATIONARY_WASTE, ... |
| DIF_idleStack | `16\|8@1+` | 0.4 | 0 | 0 to 100 | % | only when DIF_debugSelector = 68 |
| DIF_motorIA | `16\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when DIF_debugSelector = 32 |
| DIF_oilPumpPhaseVoltage | `16\|8@1+` | 0.1 | 0 | 0 to 25.4 | V | only when DIF_debugSelector = 46; 255 SNA |
| DIF_peakIQref | `16\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when DIF_debugSelector = 38 |
| DIF_phaseOutBusbarWeldTemp | `16\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIF_debugSelector = 70 |
| DIF_pwrSatMaxDischargePower | `16\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 39 |
| DIF_resolverCosRmsSquared | `16\|8@1+` | 0.005 | 0 | 0 to 1 | 1 | only when DIF_debugSelector = 52 |
| DIF_resolverOffsetSin | `16\|8@1+` | 0.015 | 0 | 0 to 3.3 | V | only when DIF_debugSelector = 48 |
| DIF_rotorFlux | `16\|16@1+` | 0.0001 | 0 | 0 to 6.5535 | Wb | only when DIF_debugSelector = 47 |
| DIF_rotorMaxMagnetTemp | `16\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIF_debugSelector = 72 |
| DIF_soptTripDelay | `16\|8@1+` | 0.05 | 0 | 0 to 10 | ms | only when DIF_debugSelector = 49 |
| DIF_statorFluxRef | `16\|16@1+` | 0.0001 | 0 | 0 to 6.5535 | Wb | only when DIF_debugSelector = 35 |
| DIF_statorIDref | `16\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | A | only when DIF_debugSelector = 33 |
| DIF_statorIQref | `16\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | A | only when DIF_debugSelector = 34 |
| DIF_statorVDFiltered | `16\|16@1-` | 4e-05 | 0 | -1.31072 to 1.31068 | mindex | only when DIF_debugSelector = 63 |
| DIF_statorVQ | `16\|16@1-` | 4e-05 | 0 | -1.31072 to 1.31068 | mindex | only when DIF_debugSelector = 36 |
| DIF_sysHeatPowerOptimal | `16\|8@1+` | 0.08 | 0 | 0 to 20 | kW | only when DIF_debugSelector = 50 |
| DIF_tcMaxRequest | `16\|8@1+` | 5 | 0 | 0 to 1275 | Nm | only when DIF_debugSelector = 40; 255 SNA |
| DIF_rotorOffsetMean | `20\|12@1-` | 0.01 | 0 | -20 to 20 | deg | only when DIF_debugSelector = 43 |
| DIF_veResForce | `20\|12@1-` | 0.0005 | 0 | -1.024 to 1.0235 | G | only when DIF_debugSelector = 41 |
| DIF_cpu100HzMin | `24\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 66 |
| DIF_cpu1HzAvg | `24\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 128 |
| DIF_cpu20kHzMin | `24\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 67 |
| DIF_decodeHardwareStack | `24\|8@1+` | 0.4 | 0 | 0 to 100 | % | only when DIF_debugSelector = 68 |
| DIF_llsScale | `24\|8@1+` | 0.004 | 0 | 0 to 1.02 | scale | only when DIF_debugSelector = 42 |
| DIF_oilPumpPressureEstimateMax | `24\|8@1+` | 2 | 0 | 0 to 500 | kPa | only when DIF_debugSelector = 46; 255 SNA |
| DIF_pcsTemp | `24\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIF_debugSelector = 64 |
| DIF_phaseOutLugTemp | `24\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIF_debugSelector = 70 |
| DIF_pwrSatMaxRegenPower | `24\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 39 |
| DIF_resolverPhaseOffset | `24\|8@1+` | 0.1 | 7.5 | 7.5 to 32.5 | us | only when DIF_debugSelector = 48 |
| DIF_resolverSinRmsSquared | `24\|8@1+` | 0.005 | 0 | 0 to 1 | 1 | only when DIF_debugSelector = 52 |
| DIF_soptTimeToOff | `24\|11@1+` | 0.05 | 0 | 0 to 100 | ms | only when DIF_debugSelector = 49 |
| DIF_tcMinRequest | `24\|8@1+` | 5 | 0 | 0 to 1275 | Nm | only when DIF_debugSelector = 40; 255 SNA |
| DIF_cpu100HzAvg | `32\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 66 |
| DIF_cpu20kHzAvg | `32\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 67 |
| DIF_cpuIDWord2 | `32\|16@1+` | 1 | 0 | 0 to 65535 |  | only when DIF_debugSelector = 132 |
| DIF_crc | `32\|32@1+` | 1 | 0 | 0 to 4294970000 |  | only when DIF_debugSelector = 131 |
| DIF_currentLimit | `32\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when DIF_debugSelector = 41 |
| DIF_dcCableHeat | `32\|16@1+` | 0.001 | 0 | 0 to 65.535 | kA2s | only when DIF_debugSelector = 47 |
| DIF_dcLinkCapTemp | `32\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIF_debugSelector = 70 |
| DIF_driveUnitOdometer | `32\|32@1+` | 10 | 0 | 0 to 42949700000 | rev | only when DIF_debugSelector = 69 |
| DIF_eepromStack | `32\|8@1+` | 0.4 | 0 | 0 to 100 | % | only when DIF_debugSelector = 68 |
| DIF_llrScale | `32\|8@1+` | 0.015 | 0 | 0 to 3.825 | scale | only when DIF_debugSelector = 42 |
| DIF_loadAngleMargin | `32\|16@1-` | 0.0003 | 0 | -4 to 4 | rad | only when DIF_debugSelector = 37 |
| DIF_motorIAavg | `32\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | A | only when DIF_debugSelector = 38 |
| DIF_motorIB | `32\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when DIF_debugSelector = 32 |
| DIF_oilPumpPressureExpectedMin | `32\|8@1+` | 2 | 0 | 0 to 500 | kPa | only when DIF_debugSelector = 46; 255 SNA |
| DIF_resolverCommonGain | `32\|8@1+` | 0.025 | 0 | 0 to 5 | 1 | only when DIF_debugSelector = 48 |
| DIF_resolverCosFiltered | `32\|8@1-` | 0.01 | 0 | -1 to 1 | 1 | only when DIF_debugSelector = 52 |
| DIF_statorFluxFdb | `32\|16@1+` | 0.0001 | 0 | 0 to 6.5535 | Wb | only when DIF_debugSelector = 35 |
| DIF_statorIDfdb | `32\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | A | only when DIF_debugSelector = 33 |
| DIF_statorIQfdb | `32\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | A | only when DIF_debugSelector = 34 |
| DIF_statorTemp1 | `32\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIF_debugSelector = 64 |
| DIF_statorVD | `32\|16@1-` | 4e-05 | 0 | -1.31072 to 1.31068 | mindex | only when DIF_debugSelector = 36 |
| DIF_statorVQFiltered | `32\|16@1-` | 4e-05 | 0 | -1.31072 to 1.31068 | mindex | only when DIF_debugSelector = 63 |
| DIF_tqSatMotorVoltage | `32\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 39 |
| DIF_tqSatUiDriveTorque | `32\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 40 |
| DIF_controlStack | `40\|8@1+` | 0.4 | 0 | 0 to 100 | % | only when DIF_debugSelector = 67 |
| DIF_cpu10msMin | `40\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 66 |
| DIF_hvDcCableTemp | `40\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIF_debugSelector = 70 |
| DIF_loadAngle | `40\|16@1-` | 0.0003 | 0 | -4 to 4 | rad | only when DIF_debugSelector = 42 |
| DIF_resolverReady | `40\|1@1+` | 1 | 0 | 0 to 1 |  | only when DIF_debugSelector = 48 |
| DIF_resolverSinFiltered | `40\|8@1-` | 0.01 | 0 | -1 to 1 | 1 | only when DIF_debugSelector = 52 |
| DIF_soptMaxCurrentMagSqrd | `40\|16@1+` | 100 | 0 | 0 to 6553500 | A2 | only when DIF_debugSelector = 49 |
| DIF_statorTemp2 | `40\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIF_debugSelector = 64 |
| DIF_tqSatMotorCurrent | `40\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 39 |
| DIF_tqSatUiRegenTorque | `40\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 40 |
| DIF_udsStack | `40\|8@1+` | 0.4 | 0 | 0 to 100 | % | only when DIF_debugSelector = 68 |
| DIF_resolverNoCarrier | `41\|1@1+` | 1 | 0 | 0 to 1 |  | only when DIF_debugSelector = 48 |
| DIF_resolverNoPhaseLock | `42\|1@1+` | 1 | 0 | 0 to 1 |  | only when DIF_debugSelector = 48 |
| DIF_resolverClaMIA | `43\|1@1+` | 1 | 0 | 0 to 1 |  | only when DIF_debugSelector = 48 |
| DIF_cpuIDWord3 | `48\|16@1+` | 1 | 0 | 0 to 65535 |  | only when DIF_debugSelector = 132 |
| DIF_internalAngleFilt | `48\|16@1+` | 0.0003 | 0 | 0 to 8 | rad | only when DIF_debugSelector = 37 |
| DIF_magnetTempEst | `48\|8@1+` | 1 | -40 | -40 to 180 | C | only when DIF_debugSelector = 47; 0 SNA |
| DIF_module10HzStack | `48\|8@1+` | 0.4 | 0 | 0 to 100 | % | only when DIF_debugSelector = 66 |
| DIF_motorIBavg | `48\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | A | only when DIF_debugSelector = 38 |
| DIF_motorIC | `48\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when DIF_debugSelector = 32 |
| DIF_motorV | `48\|16@1+` | 2e-05 | 0 | 0 to 1.3107 | mindex | only when DIF_debugSelector = 34 |
| DIF_negDcBusbarTemp | `48\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIF_debugSelector = 70 |
| DIF_peakFlux | `48\|16@1+` | 0.0001 | 0 | 0 to 6.5535 | Wb | only when DIF_debugSelector = 36 |
| DIF_pwmState | `48\|2@1+` | 1 | 0 | 0 to 3 |  | only when DIF_debugSelector = 63; 1 PWMSTATE_DPWM2, 2 PWMSTATE_OPWM1, 3 PWMSTATE_OPWM2, 0 PWMSTATE_SVPWM |
| DIF_pwrSatMaxBusVoltage | `48\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 39 |
| DIF_resolverErrorRmsSquared | `48\|8@1+` | 0.005 | 0 | 0 to 1 | 1 | only when DIF_debugSelector = 52 |
| DIF_systemTorqueCommand | `48\|16@1-` | 0.035 | 0 | -1146.88 to 1146.85 | Nm | only when DIF_debugSelector = 35 |
| DIF_torquePerAmp | `48\|16@1+` | 0.0001 | 0 | 0 to 6.5535 | Nm/A | only when DIF_debugSelector = 33 |
| DIF_tqScaleMaxMotorSpeed | `48\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 40 |
| DIF_wasteCurrentLimit | `48\|16@1+` | 0.1 | 0 | 0 to 6553.5 | A | only when DIF_debugSelector = 41 |
| DIF_xcpStack | `48\|8@1+` | 0.4 | 0 | 0 to 100 | % | only when DIF_debugSelector = 68 |
| DIF_immobilizerStack | `56\|8@1+` | 0.4 | 0 | 0 to 100 | % | only when DIF_debugSelector = 68 |
| DIF_posDcBusbarTemp | `56\|8@1+` | 1 | -40 | -40 to 215 | C | only when DIF_debugSelector = 70 |
| DIF_pwrSatMinBusVoltage | `56\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 39 |
| DIF_tqScaleShift | `56\|8@1+` | 0.4 | 0 | 0 to 102 | % | only when DIF_debugSelector = 40 |
| DIF_brakeSwitchNO | `62\|1@1+` | 1 | 0 | 0 to 1 |  | only when DIF_debugSelector = 42 |
| DIF_brakeSwitchNC | `63\|1@1+` | 1 | 0 | 0 to 1 |  | only when DIF_debugSelector = 42 |

</details>

### 0x2B6 (694) ID2B6DI_chassisControlStatus

2 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>8 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_vdcTelltaleFlash | `0\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_vdcTelltaleOn | `1\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_tcTelltaleFlash | `2\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_tcTelltaleOn | `3\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_tractionControlModeUI | `4\|3@1+` | 1 | 0 | 0 to 6 |  | 0 NORMAL, 1 SLIP_START, 2 DEV_MODE_1, 3 DEV_MODE_2, 4 ROLLS_MODE, 5 DYNO_MODE, 6 OFFROAD_ASSIST |
| DI_ptcStateUI | `7\|2@1+` | 1 | 0 | 0 to 3 |  | 0 FAULTED, 1 BACKUP, 2 ON, 3 SNA |
| DI_btcStateUI | `9\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_vehicleHoldTelltaleOn | `10\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x186 (390) ID186DIF_torque

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>7 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DIF_torqueChecksum | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| DIF_torqueCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DIF_torqueCommand | `12\|13@1-` | 2 | 0 | -7500 to 7500 | Nm | 4096 SNA; Front Axle Torque Request |
| DIF_axleSpeedQF | `25\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DIF_torqueActual | `27\|13@1-` | 2 | 0 | -7500 to 7500 | Nm | 4096 SNA; Front Axle Torque |
| DIF_axleSpeed | `40\|16@1-` | 0.1 | 0 | -2750 to 2750 | RPM | 32768 SNA; Front Axle Speed |
| DIF_slavePedalPos | `56\|8@1+` | 0.4 | 0 | 0 to 100 | % | 255 SNA |

</details>

### 0x396 (918) ID396FrontOilPump

8 bytes, send rate not in the file, sender in the file: VehicleBus.
Note in the file: swapped with 395 in old firmware

<details><summary>10 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| FrontOilPumpState396 | `0\|3@1+` | 1 | 0 | 0 to 7 |  | 7 OIL_PUMP_SNA, 6 OIL_PUMP_FAULTED, 2 OIL_PUMP_COLD_STARTUP, 1 OIL_PUMP_ENABLE, 0 OIL_PUMP_STANDBY |
| FrontOilPumpOilTempEstConfident3 | `3\|1@1+` | 1 | 0 |  |  |  |
| FrontOilPumpLeadAngle396 | `4\|4@1+` | 1.875 | 0 | 0 to 28.125 | deg |  |
| FrontOilPumpDutyCycle396 | `8\|8@1+` | 0.4 | 0 | 0 to 100 | % |  |
| FrontOilFlowActual396 | `16\|8@1+` | 0.06 | 0 | 0 to 15 | LPM |  |
| FrontOilPumpFluidTemp396 | `24\|8@1+` | 1 | -40 | 0 to 214 | C |  |
| FrontOilPumpOilTempEst396 | `32\|8@1+` | 1 | -40 | 0 to 214 | C |  |
| FrontOilPumpPressureEstimate396 | `40\|8@1+` | 2 | 0 | 0 to 500 | kPa |  |
| FrontOilPumpPressureExpected396 | `48\|8@1+` | 2 | 0 | 0 to 500 | kPa |  |
| FrontOilPumpPhaseCurrent396 | `56\|8@1+` | 0.1 | 0 | 0 to 25.4 | A |  |

</details>

### 0x395 (917) ID395DIR_oilPump

8 bytes, send rate not in the file, sender in the file: VehicleBus.
Note in the file: swapped with 396 in old firmware

<details><summary>10 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DIR_oilPumpState | `0\|3@1+` | 1 | 0 | 0 to 7 |  | 2 OIL_PUMP_COLD_STARTUP, 1 OIL_PUMP_ENABLE, 6 OIL_PUMP_FAULTED, 7 OIL_PUMP_SNA, 0 OIL_PUMP_STANDBY |
| DIR_oilPumpFluidTQF | `3\|1@1+` | 1 | 0 | 0 to 1 |  | 1 OIL_PUMP_FLUIDT_HIGH_CONFIDENCE, 0 OIL_PUMP_FLUIDT_LOW_CONFIDENCE |
| DIR_oilPumpLeadAngle | `4\|4@1+` | 1.875 | 0 | 0 to 28.125 | deg |  |
| DIR_oilPumpFlowTarget | `8\|8@1+` | 0.06 | 0 | 0 to 15 | LPM |  |
| DIR_oilPumpFlowActual | `16\|8@1+` | 0.06 | 0 | 0 to 15 | LPM |  |
| DIR_oilPumpFluidT | `24\|8@1+` | 1 | -40 | -40 to 214 | C |  |
| DIR_oilPumpPhaseCurrent | `32\|8@1+` | 0.1 | 0 | 0 to 25.4 | A |  |
| DIR_oilPumpPressureEstimate | `40\|8@1+` | 2 | 0 | 0 to 500 | kPa |  |
| DIR_oilPumpPressureExpected | `48\|8@1+` | 2 | 0 | 0 to 500 | kPa |  |
| DIR_oilPumpPressureResidual | `56\|8@1+` | 4 | -500 | -500 to 500 | kPa |  |

</details>

### 0x1D8 (472) ID1D8RearTorque

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>5 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| TorqueFlags1D8 | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| RearTorqueRequest1D8 | `8\|13@1-` | 0.222 | 0 | -909.312 to 909.09 | NM | Rear Motor Torque Request |
| RearTorque1D8 | `21\|13@1-` | 0.222 | 0 | -909.312 to 909.09 | NM | Rear Motor Torque |
| Counter1D8 | `53\|3@1+` | 1 | 0 | 0 to 7 |  |  |
| Checksum1D8 | `56\|8@1+` | 1 | 0 | 0 to 255 |  |  |

</details>

### 0x1D4 (468) ID1D4FrontTorqueOld

8 bytes, every 10 ms, sender in the file: VehicleBus.

<details><summary>1 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| RAWTorqueFront1D4 | `40\|12@1-` | 0.25 | 0 | -512 to 511.75 | NM | Front Torque Old, Axle torque 2 with 9/1 gearing |

</details>

### 0x1D5 (469) ID1D5FrontTorque

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>2 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| FrontTorqueRequest1D5 | `8\|13@1-` | 0.222 | 0 | -909.312 to 909.09 | NM | Front Motor Torque Request |
| FrontTorque1D5 | `21\|13@1-` | 0.222 | 0 | -909.312 to 909.09 | NM | Front Motor Torque |

</details>

### 0x336 (822) ID336MaxPowerRating

4 bytes, every 1000 ms, sender in the file: VehicleBus.

<details><summary>3 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DrivePowerRating336 | `0\|10@1+` | 1 | 0 | 0 to 600 | kW | Power Rating |
| DriveRegenRating336 | `16\|8@1+` | 1 | -100 | -100 to 155 | kW | Regen Rating |
| DI_performancePackage | `24\|3@1+` | 1 | 0 | 0 to 4 |  | 0 BASE, 3 BASE_PLUS, 1 PERFORMANCE, 4 SNA |

</details>

### 0x268 (616) ID268SystemPower

5 bytes, every 100 ms, sender in the file: VehicleBus.

<details><summary>5 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| SystemHeatPowerMax268 | `0\|8@1+` | 0.08 | 0 | 0 to 31875 | kW | System Max Waste Heat Power |
| SystemHeatPower268 | `8\|8@1+` | 0.08 | 0 | 0 to 31875 | kW | System Waste Heat Power |
| SystemDrivePowerMax268 | `16\|9@1+` | 1 | 0 | 0 to 511 | kW | Max Drive Power |
| DI_primaryUnitSiliconType | `26\|1@1+` | 1 | 0 | 0 to 1 |  | 1 IGBT, 0 MOSFET |
| SystemRegenPowerMax268 | `32\|8@1+` | 1 | -100 | -100 to 155 | kW | Max Regen Power |

</details>

### 0x118 (280) ID118DriveSystemStatus

8 bytes, every 10 ms, sender in the file: VehicleBus.

<details><summary>14 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_systemStatusChecksum | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| DI_systemStatusCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DI_driveBlocked | `12\|2@1+` | 1 | 0 | 0 to 2 |  | 1 DRIVE_BLOCKED_FRUNK, 0 DRIVE_BLOCKED_NONE, 2 DRIVE_BLOCKED_PROX |
| DI_systemState | `16\|3@1+` | 1 | 0 | 0 to 5 |  | 4 DI_SYS_ABORT, 5 DI_SYS_ENABLE, 3 DI_SYS_FAULT, 1 DI_SYS_IDLE, 2 DI_SYS_STANDBY, 0 DI_SYS_UNAVAILABLE |
| DI_brakePedalState | `19\|2@1+` | 1 | 0 | 0 to 2 |  | 2 INVALID, 0 OFF, 1 ON; Brake Pedal |
| DI_gear | `21\|3@1+` | 1 | 0 | 0 to 7 |  | 4 DI_GEAR_D, 0 DI_GEAR_INVALID, 3 DI_GEAR_N, 1 DI_GEAR_P, 2 DI_GEAR_R, 7 DI_GEAR_SNA; Gear |
| DI_regenLight | `26\|1@1+` | 1 | 0 | 0 to 1 |  | Regen Brake |
| DI_immobilizerState | `27\|3@1+` | 1 | 0 | 0 to 6 |  | 2 DI_IMM_STATE_AUTHENTICATING, 3 DI_IMM_STATE_DISARMED, 6 DI_IMM_STATE_FAULT, 4 DI_IMM_STATE_IDLE, 0 DI_IMM_STATE_INIT_SNA, 1 DI_IMM_STATE_REQUEST, 5 DI_IMM_STATE_RESET |
| DI_accelPedalPos | `32\|8@1+` | 0.4 | 0 | 0 to 100 | % | 255 SNA; Pedal Position |
| DI_tractionControlMode | `40\|3@1+` | 1 | 0 | 0 to 6 |  | 6 Offroad Assist, 5 Dyno Mode, 4 Rolls Mode, 3 Dev2, 2 Dev1, 1 Slip Start, 0 Standard; Traction Control Mode |
| DI_epbRequest | `44\|2@1+` | 1 | 0 | 0 to 2 |  | 0 DI_EPBREQUEST_NO_REQUEST, 1 DI_EPBREQUEST_PARK, 2 DI_EPBREQUEST_UNPARK |
| DI_proximity | `46\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_keepDrivePowerStateRequest | `47\|1@1+` | 1 | 0 | 0 to 1 |  | 1 KEEP_ALIVE, 0 NO_REQUEST |
| DI_trackModeState | `48\|2@1+` | 1 | 0 | 0 to 2 |  | 1 TRACK_MODE_AVAILABLE, 2 TRACK_MODE_ON, 0 TRACK_MODE_UNAVAILABLE |

</details>

### 0x257 (599) ID257DIspeed

8 bytes, every 20 ms, sender in the file: VehicleBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_speedChecksum | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| DI_speedCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DI_vehicleSpeed | `12\|12@1+` | 0.08 | -40 | -40 to 285 | kph | 4095 SNA; Vehicle Speed, .05 -25 for mph |
| DI_uiSpeed | `24\|9@1+` | 1 | 0 | 0 to 510 |  | 511 DI_UI_SPEED_SNA; UI Speed |
| DI_uiSpeedUnits | `33\|1@1+` | 1 | 0 | 0 to 1 |  | 1 DI_SPEED_KPH, 0 DI_SPEED_MPH; Speed Units, 0-mph 1-kph |
| DI_uiSpeedHighSpeed | `34\|9@1+` | 1 | 0 | 0 to 510 |  | 511 DI_UI_HIGH_SPEED_SNA |

</details>

### 0x376 (886) ID376FrontInverterTemps

8 bytes, every 1000 ms, sender in the file: VehicleBus.

<details><summary>8 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| TempInvPCB376 | `0\|8@1+` | 1 | -40 | -40 to 215 | C |  |
| TempInverter376 | `8\|8@1+` | 1 | -40 | -40 to 215 | C |  |
| TempStator376 | `16\|8@1+` | 1 | -40 | -40 to 215 | C | Front Stator Temp |
| TempInvCapbank376 | `24\|8@1+` | 1 | -40 | -40 to 215 | C |  |
| TempInvHeatsink376 | `32\|8@1+` | 1 | -40 | -40 to 215 | C |  |
| TempPctInverter376 | `40\|8@1+` | 0.4 | 0 | 0 to 102 | % |  |
| TempPctStator376 | `48\|8@1+` | 0.4 | 0 | 0 to 102 | % |  |
| DIF_inverterTQF | `56\|2@1+` | 1 | 0 | 0 to 3 |  | 0 INVERTERT_INIT, 1 INVERTERT_IRRATIONAL, 2 INVERTERT_RATIONAL, 3 INVERTERT_UNKNOWN |

</details>

### 0x315 (789) ID315RearInverterTemps

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>8 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| RearTempInvPCB315 | `0\|8@1+` | 1 | -40 | -40 to 215 | C |  |
| RearTempInverter315 | `8\|8@1+` | 1 | -40 | -40 to 215 | C |  |
| RearTempStator315 | `16\|8@1+` | 1 | -40 | -40 to 215 | C | Rear Stator Temp |
| RearTempInvCapbank315 | `24\|8@1+` | 1 | -40 | -40 to 215 | C |  |
| RearTempInvHeatsink315 | `32\|8@1+` | 1 | -40 | -40 to 215 | C |  |
| RearTempPctInverter315 | `40\|8@1+` | 0.4 | 0 | 0 to 102 | % |  |
| RearTempPctStator315 | `48\|8@1+` | 0.4 | 0 | 0 to 102 | % |  |
| DIR_inverterTQF | `56\|2@1+` | 1 | 0 | 0 to 3 |  | 0 INVERTERT_INIT, 1 INVERTERT_IRRATIONAL, 2 INVERTERT_RATIONAL, 3 INVERTERT_UNKNOWN |

</details>

### 0x154 (340) ID154RearTorqueOld

8 bytes, every 10 ms, sender in the file: VehicleBus.

<details><summary>1 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| RAWTorqueRear154 | `40\|12@1-` | 0.25 | 0 | -512 to 511.75 | NM | Rear Torque Old, Axle torque 2 with 9/1 gearing |

</details>

### 0x266 (614) ID266RearInverterPower

8 bytes, every 10 ms, sender in the file: VehicleBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| RearPower266 | `0\|11@1-` | 0.5 | 0 | -500 to 500 | kW | Rear Motor Power |
| RearHeatPowerOptimal266 | `16\|8@1+` | 0.08 | 0 | 0 to 20 | kW |  |
| RearHeatPowerMax266 | `24\|8@1+` | 0.08 | 0 | 0 to 20 | kW |  |
| RearHeatPower266 | `32\|8@1+` | 0.08 | 0 | 0 to 20 | kW | Rear Waste Heat Power |
| RearExcessHeatCmd | `40\|8@1+` | 0.08 | 0 | 0 to 20 | kW |  |
| RearPowerLimit266 | `48\|9@1+` | 1 | 0 | 0 to 400 | kW | Rear Power Limit, approx offset Orig scale 1 |

</details>

### 0x2E5 (741) ID2E5FrontInverterPower

8 bytes, every 1000 ms, sender in the file: VehicleBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| FrontPower2E5 | `0\|11@1-` | 0.5 | 0 | -512 to 511.5 | kW | Front Motor Power |
| FrontHeatPowerOptimal2E5 | `16\|8@1+` | 0.08 | 0 | 0 to 20.4 | kW |  |
| FrontHeatPowerMax2E5 | `24\|8@1+` | 0.08 | 0 | 0 to 20.4 | kW |  |
| FrontHeatPower2E5 | `32\|8@1+` | 0.08 | 0 | 0 to 20.4 | kW | Front Waste Heat Power |
| FrontExcessHeatCmd | `40\|8@1+` | 0.08 | 0 | 0 to 20 | kW |  |
| FrontPowerLimit2E5 | `48\|9@1+` | 1 | 0 | 0 to 400 | kW | Front Power Limit, approx offset Orig scale 1 |

</details>

### 0x2E6 (742) ID2E6PlaidFrontPower

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| PFrontPower | `0\|11@1-` | 0.5 | 0 | -512 to 511.5 | kW |  |
| PFrontHeatPowerOptimal | `16\|8@1+` | 0.08 | 0 | 0 to 20.4 | kW |  |
| PFrontHeatPowerMax | `24\|8@1+` | 0.08 | 0 | 0 to 20.4 | kW |  |
| PFrontHeatPower | `32\|8@1+` | 0.08 | 0 | 0 to 20.4 | kW |  |
| PFrontExcessHeatCmd | `40\|8@1+` | 0.08 | 0 | 0 to 20 | kW |  |
| PFrontPowerLimit | `48\|9@1+` | 1 | 0 | 0 to 400 | kW |  |

</details>

### 0x269 (617) ID269LeftRearPower

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| LeftRearPower | `0\|11@1-` | 0.5 | 0 | -512 to 511.5 | kW |  |
| LeftRearHeatPowerOptimal | `16\|8@1+` | 0.08 | 0 | 0 to 20.4 | kW |  |
| LeftRearPowerMax | `24\|8@1+` | 0.08 | 0 | 0 to 20.4 | kW |  |
| LeftRearHeatPower | `32\|8@1+` | 0.08 | 0 | 0 to 20.4 | kW |  |
| LeftRearExcessHeatCmd | `40\|8@1+` | 0.08 | 0 | 0 to 20 | kW |  |
| LeftRearPowerLimit | `48\|9@1+` | 1 | 0 | 0 to 400 | kW |  |

</details>

### 0x27C (636) ID27CRightRearPower

8 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| RightRearPower | `0\|11@1-` | 0.5 | 0 | -512 to 511.5 | kW |  |
| RightRearHeatPowerOptimal | `16\|8@1+` | 0.08 | 0 | 0 to 20.4 | kW |  |
| RightRearHeatPowerMax | `24\|8@1+` | 0.08 | 0 | 0 to 20.4 | kW |  |
| RightRearHeatPower | `32\|8@1+` | 0.08 | 0 | 0 to 20.4 | kW |  |
| RightRearExcessHeatCmd | `40\|8@1+` | 0.08 | 0 | 0 to 20 | kW |  |
| RightRearPowerLimit | `48\|9@1+` | 1 | 0 | 0 to 400 | kW |  |

</details>

### 0x108 (264) ID108DIR_torque

8 bytes, every 10 ms, sender in the file: VehicleBus.

<details><summary>7 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DIR_torqueChecksum | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| DIR_torqueCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DIR_torqueCommand | `12\|13@1-` | 2 | 0 | -7500 to 7500 | Nm | 4096 SNA; Rear Axle Torque Request |
| DIR_axleSpeedQF | `25\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DIR_torqueActual | `27\|13@1-` | 2 | 0 | -7500 to 7500 | Nm | 4096 SNA; Rear Axle Torque |
| DIR_axleSpeed | `40\|16@1-` | 0.1 | 0 | -2750 to 2750 | RPM | 32768 SNA; Rear Axle Speed |
| DIR_slavePedalPos | `56\|8@1+` | 0.4 | 0 | 0 to 100 | % | 255 SNA |

</details>

### 0x126 (294) ID126RearHVStatus

7 bytes, every 100 ms, sender in the file: VehicleBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| RearHighVoltage126 | `0\|10@1+` | 0.5 | 0 | 0 to 500 | V | Rear Motor Voltage |
| DIR_vBatQF | `10\|1@1+` | 1 | 0 | 0 to 1 |  | 0 NOT_QUALIFIED, 1 QUALIFIED |
| RearMotorCurrent126 | `11\|11@1+` | 1 | 0 | 0 to 2047 | A | Rear Motor Current |
| DIR_dcCableCurrentEst | `24\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | A |  |
| DIR_switchingFrequency | `40\|11@1+` | 0.01 | 0 | 0 to 20 | kHz |  |
| DIR_targetFluxMode | `51\|2@1+` | 1 | 0 |  |  |  |

</details>

### 0x1A5 (421) ID1A5FrontHVStatus

7 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| FrontHighVoltage1A5 | `0\|10@1+` | 0.5 | 0 | 0 to 500 | V | Front Motor Voltage |
| DIF_vBatQF | `10\|1@1+` | 1 | 0 |  |  | 0 NOT_QUALIFIED, 1 QUALIFIED |
| FrontMotorCurrent1A5 | `11\|11@1+` | 1 | 0 | 0 to 2047 | A | Front Motor Current |
| DIF_dcCableCurrentEst | `24\|16@1-` | 0.1 | 0 | -3276.8 to 3276.7 | A |  |
| DIF_switchingFrequency | `40\|11@1+` | 0.01 | 0 | 0 to 20 | kHz |  |
| DIF_targetFluxMode | `51\|2@1+` | 1 | 0 |  |  |  |

</details>

### 0x127 (295) ID127LeftRearHVStatus

7 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| LeftRear_vBat | `0\|10@1+` | 0.5 | 0 |  | V |  |
| LeftRear_vBatQF | `10\|1@1+` | 1 | 0 |  |  |  |
| LeftRear_motorCurrent | `11\|11@1+` | 1 | 0 |  | A |  |
| LeftRear_dcCableCurrentEst | `24\|16@1-` | 0.1 | 0 |  | A |  |
| LeftRear_switchingFrequency | `40\|11@1+` | 0.01 | 0 |  | kHz |  |
| LeftRear_targetFluxMode | `51\|2@1+` | 1 | 0 |  |  |  |

</details>

### 0x12A (298) ID12ARightRearHVStatus

7 bytes, send rate not in the file, sender in the file: VehicleBus.

<details><summary>6 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| RightRear_vBat | `0\|10@1+` | 0.5 | 0 |  | V |  |
| RightRear_vBatQF | `10\|1@1+` | 1 | 0 |  |  |  |
| RightRear_motorCurrent | `11\|11@1+` | 1 | 0 |  | A |  |
| RightRear_dcCableCurrentEst | `24\|16@1-` | 0.1 | 0 |  | A |  |
| RightRear_switchingFrequency | `40\|11@1+` | 0.01 | 0 |  | kHz |  |
| RightRear_targetFluxMode | `51\|2@1+` | 1 | 0 |  |  |  |

</details>

## Model 3, from opendbc (comma.ai), Model 3 vehicle bus

File: [`tesla_model_3_drive_unit_opendbc_vehicle.dbc`](tesla_model_3_drive_unit_opendbc_vehicle.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x118 | 280 | DI_systemStatus | 8 |  | 13 |

### 0x118 (280) DI_systemStatus

8 bytes, send rate not in the file, sender in the file: VEH.

<details><summary>13 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_systemStatusChecksum | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| DI_systemStatusCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DI_systemState | `16\|3@1+` | 1 | 0 | 0 to 5 |  | 5 DI_SYS_ENABLE, 1 DI_SYS_IDLE, 2 DI_SYS_STANDBY, 0 DI_SYS_UNAVAILABLE, 3 DI_SYS_FAULT, 4 DI_SYS_ABORT |
| DI_brakePedalState | `19\|2@1+` | 1 | 0 | 0 to 2 |  | 2 INVALID, 0 OFF, 1 ON |
| DI_gear | `21\|3@1+` | 1 | 0 | 0 to 7 |  | 1 DI_GEAR_P, 0 DI_GEAR_INVALID, 7 DI_GEAR_SNA, 2 DI_GEAR_R, 3 DI_GEAR_N, 4 DI_GEAR_D |
| DI_regenLight | `26\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_immobilizerState | `27\|3@1+` | 1 | 0 | 0 to 6 |  | 2 DI_IMM_STATE_AUTHENTICATING, 0 DI_IMM_STATE_INIT_SNA, 3 DI_IMM_STATE_DISARMED, 4 DI_IMM_STATE_IDLE, 6 DI_IMM_STATE_FAULT, 1 DI_IMM_STATE_REQUEST, 5 DI_IMM_STATE_RESET |
| DI_accelPedalPos | `32\|8@1+` | 0.4 | 0 | 0 to 100 | % | 255 SNA |
| DI_tractionControlMode | `40\|3@1+` | 1 | 0 | 0 to 5 |  | 0 TC_NORMAL, 1 TC_SLIP_START, 4 TC_ROLLS_MODE, 2 TC_DEV_MODE_1, 5 TC_DYNO_MODE, 3 TC_DEV_MODE_2 |
| DI_epbRequest | `44\|2@1+` | 1 | 0 | 0 to 2 |  | 0 DI_EPBREQUEST_NO_REQUEST, 1 DI_EPBREQUEST_PARK, 2 DI_EPBREQUEST_UNPARK |
| DI_proximity | `46\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_keepAliveRequest | `47\|1@1+` | 1 | 0 | 0 to 1 |  | 1 KEEP_ALIVE, 0 NO_REQUEST |
| DI_trackModeState | `48\|2@1+` | 1 | 0 | 0 to 2 |  | 0 TRACK_MODE_UNAVAILABLE, 1 TRACK_MODE_AVAILABLE, 2 TRACK_MODE_ON |

</details>

## Model 3, from opendbc (comma.ai), Model 3 party bus

File: [`tesla_model_3_drive_unit_opendbc_party.dbc`](tesla_model_3_drive_unit_opendbc_party.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x054 | 84 | DI_autonomyHealth | 8 |  | 14 |
| 0x108 | 264 | DI_torque | 8 |  | 5 |
| 0x118 | 280 | DI_systemStatus | 8 |  | 13 |
| 0x257 | 599 | DI_speed | 8 |  | 5 |
| 0x286 | 646 | DI_state | 8 |  | 13 |

### 0x054 (84) DI_autonomyHealth

8 bytes, send rate not in the file, sender in the file: XXX.
Note in the file: Appears with the 3-bit DAS_steeringControlType firmware on all Autopilot hardware, including HW2.5

<details><summary>14 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_ah_vehicleSpeedLimit | `0\|9@1+` | 1 | 0 | 0 to 511 |  | 511 SNA |
| DI_ah_vehicleReverseSpeedLimit | `9\|5@1+` | 1 | 0 | 0 to 31 |  |  |
| DI_autonomyBehavior | `14\|2@1+` | 1 | 0 | 0 to 3 |  |  |
| DI_ah_vehicleNoGradeAccelMax | `16\|8@1+` | 0.04 | 0 | 0 to 10.2 |  |  |
| DI_ah_vehicleNoGradeDecelMax | `24\|9@1+` | 0.04 | 0 | 0 to 20.44 |  |  |
| DI_ah_timeToNoPropulsion | `33\|12@1+` | 1 | 0 | 0 to 4095 |  |  |
| DI_ah_dGearAvailable | `45\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_ah_rGearAvailable | `46\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_ah_pGearAvailable | `47\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_loncDegradedAvailable | `48\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_loncDegradedReason | `49\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DI_epbUnavailable | `53\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_opdAvailableForPedalInterface | `54\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_loncInPreFaultStopping | `55\|1@1+` | 1 | 0 | 0 to 1 |  |  |

</details>

### 0x108 (264) DI_torque

8 bytes, send rate not in the file, sender in the file: PARTY.

<details><summary>5 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_torqueChecksum | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| DI_torqueCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DI_torqueCommand | `12\|13@1-` | 2 | 0 | -7500 to 7500 | Nm | -4096 SNA |
| DI_torqueActual | `27\|13@1-` | 2 | 0 | -7500 to 7500 | Nm | -4096 SNA |
| DI_axleSpeed | `40\|16@1-` | 0.1 | 0 | -2750 to 2750 | RPM | -32768 SNA |

</details>

### 0x118 (280) DI_systemStatus

8 bytes, send rate not in the file, sender in the file: PARTY.

<details><summary>13 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_systemStatusChecksum | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| DI_systemStatusCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DI_systemState | `16\|3@1+` | 1 | 0 | 0 to 5 |  | 5 DI_SYS_ENABLE, 1 DI_SYS_IDLE, 2 DI_SYS_STANDBY, 0 DI_SYS_UNAVAILABLE, 3 DI_SYS_FAULT, 4 DI_SYS_ABORT |
| DI_brakePedalState | `19\|2@1+` | 1 | 0 | 0 to 2 |  | 2 INVALID, 0 OFF, 1 ON |
| DI_gear | `21\|3@1+` | 1 | 0 | 0 to 7 |  | 1 DI_GEAR_P, 0 DI_GEAR_INVALID, 7 DI_GEAR_SNA, 2 DI_GEAR_R, 3 DI_GEAR_N, 4 DI_GEAR_D |
| DI_regenLight | `26\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_immobilizerState | `27\|3@1+` | 1 | 0 | 0 to 6 |  | 2 DI_IMM_STATE_AUTHENTICATING, 0 DI_IMM_STATE_INIT_SNA, 3 DI_IMM_STATE_DISARMED, 4 DI_IMM_STATE_IDLE, 6 DI_IMM_STATE_FAULT, 1 DI_IMM_STATE_REQUEST, 5 DI_IMM_STATE_RESET |
| DI_accelPedalPos | `32\|8@1+` | 0.4 | 0 | 0 to 100 | % | 255 SNA |
| DI_tractionControlMode | `40\|3@1+` | 1 | 0 | 0 to 5 |  | 0 TC_NORMAL, 1 TC_SLIP_START, 4 TC_ROLLS_MODE, 2 TC_DEV_MODE_1, 5 TC_DYNO_MODE, 3 TC_DEV_MODE_2 |
| DI_epbRequest | `44\|2@1+` | 1 | 0 | 0 to 2 |  | 0 DI_EPBREQUEST_NO_REQUEST, 1 DI_EPBREQUEST_PARK, 2 DI_EPBREQUEST_UNPARK |
| DI_proximity | `46\|1@1+` | 1 | 0 | 0 to 1 |  |  |
| DI_keepAliveRequest | `47\|1@1+` | 1 | 0 | 0 to 1 |  | 1 KEEP_ALIVE, 0 NO_REQUEST |
| DI_trackModeState | `48\|2@1+` | 1 | 0 | 0 to 2 |  | 0 TRACK_MODE_UNAVAILABLE, 1 TRACK_MODE_AVAILABLE, 2 TRACK_MODE_ON |

</details>

### 0x257 (599) DI_speed

8 bytes, send rate not in the file, sender in the file: PARTY.

<details><summary>5 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_speedChecksum | `0\|8@1+` | 1 | 0 | 0 to 255 |  |  |
| DI_speedCounter | `8\|4@1+` | 1 | 0 | 0 to 15 |  |  |
| DI_vehicleSpeed | `12\|12@1+` | 0.08 | -40 | -40 to 285 | kph | 4095 SNA |
| DI_uiSpeed | `24\|8@1+` | 1 | 0 | 0 to 254 |  | 255 DI_UI_SPEED_SNA |
| DI_uiSpeedUnits | `32\|1@1+` | 1 | 0 | 0 to 1 |  | 0 DI_SPEED_MPH, 1 DI_SPEED_KPH |

</details>

### 0x286 (646) DI_state

8 bytes, send rate not in the file, sender in the file: ETH.

<details><summary>13 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_locStatusChecksum | `0\|8@1+` | 1 | 0 |  |  |  |
| DI_locStatusCounter | `8\|4@1+` | 1 | 0 |  |  |  |
| DI_cruiseState | `12\|3@1+` | 1 | 0 |  |  | 0 UNAVAILABLE, 1 STANDBY, 2 ENABLED, 3 STANDSTILL, 4 OVERRIDE, 5 FAULT, 6 PRE_FAULT, 7 PRE_CANCEL |
| DI_digitalSpeed | `15\|9@1+` | 0.5 | 0 |  | speed |  |
| DI_speedUnits | `24\|1@1+` | 1 | 0 |  |  | 0 MPH, 1 KPH |
| DI_autoparkState | `25\|4@1+` | 1 | 0 |  |  | 0 UNAVAILABLE, 1 STANDBY, 2 STARTED, 3 ACTIVE, 4 COMPLETE, 5 PAUSED, 6 ABORTED, 7 RESUMED, ... |
| DI_parkBrakeState | `32\|4@1+` | 1 | 0 |  |  | 0 UNAVAILABLE, 1 RELEASED, 2 REQUESTED, 3 APPLIED, 4 FAULTED, 5 PANIC_EPB, 6 PANIC_SKID, 7 RELEASING, ... |
| DI_autopilotRequest | `36\|1@1+` | 1 | 0 |  |  | 0 IDLE, 1 ACTIVATE |
| DI_aebState | `37\|3@1+` | 1 | 0 |  |  | 0 UNAVAILABLE, 1 STANDBY, 2 ENABLED, 3 STANDSTILL, 4 FAULT, 7 SNA |
| DI_pmmStatus | `40\|2@1+` | 1 | 0 |  |  | 0 INACTIVE, 1 ACTIVE, 2 LOGGING_ACTIVE, 3 SNA |
| DI_vehicleHoldState | `42\|3@1+` | 1 | 0 |  |  | 0 UNAVAILABLE, 1 STANDBY, 2 BLEND_IN, 3 STANDSTILL, 4 BLEND_OUT, 5 PARK, 6 FAULT, 7 INIT |
| DI_rollPreventionState | `45\|3@1+` | 1 | 0 |  |  | 0 UNAVAILABLE, 1 STANDBY, 2 READY, 3 BUILD, 4 HOLD, 5 PARK, 6 FAULT, 7 INIT |
| DI_summonInPanic | `48\|1@1+` | 1 | 0 |  |  |  |

</details>

## Model S, from opendbc (comma.ai), Model S

File: [`tesla_model_s_drive_unit_opendbc.dbc`](tesla_model_s_drive_unit_opendbc.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x108 | 264 | DI_torque1 | 8 |  | 7 |
| 0x118 | 280 | DI_torque2 | 6 |  | 11 |
| 0x368 | 872 | DI_state | 8 |  | 15 |

### 0x108 (264) DI_torque1

8 bytes, send rate not in the file, sender in the file: DI.

<details><summary>7 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_torqueDriver | `0\|13@1-` | 0.25 | 0 | -750 to 750 | Nm | -4096 SNA |
| DI_torque1Counter | `13\|3@1+` | 1 | 0 |  |  |  |
| DI_torqueMotor | `16\|13@1-` | 0.25 | 0 | -750 to 750 | Nm | -4096 SNA |
| DI_soptState | `29\|3@1+` | 1 | 0 |  |  | 7 SOPT_TEST_SNA, 4 SOPT_TEST_NOT_RUN, 3 SOPT_TEST_PASSED, 2 SOPT_TEST_FAILED, 1 SOPT_TEST_IN_PROGRESS, 0 SOPT_PRE_TEST |
| DI_motorRPM | `32\|16@1-` | 1 | 0 | -17000 to 17000 | RPM | -32768 SNA |
| DI_pedalPos | `48\|8@1+` | 0.4 | 0 | 0 to 100 | % | 255 SNA |
| DI_torque1Checksum | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x118 (280) DI_torque2

6 bytes, send rate not in the file, sender in the file: DI.

<details><summary>11 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_torqueEstimate | `0\|12@1-` | 0.5 | 0 | -750 to 750 | Nm | -2048 SNA |
| DI_gear | `12\|3@1+` | 1 | 0 |  |  | 7 DI_GEAR_SNA, 4 DI_GEAR_D, 3 DI_GEAR_N, 2 DI_GEAR_R, 1 DI_GEAR_P, 0 DI_GEAR_INVALID |
| DI_brakePedal | `15\|1@1+` | 1 | 0 |  |  | 1 Applied, 0 Not_applied |
| DI_vehicleSpeed | `16\|12@1+` | 0.05 | -25 | -25 to 179.75 | MPH | 4095 SNA |
| DI_gearRequest | `28\|3@1+` | 1 | 0 |  |  | 7 DI_GEAR_SNA, 4 DI_GEAR_D, 3 DI_GEAR_N, 2 DI_GEAR_R, 1 DI_GEAR_P, 0 DI_GEAR_INVALID |
| DI_torqueInterfaceFailure | `31\|1@1+` | 1 | 0 |  |  | 1 TORQUE_INTERFACE_FAILED, 0 TORQUE_INTERFACE_NORMAL |
| DI_torque2Counter | `32\|4@1+` | 1 | 0 |  |  |  |
| DI_brakePedalState | `36\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 INVALID, 1 ON, 0 OFF |
| DI_epbParkRequest | `38\|1@1+` | 1 | 0 |  |  | 1 Park_requested, 0 No_request |
| DI_epbInterfaceReady | `39\|1@1+` | 1 | 0 |  |  | 1 EPB_INTERFACE_READY, 0 EPB_INTERFACE_NOT_READY |
| DI_torque2Checksum | `40\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x368 (872) DI_state

8 bytes, send rate not in the file, sender in the file: DI.

<details><summary>15 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_systemState | `0\|3@1+` | 1 | 0 |  |  | 3 ABORT, 4 ENABLE, 2 FAULT, 1 STANDBY, 0 UNAVAILABLE |
| DI_vehicleHoldState | `3\|3@1+` | 1 | 0 |  |  | 2 BLEND_IN, 4 BLEND_OUT, 6 FAULT, 7 INIT, 5 PARK, 1 STANDBY, 3 STANDSTILL, 0 UNAVAILABLE |
| DI_proximity | `6\|1@1+` | 1 | 0 |  |  |  |
| DI_driveReady | `7\|1@1+` | 1 | 0 |  |  |  |
| DI_regenLight | `8\|1@1+` | 1 | 0 |  |  |  |
| DI_state | `9\|3@1+` | 1 | 0 |  |  | 3 ABORT, 4 ENABLE, 2 FAULT, 1 STANDBY, 0 UNAVAILABLE |
| DI_cruiseState | `12\|4@1+` | 1 | 0 |  |  | 2 ENABLED, 5 FAULT, 0 OFF, 4 OVERRIDE, 7 PRE_CANCEL, 6 PRE_FAULT, 1 STANDBY, 3 STANDSTILL |
| DI_analogSpeed | `16\|12@1+` | 0.1 | 0 | 0 to 150 | speed | 4095 SNA |
| DI_immobilizerState | `28\|3@1+` | 1 | 0 |  |  | 2 AUTHENTICATING, 3 DISARMED, 6 FAULT, 4 IDLE, 0 INIT_SNA, 1 REQUEST, 5 RESET |
| DI_speedUnits | `31\|1@1+` | 1 | 0 | 0 to 1 |  | 1 KPH, 0 MPH |
| DI_cruiseSet | `32\|9@1+` | 0.5 | 0 | 0 to 255.5 | speed |  |
| DI_aebState | `41\|3@1+` | 1 | 0 |  |  | 2 ENABLED, 4 FAULT, 7 SNA, 1 STANDBY, 3 STANDSTILL, 0 UNAVAILABLE |
| DI_stateCounter | `44\|4@1+` | 1 | 0 |  |  |  |
| DI_digitalSpeed | `48\|8@1+` | 1 | 0 | 0 to 250 |  | 255 SNA |
| DI_stateChecksum | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

## Model S, from opendbc (comma.ai), Model S powertrain bus

File: [`tesla_model_s_drive_unit_opendbc_powertrain.dbc`](tesla_model_s_drive_unit_opendbc_powertrain.dbc)

| ID (hex) | ID (dec) | Message | Bytes | Sent every | Signals |
|---|---|---|---|---|---|
| 0x106 | 262 | DI_torque1 | 8 |  | 7 |
| 0x116 | 278 | DI_torque2 | 6 |  | 11 |
| 0x256 | 598 | DI_state | 8 |  | 15 |

### 0x106 (262) DI_torque1

8 bytes, send rate not in the file, sender in the file: DI.

<details><summary>7 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_torqueDriver | `0\|13@1-` | 0.25 | 0 | -750 to 750 | Nm | -4096 SNA |
| DI_torque1Counter | `13\|3@1+` | 1 | 0 |  |  |  |
| DI_torqueMotor | `16\|13@1-` | 0.25 | 0 | -750 to 750 | Nm | -4096 SNA |
| DI_soptState | `29\|3@1+` | 1 | 0 |  |  | 7 SOPT_TEST_SNA, 4 SOPT_TEST_NOT_RUN, 3 SOPT_TEST_PASSED, 2 SOPT_TEST_FAILED, 1 SOPT_TEST_IN_PROGRESS, 0 SOPT_PRE_TEST |
| DI_motorRPM | `32\|16@1-` | 1 | 0 | -17000 to 17000 | RPM | -32768 SNA |
| DI_pedalPos | `48\|8@1+` | 0.4 | 0 | 0 to 100 | % | 255 SNA |
| DI_torque1Checksum | `56\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x116 (278) DI_torque2

6 bytes, send rate not in the file, sender in the file: DI.

<details><summary>11 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_torqueEstimate | `0\|12@1-` | 0.5 | 0 | -750 to 750 | Nm | -2048 SNA |
| DI_gear | `12\|3@1+` | 1 | 0 |  |  | 7 DI_GEAR_SNA, 4 DI_GEAR_D, 3 DI_GEAR_N, 2 DI_GEAR_R, 1 DI_GEAR_P, 0 DI_GEAR_INVALID |
| DI_brakePedal | `15\|1@1+` | 1 | 0 |  |  | 1 Applied, 0 Not_applied |
| DI_vehicleSpeed | `16\|12@1+` | 0.05 | -25 | -25 to 179.75 | MPH | 4095 SNA |
| DI_gearRequest | `28\|3@1+` | 1 | 0 |  |  | 7 DI_GEAR_SNA, 4 DI_GEAR_D, 3 DI_GEAR_N, 2 DI_GEAR_R, 1 DI_GEAR_P, 0 DI_GEAR_INVALID |
| DI_torqueInterfaceFailure | `31\|1@1+` | 1 | 0 |  |  | 1 TORQUE_INTERFACE_FAILED, 0 TORQUE_INTERFACE_NORMAL |
| DI_torque2Counter | `32\|4@1+` | 1 | 0 |  |  |  |
| DI_brakePedalState | `36\|2@1+` | 1 | 0 |  |  | 3 SNA, 2 INVALID, 1 ON, 0 OFF |
| DI_epbParkRequest | `38\|1@1+` | 1 | 0 |  |  | 1 Park_requested, 0 No_request |
| DI_epbInterfaceReady | `39\|1@1+` | 1 | 0 |  |  | 1 EPB_INTERFACE_READY, 0 EPB_INTERFACE_NOT_READY |
| DI_torque2Checksum | `40\|8@1+` | 1 | 0 |  |  |  |

</details>

### 0x256 (598) DI_state

8 bytes, send rate not in the file, sender in the file: DI.

<details><summary>15 signals</summary>

| Signal | Layout | Scale | Offset | Range | Unit | Values and notes |
|---|---|---|---|---|---|---|
| DI_systemState | `0\|3@1+` | 1 | 0 |  |  | 3 ABORT, 4 ENABLE, 2 FAULT, 1 STANDBY, 0 UNAVAILABLE |
| DI_vehicleHoldState | `3\|3@1+` | 1 | 0 |  |  | 2 BLEND_IN, 4 BLEND_OUT, 6 FAULT, 7 INIT, 5 PARK, 1 STANDBY, 3 STANDSTILL, 0 UNAVAILABLE |
| DI_proximity | `6\|1@1+` | 1 | 0 |  |  |  |
| DI_driveReady | `7\|1@1+` | 1 | 0 |  |  |  |
| DI_regenLight | `8\|1@1+` | 1 | 0 |  |  |  |
| DI_state | `9\|3@1+` | 1 | 0 |  |  | 3 ABORT, 4 ENABLE, 2 FAULT, 1 STANDBY, 0 UNAVAILABLE |
| DI_cruiseState | `12\|4@1+` | 1 | 0 |  |  | 2 ENABLED, 5 FAULT, 0 OFF, 4 OVERRIDE, 7 PRE_CANCEL, 6 PRE_FAULT, 1 STANDBY, 3 STANDSTILL |
| DI_analogSpeed | `16\|12@1+` | 0.1 | 0 | 0 to 150 | speed | 4095 SNA |
| DI_immobilizerState | `28\|3@1+` | 1 | 0 |  |  | 2 AUTHENTICATING, 3 DISARMED, 6 FAULT, 4 IDLE, 0 INIT_SNA, 1 REQUEST, 5 RESET |
| DI_speedUnits | `31\|1@1+` | 1 | 0 | 0 to 1 |  | 1 KPH, 0 MPH |
| DI_cruiseSet | `32\|9@1+` | 0.5 | 0 | 0 to 255.5 | speed |  |
| DI_aebState | `41\|3@1+` | 1 | 0 |  |  | 2 ENABLED, 4 FAULT, 7 SNA, 1 STANDBY, 3 STANDSTILL, 0 UNAVAILABLE |
| DI_stateCounter | `44\|4@1+` | 1 | 0 |  |  |  |
| DI_digitalSpeed | `48\|8@1+` | 1 | 0 | 0 to 250 |  | 255 SNA |
| DI_stateChecksum | `56\|8@1+` | 1 | 0 |  |  |  |

</details>
