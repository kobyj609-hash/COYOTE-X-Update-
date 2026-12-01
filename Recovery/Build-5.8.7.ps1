# COYOTE X 5.8.7 -- signed local build (no automatic installation)
$ErrorActionPreference = 'Stop'
$root = 'C:\COYOTE X V5.4.1'
$desktop = [Environment]::GetFolderPath('Desktop')
$builder = Join-Path $desktop 'updater\Build-Update.ps1'
$versionFile = Join-Path $root 'Dist-Cinematic\Windows\CoyoteVersion.txt'
$cpp = Join-Path $root 'Source\CoyoteX\CoyoteX.cpp'
$target = '5.8.7'
$sourceCommit = 'ad752932fb2fece0250081690a871f8d706ffd49'
$expectedZip = Join-Path $desktop ('COYOTE-X-UPDATE-' + $target + '.zip')
$log = Join-Path $desktop 'Coyote-5.8.7-build.log'

foreach ($file in @($builder, $versionFile, $cpp)) {
    if (-not (Test-Path -LiteralPath $file)) {
        throw ('Missing required file: ' + $file)
    }
}
$current = (Get-Content -LiteralPath $versionFile -Raw).Trim()
if ($current -ne '5.8.6') {
    throw ('Expected installed version 5.8.6, got ' + $current + '. No build attempted.')
}

$originalBuilderBytes = [IO.File]::ReadAllBytes($builder)
$builderText = [IO.File]::ReadAllText($builder)
$sourceBranch = '/development-v5.8/Recovery/'
$sourcePinned = '/' + $sourceCommit + '/Recovery/'
if (-not $builderText.Contains($sourceBranch)) {
    throw 'Unexpected Builder source URL. No local files changed.'
}
$builderText = $builderText.Replace($sourceBranch, $sourcePinned)
$builderText = [regex]::Replace($builderText, 'CoyoteX\.cpp\?nocache=\d+', 'CoyoteX.cpp')

$tempCpp = Join-Path $env:TEMP ('CoyoteX-587-' + [guid]::NewGuid().ToString('N') + '.cpp')
$url = 'https://raw.githubusercontent.com/kobyj609-hash/COYOTE-X-Update-/' + $sourceCommit + '/Recovery/Source/CoyoteX/CoyoteX.cpp'
$oldCppBytes = $null
$builderWasChanged = $false
$verified = $false

try {
    Invoke-WebRequest -UseBasicParsing -Uri $url -OutFile $tempCpp
    $downloaded = [IO.File]::ReadAllText($tempCpp)
    foreach ($marker in @(
        'class SCoyoteMark', 'DashboardPage(', 'LibraryPage(', 'EnginesPage(',
        'PerformancePage(', 'DownloadsPage(', 'UpdatesPage(', 'SettingsPage('
    )) {
        if (-not $downloaded.Contains($marker)) {
            throw ('Incomplete pinned source: ' + $marker)
        }
    }
    if ($downloaded.Contains('SWebBrowser')) {
        throw 'Unexpected embedded web browser in C++ source.'
    }
    Write-Host 'Verified: seven native pages and original coyote artwork.' -ForegroundColor Cyan

    $oldCppBytes = [IO.File]::ReadAllBytes($cpp)
    [IO.File]::WriteAllText($builder, $builderText, [Text.UTF8Encoding]::new($false))
    $builderWasChanged = $true
    $startedUtc = [DateTime]::UtcNow
    Write-Host ('Running existing signed Builder. Log: ' + $log) -ForegroundColor Cyan

    & powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -File $builder 2>&1 |
        Tee-Object -FilePath $log
    if ($LASTEXITCODE -ne 0) {
        throw ('Builder failed. Read: ' + $log)
    }
    if (-not (Test-Path -LiteralPath $expectedZip)) {
        throw ('Signed ZIP not found: ' + $expectedZip)
    }
    if ((Get-Item -LiteralPath $expectedZip).LastWriteTimeUtc -lt $startedUtc) {
        throw 'ZIP is older than the current build. Refusing stale package.'
    }
    $downloadHash = (Get-FileHash -LiteralPath $tempCpp -Algorithm SHA256).Hash
    $compiledHash = (Get-FileHash -LiteralPath $cpp -Algorithm SHA256).Hash
    if ($downloadHash -ne $compiledHash) {
        throw 'The project C++ does not match the pinned GitHub source.'
    }

    Add-Type -AssemblyName System.IO.Compression.FileSystem
    $archive = [IO.Compression.ZipFile]::OpenRead($expectedZip)
    try {
        $hasManifest = $false
        $hasSignature = $false
        $hasLauncher = $false
        foreach ($entry in $archive.Entries) {
            if ($entry.FullName -eq 'manifest.json') { $hasManifest = $true }
            if ($entry.FullName -eq 'manifest.sig') { $hasSignature = $true }
            if ($entry.FullName -like 'payload/*CoyoteX.exe') { $hasLauncher = $true }
        }
        if (-not ($hasManifest -and $hasSignature -and $hasLauncher)) {
            throw 'Signed ZIP is incomplete (manifest, signature or launcher missing).'
        }
        $stream = $archive.GetEntry('manifest.json').Open()
        $reader = New-Object System.IO.StreamReader($stream)
        try {
            $manifest = $reader.ReadToEnd() | ConvertFrom-Json
        }
        finally {
            $reader.Dispose()
        }
        if ($manifest.product -ne 'COYOTE X' -or $manifest.from -ne '5.8.6' -or $manifest.to -ne '5.8.7') {
            throw 'Manifest version or product mismatch.'
        }
    }
    finally {
        $archive.Dispose()
    }
    $verified = $true
    Write-Host ('SUCCESS: ' + $expectedZip) -ForegroundColor Green
    Write-Host 'Package prepared, NOT installed. Use the signed LocalUpdater to install.' -ForegroundColor Yellow
}
finally {
    if ($builderWasChanged) {
        [IO.File]::WriteAllBytes($builder, $originalBuilderBytes)
        Write-Host 'Original Builder script restored.' -ForegroundColor DarkGray
    }
    if (-not $verified -and $null -ne $oldCppBytes) {
        [IO.File]::WriteAllBytes($cpp, $oldCppBytes)
        Write-Host 'Previous project C++ restored after failed or unverified build.' -ForegroundColor Yellow
    }
    if (Test-Path -LiteralPath $tempCpp) {
        Remove-Item -LiteralPath $tempCpp -Force
    }
}
