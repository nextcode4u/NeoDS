#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
mkdir -p build/tests
${CC:-cc} -Wall -Wextra -Werror -fsanitize=address,undefined \
    -Iarm9/include arm9/source/LaunchPath.c tests/launch_path.c -o build/tests/launch_path
build/tests/launch_path
make -j4
readelf="${ARM_NONE_EABI_PATH:-${WONDERFUL_TOOLCHAIN:-/opt/wonderful}/toolchain/gcc-arm-none-eabi/bin/}arm-none-eabi-readelf"
"$readelf" -sW build/arm7.elf | python3 tests/arm7_abi.py
