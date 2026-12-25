#!/usr/bin/env bash
set -euo pipefail

CONFIGURATION="${1:-Debug}"
BUILD_DIR="${2:-build}"
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"

cmake -S "$ROOT" -B "$ROOT/$BUILD_DIR" -DCMAKE_BUILD_TYPE="$CONFIGURATION"
cmake --build "$ROOT/$BUILD_DIR" --config "$CONFIGURATION"
