param(
    [string] $Engine = (Join-Path $env:USERPROFILE 'Epic Games\UE_5.9\Engine'),
    [ValidateSet('IronTalonEditor','IronTalon')]
    [string] $Target = 'IronTalonEditor',
    [ValidateSet('Development','DebugGame','Shipping')]
    [string] $Configuration = 'Development',
    [switch] $LocalNetFx
)

$ErrorActionPreference = 'Stop'
$Project = (Resolve-Path "$PSScriptRoot/../Game/IronTalon.uproject").Path
# MSVC response files can lose dotted Turkish I in the project path.
# Keep a stable junction so incremental builds share the same absolute paths.
if ($Project -match '[^\x00-\x7F]') {
    $Source = Split-Path $Project
    $AliasPath = Join-Path $env:TEMP 'IronTalonUE'
    if (!(Test-Path -LiteralPath $AliasPath)) {
        New-Item -ItemType Junction -Path $AliasPath -Target $Source | Out-Null
    }
    $AliasItem = Get-Item -LiteralPath $AliasPath
    if ($AliasItem.LinkType -ne 'Junction' -or $AliasItem.Target -cne $Source) {
        throw "Existing path $AliasPath points elsewhere"
    }
    $Project = Join-Path $AliasPath 'IronTalon.uproject'
}
$DotNet = Join-Path $Engine 'Binaries/ThirdParty/DotNet/10.0/win-x64/dotnet.exe'
$Ubt = Join-Path $Engine 'Binaries/DotNET/UnrealBuildTool/UnrealBuildTool.dll'
$Logs = Join-Path (Split-Path $Project) 'Saved/Logs'
[IO.Directory]::CreateDirectory($Logs) | Out-Null

$PreviousSDK = $env:UE_SDKS_ROOT
Push-Location "$Engine/Source"
try {
    if ($LocalNetFx) { $env:UE_SDKS_ROOT = & "$PSScriptRoot/NetFx.ps1" }
    & $DotNet $Ubt $Target Win64 $Configuration "-Project=$Project" -WaitMutex -NoEngineChanges -NoHotReloadFromIDE -NoUBA -MaxParallelActions=3 "-Log=$Logs/Build.log"
    $CompileResult = $LASTEXITCODE
} finally {
    $env:UE_SDKS_ROOT = $PreviousSDK
    Pop-Location
}
exit $CompileResult
