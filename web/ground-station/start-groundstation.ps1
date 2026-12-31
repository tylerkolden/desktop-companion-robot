# One-click ground station for the RobotDog.
#   1. Joins this Windows PC to the RobotDog Wi-Fi hotspot.
#   2. Starts the ground station (groundstation.py) in its own window.
#   3. Opens the dashboard at http://localhost:8080.
#
# The RobotDog hotspot is open (no password), so nothing needs to be typed.
#
# Run from PowerShell:
#   powershell -ExecutionPolicy Bypass -File web\ground-station\start-groundstation.ps1
param([int]$Port = 8080)
$ErrorActionPreference = 'Stop'
$root = Resolve-Path (Join-Path $PSScriptRoot '..\..')
$ssid = 'RobotDog'
$dog = '192.168.4.1'
# ---- 1. join the open hotspot (adds a saved Wi-Fi network called RobotDog for this user) ----
$xml = @"
<?xml version="1.0"?>
<WLANProfile xmlns="http://www.microsoft.com/networking/WLAN/profile/v1">
  <name>$ssid</name>
  <SSIDConfig><SSID><name>$ssid</name></SSID></SSIDConfig>
  <connectionType>ESS</connectionType><connectionMode>manual</connectionMode>
  <MSM><security>
    <authEncryption><authentication>open</authentication><encryption>none</encryption><useOneX>false</useOneX></authEncryption>
  </security></MSM>
</WLANProfile>
"@
$tmp = Join-Path $env:TEMP 'robotdog-wlan.xml'
Set-Content -Path $tmp -Value $xml -Encoding utf8
try {
    netsh wlan add profile filename="$tmp" user=current | Out-Null
} finally {
    Remove-Item $tmp -Force -ErrorAction SilentlyContinue
}
Write-Host "Joining the $ssid Wi-Fi..."
netsh wlan connect name=$ssid ssid=$ssid | Out-Null

# Wait (up to 30 s) until the dog answers.
$ok = $false
for ($i = 0; $i -lt 30 -and -not $ok; $i++) {
    try { Invoke-WebRequest -UseBasicParsing -TimeoutSec 2 "http://$dog/state?watch=1" | Out-Null; $ok = $true }
    catch { Start-Sleep -Seconds 1 }
}
if (-not $ok) {
    Write-Host "The dog did not answer at $dog. Is it powered (USB) and is the RobotDog Wi-Fi in range?"
    exit 1
}
Write-Host "Dog found at $dog."

# ---- 2. start the ground station and open the dashboard ----
$script = Join-Path $root 'web\ground-station\groundstation.py'
Start-Process python -ArgumentList "`"$script`" --port $Port" -WorkingDirectory $root
Start-Sleep -Seconds 2
Start-Process "http://localhost:$Port"
Write-Host "Ground station running in its own window (close it or press Ctrl+C there to stop)."
