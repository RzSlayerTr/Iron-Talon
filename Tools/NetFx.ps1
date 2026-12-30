$ErrorActionPreference = 'Stop'
# Extract the signed Microsoft SDK payload without running the installer.
# Only this build process uses the private AutoSDK root.
$dir = Join-Path $env:TEMP 'IronTalonNetFx'
$root = Join-Path $dir 'AutoSDK'
$sdk = Join-Path $root 'HostWin64/Win64/Windows Kits/NETFXSDK/4.6.2'
if (!(Test-Path "$sdk/Include/um/mscoree.h") -or !(Test-Path "$sdk/Lib/um/x64/mscoree.lib")) {
    $catalog = Get-ChildItem "$env:ProgramData/Microsoft/VisualStudio/Packages/_Channels/*/catalog.json" | Select-Object -First 1
    $packages = (Get-Content -Raw -LiteralPath $catalog.FullName | ConvertFrom-Json -AsHashtable).packages
    $package = $packages | Where-Object { $_.payloads -and $_.payloads[0].fileName -eq 'sdk_tools462.msi' } | Select-Object -First 1
    if (!$package) { throw 'Visual Studio catalog contains no .NET Framework SDK 4.6.2' }
    [IO.Directory]::CreateDirectory($dir) | Out-Null
    foreach ($file in $package.payloads) {
        if ($file.fileName -notin 'sdk_tools462.msi','sdk_tools462.cab' -or
            ([uri]$file.url).Host -ne 'download.visualstudio.microsoft.com' -or
            ([uri]$file.url).Scheme -ne 'https') { throw 'Unexpected SDK source' }
        $local = Join-Path $dir $file.fileName
        if (!(Test-Path -LiteralPath $local)) {
            Invoke-WebRequest -Uri $file.url -OutFile $local -TimeoutSec 60
        }
        if ((Get-FileHash -LiteralPath $local).Hash -ne $file.sha256) { throw 'NetFx SHA-256 mismatch' }
    }

    # Resolve CAB file IDs to their original names using the read-only MSI tables.
    $installer = New-Object -ComObject WindowsInstaller.Installer
    $db = $installer.OpenDatabase("$dir/sdk_tools462.msi", 0)
    $view = $db.OpenView('SELECT `File`, `FileName`, `Directory_` FROM `File`, `Component` WHERE `File`.`Component_` = `Component`.`Component`')
    $view.Execute()
    $raw = Join-Path $dir 'Raw'
    [IO.Directory]::CreateDirectory($raw) | Out-Null
    & expand.exe "$dir/sdk_tools462.cab" '-F:*' $raw | Out-Null
    if ($LASTEXITCODE -ne 0) { throw 'CAB extraction failed' }
    $paths = @{ WindowsKitsIncludeUM='Include/um'; WindowKitsLibUM_x64='Lib/um/x64' }
    while ($row = $view.Fetch()) {
        $part = $paths[$row.StringData(3)]
        if ($part) {
            $destination = Join-Path $sdk $part
            [IO.Directory]::CreateDirectory($destination) | Out-Null
            $name = [IO.Path]::GetFileName($row.StringData(2).Split('|')[-1])
            Copy-Item -LiteralPath (Join-Path $raw $row.StringData(1)) -Destination (Join-Path $destination $name) -Force
        }
    }
}
if (!(Test-Path "$sdk/Include/um/mscoree.h") -or !(Test-Path "$sdk/Lib/um/x64/mscoree.lib")) {
    throw 'Missing mscoree.h or mscoree.lib'
}
$root
