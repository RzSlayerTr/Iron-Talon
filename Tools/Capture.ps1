param([switch] $Safety)
$ErrorActionPreference='Stop'
$Project=(Resolve-Path $PSScriptRoot/../Game/*.uproject).Path
$Exe=(Get-ChildItem "$env:USERPROFILE/Epic Games/UE_5.*/Engine/Binaries/Win64/UnrealEditor-Cmd.exe" | Select-Object -Last 1).FullName
$Log=(Join-Path (Split-Path $Project) 'Saved/Logs/TalonPictures.log')
$ArgsForPhotos = @('"' + $Project + '"','/Engine/Maps/Entry','-game','-unattended','-NoSound','-NoSplash','-RenderOffscreen','-windowed','-ResX=1366','-ResY=768','-NoP4','-NoLiveCoding','-TalonCapture','-abslog="' + $Log + '"')
if ($Safety) {
    $Log=Join-Path (Split-Path $Project) 'Saved/Logs/TalonSafetyPictures.log'
    $ArgsForPhotos = @(
        ('"' + $Project + '"'), '/Engine/Maps/Entry', '-game', '-unattended',
        '-RenderOffscreen', '-NoSplash', '-NoSound', '-NoP4', '-NoLiveCoding',
        '-windowed','-ResX=1366','-ResY=768','-TalonCapture','-TalonSafetyCapture',
        '-ModelContextProtocolPort=18344', ('-abslog="' + $Log + '"')
    )
}
$Proc=Start-Process -FilePath $Exe -ArgumentList $ArgsForPhotos -WindowStyle Hidden -PassThru
if (!$Proc.WaitForExit(180000)) {Write-Output "Timeout  $($Proc.Id)"
exit 2}
Select-String -Pattern "TalonCapture|Error:|Fatal error|LogD3D12RHI:.*GPU " $Log | Select-Object -Last 11 | ForEach-Object Line
Get-ChildItem "$PSScriptRoot/../Game/Saved/QA" -File | Select-Object Name,Length
exit $Proc.ExitCode
