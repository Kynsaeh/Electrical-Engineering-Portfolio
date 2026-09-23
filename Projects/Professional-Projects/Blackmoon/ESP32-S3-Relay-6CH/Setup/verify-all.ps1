# Compile every Black Moon stage sketch. Stops on the first failure.
# Usage:  powershell -ExecutionPolicy Bypass -File Setup\verify-all.ps1

$cli  = "C:\Users\jbrad\arduino-cli\arduino-cli.exe"
$fqbn = "esp32:esp32:esp32s3:CDCOnBoot=cdc"
$root = Join-Path $PSScriptRoot "..\Stages"

$sketches = @(
  "00-Sniffer\Output\blackmoon_sniffer_v0_2",
  "01-Panel-Bench\Output\blackmoon_shifter_stage1_v0_7",
  "02-CAN-Truth\Output\blackmoon_shifter_stage2_v0_5"
)

foreach ($s in $sketches) {
  $path = Join-Path $root $s
  Write-Host "=== $s ===" -ForegroundColor Cyan
  & $cli compile --fqbn $fqbn --warnings more $path
  if ($LASTEXITCODE -ne 0) {
    Write-Host "FAILED: $s" -ForegroundColor Red
    exit 1
  }
}
Write-Host "All sketches compiled." -ForegroundColor Green
