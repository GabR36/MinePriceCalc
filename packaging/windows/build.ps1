# Gera o instalador do Windows (MinePriceCalc-x.y.z-win64.exe) via CPack/NSIS.
#
# Pré-requisitos:
#   - Qt 6 para MSVC 64-bit (ex.: C:\Qt\6.8.0\msvc2022_64) - Qt Online Installer ou aqtinstall
#   - Visual Studio 2022 (ou Build Tools) com "Desenvolvimento para desktop com C++"
#   - CMake 3.21+  e  NSIS 3 (https://nsis.sourceforge.io)  ->  winget install NSIS.NSIS
#
# Uso (no "Developer PowerShell for VS 2022"):
#   .\packaging\windows\build.ps1 -QtDir C:\Qt\6.8.0\msvc2022_64
param(
    [Parameter(Mandatory = $true)][string]$QtDir,
    [string]$BuildDir = "build-win"
)
$ErrorActionPreference = "Stop"
$Root = Resolve-Path (Join-Path $PSScriptRoot "..\..")
$Build = Join-Path $Root $BuildDir

if (-not (Get-Command makensis -ErrorAction SilentlyContinue)) {
    $nsis = "${env:ProgramFiles(x86)}\NSIS"
    if (Test-Path "$nsis\makensis.exe") { $env:PATH = "$nsis;$env:PATH" }
    else { throw "NSIS nao encontrado. Instale com: winget install NSIS.NSIS" }
}

cmake -S $Root -B $Build -DCMAKE_PREFIX_PATH="$QtDir" -DCMAKE_BUILD_TYPE=Release
if ($LASTEXITCODE) { throw "cmake configure falhou" }
cmake --build $Build --config Release --parallel
if ($LASTEXITCODE) { throw "build falhou" }

Push-Location $Build
try {
    cpack -C Release -G "NSIS;ZIP"
    if ($LASTEXITCODE) { throw "cpack falhou" }
} finally { Pop-Location }

Get-ChildItem $Build -Filter "minepricecalc-*-win64.*" | ForEach-Object { Write-Host ">> Gerado: $($_.FullName)" }
