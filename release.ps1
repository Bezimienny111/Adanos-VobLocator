# SPDX-License-Identifier: MPL-2.0
param([string]$Sdk="$PSScriptRoot\..\Adanos-Core\sdk",[string]$OutDir="$PSScriptRoot\dist",
      [ValidatePattern('^[0-9]+\.[0-9]+\.[0-9]+$')][string]$Version='0.1.5')
$ErrorActionPreference='Stop'
& "$PSScriptRoot\build.ps1" -Sdk $Sdk
. "$Sdk\Pack.ps1"
New-AdanosArchive $OutDir "Adanos-VobLocator-$Version" @{
    'AdanosDocs/VobLocator-LICENSE.txt'="$PSScriptRoot\LICENSE"
    'AdanosPlugins/VobLocator.dll'="$PSScriptRoot\build\VobLocator.dll"
    'VobLocator.ini.example'="$PSScriptRoot\VobLocator.ini"
    'AdanosDocs/VobLocator.md'="$PSScriptRoot\README.md"
}
