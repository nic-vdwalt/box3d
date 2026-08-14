#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
build_dir=${BOX3D_WASM_ANGLE_BUILD_DIR:-"$root/build/wasm-angle"}
wasm_cc=${WASM_CC:-clang}
wasm_ld=${WASM_LD:-wasm-ld}

rm -rf "$build_dir"
mkdir -p "$build_dir"

"$wasm_cc" -c -O2 -std=gnu17 --target=wasm32 -ffreestanding -nostdlibinc \
	-isystem "$root/test/wasm_include" -I"$root/include" \
	"$root/test/wasm_angle.c" -o "$build_dir/wasm_angle.o"
"$wasm_ld" --no-entry -o "$build_dir/wasm_angle.wasm" "$build_dir/wasm_angle.o"
node "$root/test/wasm_angle.mjs" "$build_dir/wasm_angle.wasm"
