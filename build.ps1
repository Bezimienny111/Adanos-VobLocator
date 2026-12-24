param([string]$Sdk="$PSScriptRoot\..\Adanos-Core\sdk")
$ErrorActionPreference='Stop'
& "$Sdk\build.ps1" -Root $PSScriptRoot -Name VobLocator
