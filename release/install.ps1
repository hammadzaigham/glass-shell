param(
  [ValidateSet('full', 'widgets', 'start', 'taskbar')]
  [string]$Profile = 'full',
  [switch]$HideWindowsRecent
)

$ErrorActionPreference = 'Stop'

# Check elevation (Windhawk stores mod settings under HKLM).
$isAdmin = ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole(
  [Security.Principal.WindowsBuiltInRole]::Administrator
)
if (-not $isAdmin) {
  Write-Error "Please run install.ps1 from an elevated (Administrator) PowerShell prompt."
  exit 1
}

$windhawkRoot = 'C:\ProgramData\Windhawk'
$modsSourceDir = Join-Path $windhawkRoot 'ModsSource'
$regModsRoot = 'HKLM:\SOFTWARE\Windhawk\Engine\Mods'
if (-not (Test-Path $windhawkRoot) -or -not (Test-Path $regModsRoot)) {
  Write-Error "Windhawk does not appear to be installed at $windhawkRoot. Install Windhawk first: https://windhawk.net/"
  exit 1
}

$root = $PSScriptRoot
$preset = Get-Content -Raw -Encoding UTF8 (Join-Path $root 'preset.json') | ConvertFrom-Json
$selectedMods = @($preset.profiles.$Profile.mods)
Write-Host "Installing profile '$Profile': $($preset.profiles.$Profile.description)" -ForegroundColor Cyan

# Automatic backup before touching any settings.
$stamp = Get-Date -Format 'yyyyMMdd-HHmmss'
$backupDir = Join-Path $root "backups\$stamp"
New-Item -ItemType Directory -Force -Path $backupDir | Out-Null
$backupData = [ordered]@{ timestamp = $stamp; profile = $Profile; mods = [ordered]@{} }

foreach ($modId in $selectedMods) {
  $modKey = "$regModsRoot\$modId"
  if (Test-Path $modKey) {
    $entry = [ordered]@{ meta = [ordered]@{}; settings = [ordered]@{} }
    $metaProps = Get-ItemProperty $modKey
    foreach ($name in 'Version', 'Disabled', 'Include', 'LibraryFileName') {
      if ($null -ne $metaProps.$name) { $entry.meta[$name] = $metaProps.$name }
    }
    $settingsKey = "$modKey\Settings"
    if (Test-Path $settingsKey) {
      $sp = Get-ItemProperty $settingsKey
      foreach ($prop in $sp.PSObject.Properties) {
        if ($prop.Name -notmatch '^PS') { $entry.settings[$prop.Name] = $prop.Value }
      }
    }
    $backupData.mods[$modId] = $entry
  }
}
foreach ($oldMod in $preset.replacesMods) {
  $oldKey = "$regModsRoot\$oldMod"
  if (Test-Path $oldKey) {
    $backupData.mods[$oldMod] = [ordered]@{ meta = [ordered]@{ Disabled = (Get-ItemProperty $oldKey).Disabled }; settings = [ordered]@{} }
  }
}
$backupData | ConvertTo-Json -Depth 10 | Set-Content -Path (Join-Path $backupDir 'settings-backup.json') -Encoding UTF8
if (Test-Path (Join-Path $modsSourceDir 'glass-shell.wh.cpp')) {
  Copy-Item -Force (Join-Path $modsSourceDir 'glass-shell.wh.cpp') (Join-Path $backupDir 'glass-shell.wh.cpp')
}
Write-Host "Saved backup to $backupDir" -ForegroundColor DarkGray

# Copy unified custom mod source into Windhawk.
if ($selectedMods -contains 'glass-shell') {
  $srcMod = Join-Path $root 'mods\glass-shell.wh.cpp'
  Copy-Item -Force $srcMod (Join-Path $modsSourceDir 'glass-shell.wh.cpp')
  Write-Host "Copied unified glass-shell.wh.cpp to $modsSourceDir" -ForegroundColor Green

  # Disable legacy standalone mods if present so they do not double-hook Explorer/Start/Search.
  foreach ($oldMod in $preset.replacesMods) {
    $oldPath = "SOFTWARE\Windhawk\Engine\Mods\$oldMod"
    $ok = [Microsoft.Win32.Registry]::LocalMachine.OpenSubKey($oldPath, $true)
    if ($ok) {
      $ok.SetValue('Disabled', 1, [Microsoft.Win32.RegistryValueKind]::DWord)
      $ok.SetValue('SettingsChangeTime', [int][DateTimeOffset]::UtcNow.ToUnixTimeSeconds(), [Microsoft.Win32.RegistryValueKind]::DWord)
      $ok.Close()
      Write-Host "Disabled legacy mod '$oldMod' (merged into glass-shell 1.0.0)." -ForegroundColor Yellow
    }
  }
}

# Apply settings for each selected mod.
$missing = @()
$now = [int][DateTimeOffset]::UtcNow.ToUnixTimeSeconds()
foreach ($modId in $selectedMods) {
  $regSubPath = "SOFTWARE\Windhawk\Engine\Mods\$modId"
  $k = [Microsoft.Win32.Registry]::LocalMachine.OpenSubKey($regSubPath, $true)
  if (-not $k) {
    $missing += $modId
    continue
  }
  $s = $k.OpenSubKey('Settings', $true)
  if (-not $s) { $s = $k.CreateSubKey('Settings') }
  $cfgObj = $preset.settings.$modId
  $props = $cfgObj.PSObject.Properties
  foreach ($p in $props) {
    if ($p.Value -is [int] -or $p.Value -is [long]) {
      $s.SetValue($p.Name, [int]$p.Value, [Microsoft.Win32.RegistryValueKind]::DWord)
    } else {
      $s.SetValue($p.Name, [string]$p.Value, [Microsoft.Win32.RegistryValueKind]::String)
    }
  }
  # Remove stale array entries for stylers so old rules do not linger.
  foreach ($valName in $s.GetValueNames()) {
    if ($valName -match '^(controlStyles|webContentStyles|styleConstants)\[' -and $props.Name -notcontains $valName) {
      $s.DeleteValue($valName)
    }
  }
  $s.Close()
  $k.SetValue('SettingsChangeTime', $now, [Microsoft.Win32.RegistryValueKind]::DWord)
  $k.Close()
  Write-Host "Applied settings for $modId" -ForegroundColor Green
}

if ($HideWindowsRecent) {
  Set-ItemProperty 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Explorer\Advanced' -Name 'Start_TrackDocs' -Value 0 -Type DWord
  Set-ItemProperty 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Explorer\Advanced' -Name 'Start_TrackProgs' -Value 0 -Type DWord
  Set-ItemProperty 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Explorer\Advanced' -Name 'Start_IrisRecommendations' -Value 0 -Type DWord
  Set-ItemProperty 'HKCU:\Software\Microsoft\Windows\CurrentVersion\Start' -Name 'ShowRecentList' -Value 0 -Type DWord
  Write-Host "Disabled Windows Start Menu recent items and recommendations." -ForegroundColor Green
}

if ($missing.Count -gt 0) {
  Write-Host ""
  Write-Host "Not yet installed in Windhawk (install from Windhawk UI, then re-run install.ps1):" -ForegroundColor Yellow
  foreach ($m in $missing) { Write-Host "  - $m" }
  if ($missing -contains 'glass-shell') {
    Write-Host "  (For glass-shell: open Windhawk -> Create a new mod -> paste mods\glass-shell.wh.cpp -> Save & Compile.)" -ForegroundColor DarkYellow
  }
}

Write-Host ""
Write-Host "Done! If you updated glass-shell.wh.cpp source, open Windhawk and click Compile/Save on 'Glass Shell' once so Windhawk builds v1.0.0." -ForegroundColor Cyan
