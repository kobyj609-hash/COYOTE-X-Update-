# COYOTE X 5.8.6 — safe one-command Windows builder
# Builds a new signed package through the user's existing local signing tool.
# Does not install or replace the running launcher.
$ErrorActionPreference='Stop'
$root='C:\COYOTE X V5.4.1'
$desktop=[Environment]::GetFolderPath('Desktop')
$builder=Join-Path $desktop 'updater\Build-Update.ps1'
$versionFile=Join-Path $root 'Dist-Cinematic\Windows\CoyoteVersion.txt'
$targetVersion='5.8.6'
$sourceCommit='44c1a67bc5d963dfb1cd1be42ee16fdd25a2ae37'
$prefix='/development-v5.8/Recovery/'
$pin='/'+$sourceCommit+'/Recovery/'
$expectedZip=Join-Path $desktop ('COYOTE-X-UPDATE-'+$targetVersion+'.zip')
$log=Join-Path $desktop 'Coyote-5.8.6-build.log'

foreach($p in @($builder,$versionFile,(Join-Path $root 'CoyoteX.uproject'))){
 if(!(Test-Path -LiteralPath $p)){throw ('Missing required file: '+$p)}
}
$current=(Get-Content -LiteralPath $versionFile -Raw).Trim()
if($current -ne '5.8.5'){throw ('Expected installed version 5.8.5, found '+$current+'. No build attempted.')}
$originalBytes=[IO.File]::ReadAllBytes($builder)
$original=[IO.File]::ReadAllText($builder)
if(!$original.Contains($prefix)){throw 'Builder source URL no longer matches development-v5.8. No edits made.'}
$patched=$original.Replace($prefix,$pin)
# Remove only a stale cache suffix attached to the C++ source URL.
$patched=[regex]::Replace($patched,'CoyoteX\.cpp\?nocache=\d+','CoyoteX.cpp')
$raw='https://raw.githubusercontent.com/kobyj609-hash/COYOTE-X-Update-/'+$sourceCommit+'/Recovery/Source/CoyoteX/CoyoteX.cpp'
$temp=Join-Path $env:TEMP ('CoyoteX-586-'+[guid]::NewGuid()+'.cpp')
$sourceBackup=$null
$verifiedPackage=$false
try {
 Invoke-WebRequest -UseBasicParsing -Uri $raw -OutFile $temp
 $source=[IO.File]::ReadAllText($temp)
 foreach($required in @('class SCoyoteMark','TSharedRef<SWidget> DashboardPage','TSharedRef<SWidget> LibraryPage','TSharedRef<SWidget> EnginesPage','TSharedRef<SWidget> PerformancePage','TSharedRef<SWidget> DownloadsPage','TSharedRef<SWidget> UpdatesPage','TSharedRef<SWidget> SettingsPage')){
   if(!$source.Contains($required)){throw ('Source preflight failed: '+$required)}
 }
 if($source.Contains('SWebBrowser')){throw 'Unexpected embedded browser in the source.'}
 Write-Host 'Source verified: full native seven-page layout, no WebBrowser.' -ForegroundColor Cyan
 $sourcePath=Join-Path $root 'Source\CoyoteX\CoyoteX.cpp'
 if(!(Test-Path -LiteralPath $sourcePath)){throw ('Project source not found: '+$sourcePath)}
 $sourceBackup=[IO.File]::ReadAllBytes($sourcePath)
 Write-Host ('Installed version: '+$current+' | Output target: '+$targetVersion) -ForegroundColor Cyan
 [IO.File]::WriteAllText($builder,$patched,[Text.UTF8Encoding]::new($false))
 $started=[DateTime]::UtcNow
 Write-Host ('Running existing signed builder. Log: '+$log) -ForegroundColor Cyan
 & powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File $builder 2>&1 | Tee-Object -FilePath $log
 if($LASTEXITCODE -ne 0){throw ('Builder failed; see '+$log)}
 $expectedHash=(Get-FileHash -LiteralPath $temp -Algorithm SHA256).Hash
 $builtHash=(Get-FileHash -LiteralPath $sourcePath -Algorithm SHA256).Hash
 if($builtHash -ne $expectedHash){throw 'Builder did not compile the pinned 5.8.6 source. Refusing to accept the package.'}
 if(!(Test-Path -LiteralPath $expectedZip)){throw ('Build ended but signed ZIP is missing: '+$expectedZip)}
 if((Get-Item -LiteralPath $expectedZip).LastWriteTimeUtc -lt $started){throw 'Found an old ZIP instead of a fresh build.'}
 Add-Type -AssemblyName System.IO.Compression.FileSystem
 $archive=[IO.Compression.ZipFile]::OpenRead($expectedZip)
 try{
   $paths=@($archive.Entries | ForEach-Object {$_.FullName})
   foreach($entry in @('manifest.json','manifest.sig')){
     if($paths -notcontains $entry){throw ('Incomplete signed ZIP: missing '+$entry)}
   }
   $stream=$archive.GetEntry('manifest.json').Open()
   $reader=New-Object IO.StreamReader($stream)
   try{$manifest=$reader.ReadToEnd() | ConvertFrom-Json}finally{$reader.Dispose()}
   if($manifest.product -ne 'COYOTE X' -or $manifest.from -ne '5.8.5' -or $manifest.to -ne '5.8.6'){
     throw 'Update manifest version or product mismatch. No installation attempted.'
   }
   if(!(@($paths | Where-Object {$_ -match '^payload/.*CoyoteX\.exe}).Count)){throw 'Launcher EXE not found in signed ZIP payload.'}
 }finally{$archive.Dispose()}
 $verifiedPackage=$true
 Write-Host ('SUCCESS: '+$expectedZip) -ForegroundColor Green
 Write-Host 'Launcher was NOT installed. Use the signed local updater to install the ZIP.' -ForegroundColor Yellow
}finally{
 if(!$verifiedPackage -and $null -ne $sourceBackup){
   [IO.File]::WriteAllBytes($sourcePath,$sourceBackup)
   Write-Host 'Previous project C++ restored because package was not verified.' -ForegroundColor Yellow
 }
 [IO.File]::WriteAllBytes($builder,$originalBytes)
 if(Test-Path -LiteralPath $temp){Remove-Item -LiteralPath $temp -Force}
 Write-Host 'Original Builder script restored.' -ForegroundColor DarkGray
}
}).Count)){throw 'Launcher EXE not found in signed ZIP payload.'}
 }finally{$archive.Dispose()}
 Write-Host ('SUCCESS: '+$expectedZip) -ForegroundColor Green
 Write-Host 'Launcher was NOT installed. Use the signed local updater to install the ZIP.' -ForegroundColor Yellow
}finally{
 [IO.File]::WriteAllBytes($builder,$originalBytes)
 if(Test-Path -LiteralPath $temp){Remove-Item -LiteralPath $temp -Force}
 Write-Host 'Original Builder script restored.' -ForegroundColor DarkGray
}
