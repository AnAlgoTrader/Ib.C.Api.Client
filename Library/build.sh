#!/usr/bin/env bash
set -euo pipefail

# Build Ib.Cpp.Api.Client (currently: generated IBKR proto bindings).
# The build directory defaults to ./build inside this Library folder.
#
# Usage:
#   ./build.sh [build-dir] [cmake-args...]
#
# Examples:
#   ./build.sh
#   ./build.sh build
#   ./build.sh build-release -DCMAKE_BUILD_TYPE=Release

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="${1:-$SCRIPT_DIR/build}"
if [ $# -gt 0 ]; then
  shift
fi

JOBS="$(command -v nproc >/dev/null 2>&1 && nproc || echo 4)"

echo "==> Project dir: $SCRIPT_DIR"
echo "==> Build dir:   $BUILD_DIR"
echo

missing=0

check_cmd() {
  local name="$1"
  local hint="$2"
  if command -v "$name" >/dev/null 2>&1; then
    printf "  [ok]   %-10s %s\n" "$name" "$(command -v "$name")"
  else
    printf "  [miss] %-10s %s\n" "$name" "$hint"
    missing=1
  fi
}

echo "==> Checking tools"
check_cmd cmake "Install CMake (e.g. apt install cmake / dnf install cmake / pacman -S cmake)"
check_cmd protoc "Install Protobuf compiler (e.g. apt install protobuf-compiler / dnf install protobuf-compiler / pacman -S protobuf)"

# C++ compiler check (cmake will also check, but this gives a clearer message)
if command -v c++ >/dev/null 2>&1; then
  printf "  [ok]   %-10s %s\n" "c++" "$(command -v c++)"
elif command -v g++ >/dev/null 2>&1; then
  printf "  [ok]   %-10s %s\n" "g++" "$(command -v g++)"
elif command -v clang++ >/dev/null 2>&1; then
  printf "  [ok]   %-10s %s\n" "clang++" "$(command -v clang++)"
else
  printf "  [miss] %-10s %s\n" "c++" "Install a C++ compiler (e.g. apt install g++ / dnf install gcc-c++ / pacman -S gcc)"
  missing=1
fi

echo
echo "==> Detected versions (when available)"
if command -v cmake >/dev/null 2>&1; then cmake --version | head -n 1; fi
if command -v protoc >/dev/null 2>&1; then protoc --version; fi
if command -v c++ >/dev/null 2>&1; then c++ --version | head -n 1; fi

echo
if [ "$missing" -ne 0 ]; then
  echo "Missing required tool(s). Install them and re-run this script."
  echo
  echo "Common packages:"
  echo "  Debian/Ubuntu: sudo apt install cmake protobuf-compiler libprotobuf-dev g++"
  echo "  Fedora:        sudo dnf install cmake protobuf-compiler protobuf-devel gcc-c++"
  echo "  Arch:          sudo pacman -S cmake protobuf gcc"
  exit 2
fi

echo "==> Configuring"
cmake -S "$SCRIPT_DIR" -B "$BUILD_DIR" "$@"

echo
echo "==> Building (target: ibkr_proto)"
cmake --build "$BUILD_DIR" --target ibkr_proto -j "$JOBS"

echo
echo "==> Done"
echo "Generated proto sources:"
echo "  $BUILD_DIR/generated/ibkr/proto/"
