# Compile every Black Moon sketch: the stage sketches and the bench tools. Stops on the first failure.
# Usage:  powershell -ExecutionPolicy Bypass -File Setup\verify-all.ps1

$cli  = "$env:USERPROFILE\arduino-cli\arduino-cli.exe"
$fqbn = "esp32:esp32:esp32s3:CDCOnBoot=cdc"
$root = Join-Path $PSScriptRoot ".."

$sketches = @(
  "Stages\00-Sniffer\Output\blackmoon_sniffer_v0_2",
  "Stages\01-Panel-Bench\Output\blackmoon_shifter_stage1_v0_7",
  "Stages\02-CAN-Truth\Output\blackmoon_shifter_stage2_v0_5",
  "Tools\Relay-Exerciser\Output\blackmoon_relay_exerciser_v0_7"    # bench tool, not a stage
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
