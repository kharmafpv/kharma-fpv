#!/bin/bash
# Build the KHARMA FPV firmware for the TX16S MK3 and name the file after its version.
# Usage: tools/kharma-build.sh <new build folder>
# Needs cmake, ninja, the Arm GNU toolchain and the Python packages of EdgeTX in PATH.
set -e
src=$(cd "$(dirname "$0")/.." && pwd)
build=${1:?Usage: tools/kharma-build.sh <new build folder>}
if [ -e "$build" ]; then echo "$build exists: use a new folder" >&2; exit 1; fi
version=$(sed -n 's/^kharma=//p' "$src/sdcard/kharma-versions.txt")
unset EDGETX_VERSION_TAG EDGETX_VERSION_PREFIX EDGETX_VERSION_SUFFIX

cmake -S "$src" -B "$build" -G Ninja -DPCB=TX16SMK3 -DCMAKE_BUILD_TYPE=Release \
      -DPython3_EXECUTABLE="$(command -v python3)" -Wno-dev
cmake --build "$build" --target arm-none-eabi-configure
cmake --build "$build/arm-none-eabi" --target firmware-size
cp "$build/arm-none-eabi/firmware.uf2" "$build/kharma-tx16smk3-$version.uf2"
echo "$build/kharma-tx16smk3-$version.uf2"
