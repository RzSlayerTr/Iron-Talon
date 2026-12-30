param(
    [ValidateSet('Controls','Flight','Model','Airfield','Circuit')]
    [string] $Check = 'Controls',
    [switch] $ExperimentalFlight,
    [string] $Engine = (Join-Path $env:USERPROFILE 'Epic Games\UE_5.9\Engine')
)

$ErrorActionPreference = 'Stop'
$Project = (Resolve-Path "$PSScriptRoot/../Game/IronTalon.uproject").Path
$Log = Join-Path (Split-Path $Project) "Saved/Logs/$Check.log"
$Flag = if ($Check -eq 'Controls') { '-TalonInputTest' } else { "-Talon${Check}Test" }
$Editor = Join-Path $Engine 'Binaries/Win64/UnrealEditor-Cmd.exe'
$Arguments = @(
    ('"' + $Project + '"'), '/Engine/Maps/Entry', '-game', '-nullrhi', '-nosound',
    '-unattended', '-NoSplash', '-NoLiveCoding', '-NoP4', '-NoAssetRegistryCache',
    $Flag, ('-ExecCmds="IronTalon.Check' + $Check + ',Quit"'), ('-abslog="' + $Log + '"')
)
if ($ExperimentalFlight) { $Arguments += '-TalonExperimentalFlight' }
$started = [DateTime]::UtcNow
$Run = Start-Process -FilePath $Editor -ArgumentList $Arguments -WindowStyle Hidden -PassThru -Wait
if ((Get-Item -LiteralPath $Log).LastWriteTimeUtc -lt $started -or
    (Select-String -LiteralPath $Log -Pattern ': Error:|Fatal error:' -Quiet)) {
    throw "Stale log or engine error in $Log"
}
$Results = Select-String -LiteralPath $Log -Pattern "Talon$Check" | ForEach-Object { $_.Line }
$Results
if ($Run.ExitCode -ne 0 -or !($Results -match "Talon$Check result PASS") -or ($Results -match 'FAIL')) {
    throw "$Check failed or incomplete, view $Log"
}
