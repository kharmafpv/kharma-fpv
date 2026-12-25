#!/bin/bash
# Modified by KHARMA FPV, 2026-12-25: Inter font
# Build the KHARMA FPV firmware and name the file after its version.
# Usage: tools/kharma-build.sh <new build folder> [tx16smk3|gx15|tx16s]
# tx16s is the TX16S MK2 and MK1. Without a radio, the TX16S MK3 is built.
# Needs cmake, ninja, the Arm GNU toolchain and the Python packages of EdgeTX in PATH.
set -e
src=$(cd "$(dirname "$0")/.." && pwd)
build=${1:?Usage: tools/kharma-build.sh <new build folder> [tx16smk3|gx15|tx16s]}
radio=${2:-tx16smk3}
case $radio in
  tx16smk3) pcb=(-DPCB=TX16SMK3); type=uf2;;
  gx15) pcb=(-DPCB=GX15); type=uf2;;
  tx16s) pcb=(-DPCB=X10 -DPCBREV=TX16S); type=bin;;
  *) echo "Unknown radio: $radio" >&2; exit 1;;
esac
if [ -e "$build" ]; then echo "$build exists: use a new folder" >&2; exit 1; fi
version=$(sed -n 's/^kharma=//p' "$src/sdcard/kharma-versions.txt")
unset EDGETX_VERSION_TAG EDGETX_VERSION_PREFIX EDGETX_VERSION_SUFFIX

cmake -S "$src" -B "$build" -G Ninja "${pcb[@]}" -DCMAKE_BUILD_TYPE=Release \
      -DPython3_EXECUTABLE="$(command -v python3)" -Wno-dev
cmake --build "$build" --target arm-none-eabi-configure
cmake --build "$build/arm-none-eabi" --target firmware-size
cp "$build/arm-none-eabi/firmware.$type" "$build/kharma-$radio-$version.$type"
echo "$build/kharma-$radio-$version.$type"
