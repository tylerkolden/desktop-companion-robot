# One-click ground station for the RobotDog.
#   1. Joins this Windows PC to the RobotDog Wi-Fi hotspot.
#   2. Starts the ground station (groundstation.py) in its own window.
#   3. Opens the dashboard at http://localhost:8080.
#
# The hotspot password is kept only on this computer, in .tools\robotdog-wifi.txt (git ignores
# .tools, so it never goes into the repository). The first run asks for it if that file is
# missing; type 'wifi' in the dog's USB monitor to see the password. If the dog's password
# changes ('wifi new'), delete that file and run this again.
#
# Run from PowerShell:
#   powershell -ExecutionPolicy Bypass -File web\ground-station\start-groundstation.ps1
param([int]$Port = 8080)
$ErrorActionPreference = 'Stop'
$root = Resolve-Path (Join-Path $PSScriptRoot '..\..')
$ssid = 'RobotDog'
$dog = '192.168.4.1'
$pwFile = Join-Path $root '.tools\robotdog-wifi.txt'

# ---- 1. the password, kept locally ----
if (-not (Test-Path $pwFile)) {
    New-Item -ItemType Directory -Force (Split-Path $pwFile) | Out-Null
    $pw = Read-Host 'RobotDog Wi-Fi password (type wifi in the dog monitor to see it)'
    Set-Content -Path $pwFile -Value $pw.Trim() -Encoding ascii
}
$pw = (Get-Content $pwFile -Raw).Trim()

# ---- 2. join the hotspot (adds a saved Wi-Fi network called RobotDog for this user) ----
$xml = @"
<?xml version="1.0"?>
<WLANProfile xmlns="http://www.microsoft.com/networking/WLAN/profile/v1">
  <name>$ssid</name>
  <SSIDConfig><SSID><name>$ssid</name></SSID></SSIDConfig>
  <connectionType>ESS</connectionType><connectionMode>manual</connectionMode>
  <MSM><security>
    <authEncryption><authentication>WPA2PSK</authentication><encryption>AES</encryption><useOneX>false</useOneX></authEncryption>
    <sharedKey><keyType>passPhrase</keyType><protected>false</protected><keyMaterial>$pw</keyMaterial></sharedKey>
  </security></MSM>
</WLANProfile>
"@
$tmp = Join-Path $env:TEMP 'robotdog-wlan.xml'
Set-Content -Path $tmp -Value $xml -Encoding utf8
try {
    netsh wlan add profile filename="$tmp" user=current | Out-Null
} finally {
    Remove-Item $tmp -Force -ErrorAction SilentlyContinue   # the file held the password: remove it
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
    Write-Host "If the password changed, delete $pwFile and run this again."
    exit 1
}
Write-Host "Dog found at $dog."

# ---- 3. start the ground station and open the dashboard ----
$script = Join-Path $root 'web\ground-station\groundstation.py'
Start-Process python -ArgumentList "`"$script`" --port $Port" -WorkingDirectory $root
Start-Sleep -Seconds 2
Start-Process "http://localhost:$Port"
Write-Host "Ground station running in its own window (close it or press Ctrl+C there to stop)."
