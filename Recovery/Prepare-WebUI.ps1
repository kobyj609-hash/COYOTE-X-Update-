$ErrorActionPreference='Stop'
$root='C:\COYOTE X V5.4.1'
$project=Join-Path $root 'CoyoteX.uproject'
$module=Join-Path $root 'Source\CoyoteX\CoyoteX.Build.cs'
foreach($p in @($project,$module)){if(!(Test-Path -LiteralPath $p)){throw "Missing: $p"}}
$j=Get-Content -LiteralPath $project -Raw | ConvertFrom-Json
$s=Get-Content -LiteralPath $module -Raw
if($s -notmatch '"WebBrowser"'){
$rx=[regex]::new('public\s+CoyoteX\s*\([^)]*\)\s*:\s*base\s*\([^)]*\)\s*\{')
if($rx.Matches($s).Count -ne 1){throw 'Cannot locate unique CoyoteX constructor; no files changed'}
$s=$rx.Replace($s,{param($m) $m.Value+[Environment]::NewLine+'        PrivateDependencyModuleNames.Add("WebBrowser");'},1)
}
$plugins=@($j.Plugins | Where-Object {$_})
$existing=$plugins | Where-Object {$_.Name -eq 'WebBrowserWidget'}
if($existing){$existing.Enabled=$true}else{$plugins+= [pscustomobject]@{Name='WebBrowserWidget';Enabled=$true}}
if($j.PSObject.Properties['Plugins']){$j.Plugins=$plugins}else{$j | Add-Member -NotePropertyName Plugins -NotePropertyValue $plugins}
$backup=Join-Path $env:LOCALAPPDATA ('CoyoteX-config-backup-'+[guid]::NewGuid())
New-Item -ItemType Directory -Path $backup | Out-Null
Copy-Item -LiteralPath $project,$module -Destination $backup
try {
[IO.File]::WriteAllText($module,$s,[Text.UTF8Encoding]::new($false))
[IO.File]::WriteAllText($project,($j | ConvertTo-Json -Depth 100),[Text.UTF8Encoding]::new($false))
} catch {Copy-Item (Join-Path $backup 'CoyoteX.uproject') $project -Force;Copy-Item (Join-Path $backup 'CoyoteX.Build.cs') $module -Force;throw}
Write-Host "Configuration prepared. Backup: $backup" -ForegroundColor Green
