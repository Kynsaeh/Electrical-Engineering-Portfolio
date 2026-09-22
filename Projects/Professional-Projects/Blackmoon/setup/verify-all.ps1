# Compile every Black Moon stage sketch. Stops on the first failure.
# Usage:  powershell -ExecutionPolicy Bypass -File setup\verify-all.ps1

$cli  = "C:\Users\jbrad\arduino-cli\arduino-cli.exe"
$fqbn = "esp32:esp32:esp32s3:CDCOnBoot=cdc"
$root = Join-Path $PSScriptRoot "..\stages"

$sketches = @(
  "00-sniffer\output\blackmoon_sniffer_v0_1",
  "01-panel-bench\output\blackmoon_shifter_stage1_v0_1",
  "02-can-truth\output\blackmoon_shifter_stage2_v0_1"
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
