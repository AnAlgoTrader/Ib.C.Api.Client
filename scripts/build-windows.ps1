#!/usr/bin/env pwsh
[CmdletBinding()]
param(
    [string]$Configuration = 'Debug',
    [string]$BuildDir = 'build',
    [switch]$Clean
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$buildPath = Join-Path $root $BuildDir

cmake -S $root -B $buildPath
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }

if ($Clean) {
    cmake --build $buildPath --config $Configuration --clean-first
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
    exit 0
}

# Ninja replaces the static archive on link; fail early with a clear message if it is locked (common on Windows).
$archive = Join-Path $buildPath 'libIb.C.Api.Client.a'
if (Test-Path $archive) {
    try {
        $stream = [System.IO.File]::Open($archive, [System.IO.FileMode]::Open, [System.IO.FileAccess]::ReadWrite, [System.IO.FileShare]::None)
        $stream.Close()
    } catch {
        throw "Build archive '$archive' is locked and cannot be replaced. Close any process using it (IDE/indexer/antivirus/debugger/shell), then rerun. Original error: $($_.Exception.Message)"
    }
}

cmake --build $buildPath --config $Configuration
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
