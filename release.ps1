param([string]$Sdk="$PSScriptRoot\..\Adanos-Core\sdk",[string]$OutDir="$PSScriptRoot\dist",
      [ValidatePattern('^[0-9]+\.[0-9]+\.[0-9]+$')][string]$Version='0.1.4')
$ErrorActionPreference='Stop'
& "$PSScriptRoot\build.ps1" -Sdk $Sdk
. "$Sdk\Pack.ps1"
New-AdanosArchive $OutDir "Adanos-VobLocator-$Version" @{
    'AdanosPlugins/VobLocator.dll'="$PSScriptRoot\build\VobLocator.dll"
    'VobLocator.ini.example'="$PSScriptRoot\VobLocator.ini"
    'AdanosDocs/VobLocator.md'="$PSScriptRoot\README.md"
}
