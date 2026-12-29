param(
  [string]$BackupPath
)

$ErrorActionPreference = 'Stop'

$isAdmin = ([Security.Principal.WindowsPrincipal][Security.Principal.WindowsIdentity]::GetCurrent()).IsInRole(
  [Security.Principal.WindowsBuiltInRole]::Administrator
)
if (-not $isAdmin) {
  Write-Error "Please run restore.ps1 from an elevated (Administrator) PowerShell prompt."
  exit 1
}

$root = $PSScriptRoot
if (-not $BackupPath) {
  $latest = Get-ChildItem (Join-Path $root 'backups') -Directory -ErrorAction SilentlyContinue |
    Sort-Object Name -Descending | Select-Object -First 1
  if (-not $latest) {
    Write-Error "No backup found in $root\backups."
    exit 1
  }
  $BackupPath = $latest.FullName
}

$backupJson = Join-Path $BackupPath 'settings-backup.json'
if (-not (Test-Path $backupJson)) {
  Write-Error "Backup file not found: $backupJson"
  exit 1
}

$data = Get-Content -Raw -Encoding UTF8 $backupJson | ConvertFrom-Json
$now = [int][DateTimeOffset]::UtcNow.ToUnixTimeSeconds()

foreach ($prop in $data.mods.PSObject.Properties) {
  $modId = $prop.Name
  $entry = $prop.Value
  $k = [Microsoft.Win32.Registry]::LocalMachine.OpenSubKey("SOFTWARE\Windhawk\Engine\Mods\$modId", $true)
  if (-not $k) { continue }
  foreach ($mp in $entry.meta.PSObject.Properties) {
    if ($mp.Name -eq 'Disabled') {
      $k.SetValue('Disabled', [int]$mp.Value, [Microsoft.Win32.RegistryValueKind]::DWord)
    } else {
      $k.SetValue($mp.Name, [string]$mp.Value, [Microsoft.Win32.RegistryValueKind]::String)
    }
  }
  $settingsProps = @($entry.settings.PSObject.Properties)
  if ($settingsProps.Count -gt 0) {
    $s = $k.OpenSubKey('Settings', $true)
    if (-not $s) { $s = $k.CreateSubKey('Settings') }
    foreach ($valName in $s.GetValueNames()) {
      if ($settingsProps.Name -notcontains $valName) { $s.DeleteValue($valName) }
    }
    foreach ($sp in $settingsProps) {
      if ($sp.Value -is [int] -or $sp.Value -is [long]) {
        $s.SetValue($sp.Name, [int]$sp.Value, [Microsoft.Win32.RegistryValueKind]::DWord)
      } else {
        $s.SetValue($sp.Name, [string]$sp.Value, [Microsoft.Win32.RegistryValueKind]::String)
      }
    }
    $s.Close()
  }
  $k.SetValue('SettingsChangeTime', $now, [Microsoft.Win32.RegistryValueKind]::DWord)
  $k.Close()
  Write-Host "Restored $modId" -ForegroundColor Green
}

$srcBackup = Join-Path $BackupPath 'glass-shell.wh.cpp'
if (Test-Path $srcBackup) {
  Copy-Item -Force $srcBackup 'C:\ProgramData\Windhawk\ModsSource\glass-shell.wh.cpp'
  Write-Host "Restored glass-shell.wh.cpp source." -ForegroundColor Green
}

Write-Host "Restore complete from $BackupPath" -ForegroundColor Cyan
