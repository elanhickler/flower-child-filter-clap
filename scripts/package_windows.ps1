param([string]$Configuration = 'Release')
$ErrorActionPreference = 'Stop'
$repo = (Resolve-Path (Join-Path $PSScriptRoot '..')).Path
$productVersion = [regex]::Match((Get-Content -LiteralPath (Join-Path $repo "CMakeLists.txt") -Raw), 'set\(PRODUCT_VERSION "([^"]+)"\)').Groups[1].Value
if (!$productVersion) { throw "PRODUCT_VERSION missing" }
$assets = Join-Path $repo 'build/filters-of-mass-destruction-clap_assets'
$releaseRoot = Join-Path $repo 'release'
$stage = Join-Path $releaseRoot ('windows-' + (Get-Date -Format 'yyyyMMdd-HHmmss'))
New-Item -ItemType Directory -Path $stage -Force | Out-Null
foreach ($extension in @('clap', 'vst3', 'exe')) {
    $files = @(Get-ChildItem -LiteralPath $assets -Recurse -File -Filter "*.$extension" |
        Where-Object { $_.FullName -match "[\\/]$Configuration[\\/]" })
    if ($files.Count -ne 1) { throw "Expected one $extension artifact, found $($files.Count)" }
    Copy-Item -LiteralPath $files[0].FullName -Destination $stage
}
foreach ($name in @('LICENSE.md', 'README.md')) {
    Copy-Item -LiteralPath (Join-Path $repo $name) -Destination $stage
}
Copy-Item -LiteralPath (Join-Path $repo 'resources/presets') -Destination (Join-Path $stage 'Presets') -Recurse
Copy-Item -LiteralPath (Join-Path $repo 'docs') -Destination (Join-Path $stage 'Docs') -Recurse
Copy-Item -LiteralPath (Join-Path $repo 'libs/JUCE/LICENSE.md') -Destination (Join-Path $stage 'JUCE-LICENSE.md')
$archive = Join-Path $releaseRoot ('Filters-of-Mass-Destruction-' + $productVersion + '-windows-' + (Get-Date -Format 'yyyyMMdd-HHmmss') + '.zip')
Compress-Archive -Path (Join-Path $stage '*') -DestinationPath $archive
Get-FileHash -LiteralPath $archive -Algorithm SHA256
Write-Output $archive
