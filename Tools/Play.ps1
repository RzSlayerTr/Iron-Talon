param(
    [string] $Engine = (Join-Path $env:USERPROFILE 'Epic Games\UE_5.9\Engine'),
    [switch] $Windowed
)

$ErrorActionPreference = 'Stop'
$project = (Resolve-Path "$PSScriptRoot/../Game/IronTalon.uproject").Path
$editor = Join-Path $Engine 'Binaries/Win64/UnrealEditor.exe'
if (-not (Test-Path -LiteralPath $editor)) {
    throw "UnrealEditor.exe bulunamadi. -Engine ile Engine dizinini belirtin."
}
if (-not (Test-Path -LiteralPath "$PSScriptRoot/../Game/Binaries/Win64/UnrealEditor-IronTalon.dll")) {
    & "$PSScriptRoot/Build.ps1" -Engine $Engine
    if ($LASTEXITCODE -ne 0) { throw "Derleme hatasi. Game/Saved/Logs/Build.log" }
}
$options = @('-game', '-NoSplash')
if ($Windowed) { $options += @('-windowed','-ResX=1280','-ResY=720') }
& $editor $project @options
