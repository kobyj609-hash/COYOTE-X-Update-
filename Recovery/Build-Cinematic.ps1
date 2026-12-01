$ErrorActionPreference='Stop'
$desktop=[Environment]::GetFolderPath('Desktop')
$builder=Join-Path $desktop 'updater\Build-Update.ps1'
if(!(Test-Path -LiteralPath $builder)){throw "Builder missing: $builder"}
$base='https://raw.githubusercontent.com/kobyj609-hash/COYOTE-X-Update-/571741ef8f00b01c1a657efe46ebaf3f6e583b7e/Recovery/'
$work=Join-Path $env:TEMP ('CoyotePrep-'+[guid]::NewGuid())
New-Item -ItemType Directory -Path $work | Out-Null
try {
foreach($name in @('Prepare-WebUI.ps1','Prepare-Icon.ps1')){
$url=$base+$name+'?nocache='+[guid]::NewGuid()
Invoke-WebRequest -UseBasicParsing -Uri $url -OutFile (Join-Path $work $name)
}
foreach($name in @('Prepare-WebUI.ps1','Prepare-Icon.ps1')){
& powershell.exe -NoProfile -ExecutionPolicy Bypass -File (Join-Path $work $name)
if($LASTEXITCODE -ne 0){throw "Preparation failed: $name"}
}
Push-Location (Split-Path $builder)
try{& powershell.exe -NoProfile -ExecutionPolicy Bypass -File $builder
if($LASTEXITCODE -ne 0){throw 'Builder failed'}}finally{Pop-Location}
}finally{Remove-Item -LiteralPath $work -Recurse -Force}
