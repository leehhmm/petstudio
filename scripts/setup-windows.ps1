# 펫 공작소 윈도우 설치 (PowerShell에서 실행)
#   powershell -ExecutionPolicy Bypass -File scripts\setup-windows.ps1
$ErrorActionPreference = "Stop"
$Root = Split-Path -Parent $PSScriptRoot

Write-Host "[1/5] Node.js, arduino-cli 확인"
if (-not (Get-Command node -ErrorAction SilentlyContinue)) { winget install -e --id OpenJS.NodeJS.LTS }
if (-not (Get-Command arduino-cli -ErrorAction SilentlyContinue)) { winget install -e --id ArduinoSA.CLI }
$env:Path = [System.Environment]::GetEnvironmentVariable("Path", "Machine") + ";" + [System.Environment]::GetEnvironmentVariable("Path", "User")

Write-Host "[2/5] ESP32 보드 3.3.13 설치 (몇 분 걸려요)"
arduino-cli config init --overwrite | Out-Null
arduino-cli config set board_manager.additional_urls https://espressif.github.io/arduino-esp32/package_esp32_index.json
arduino-cli core update-index
arduino-cli core install esp32:esp32@3.3.13

Write-Host "[3/5] U8g2, ESP32Servo 라이브러리"
arduino-cli lib update-index
arduino-cli lib install U8g2
arduino-cli lib install ESP32Servo

Write-Host "[4/5] HuskyLens 라이브러리"
$Libs = Join-Path ([Environment]::GetFolderPath("MyDocuments")) "Arduino\libraries"
New-Item -ItemType Directory -Force -Path $Libs | Out-Null
$Zip = Join-Path $env:TEMP "huskylens.zip"
Invoke-WebRequest https://github.com/HuskyLens/HUSKYLENSArduino/archive/refs/heads/master.zip -OutFile $Zip
$Tmp = Join-Path $env:TEMP "huskylens"
if (Test-Path $Tmp) { Remove-Item -Recurse -Force $Tmp }
Expand-Archive $Zip -DestinationPath $Tmp
$Hl = Join-Path $Libs "HUSKYLENS"
if (Test-Path $Hl) { Remove-Item -Recurse -Force $Hl }
Move-Item (Join-Path $Tmp "HUSKYLENSArduino-master\HUSKYLENS") $Hl
$Core = Join-Path $Hl "HuskyLensProtocolCore.c"
(Get-Content $Core) -replace 'return &send_buffer;', 'return send_buffer;' | Set-Content $Core

Write-Host "[5/5] DoroPet 라이브러리"
$Dp = Join-Path $Libs "DoroPet"
if (Test-Path $Dp) { Remove-Item -Recurse -Force $Dp }
Copy-Item -Recurse (Join-Path $Root "firmware\DoroPet") $Dp

Write-Host "설치 완료! scripts\start-windows.bat 을 더블클릭해서 서버를 켜세요."
