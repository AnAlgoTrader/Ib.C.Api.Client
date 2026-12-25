#!/usr/bin/env pwsh
[CmdletBinding()]
param(
    [string]$Configuration = 'Debug',
    [string]$BuildDir = 'build'
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot

cmake -S $root -B (Join-Path $root $BuildDir)
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

cmake --build (Join-Path $root $BuildDir) --config $Configuration
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
