#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
build_dir=${BOX3D_WASM_MUTEX_BUILD_DIR:-"$root/build/wasm-mutex"}
wasm_cc=${WASM_CC:-clang}
wasm_ld=${WASM_LD:-wasm-ld}

rm -rf "$build_dir"
mkdir -p "$build_dir"

common_flags=(
	-c -O2 -std=gnu17 --target=wasm32 -ffreestanding -nostdlibinc -matomics -mbulk-memory
	-isystem "$root/test/wasm_include" -I"$root/include" -I"$root/src" -include "$root/test/wasm_freestanding.h"
	-DBOX3D_DISABLE_SIMD -DNDEBUG
)

"$wasm_cc" "${common_flags[@]}" "$root/src/core.c" -o "$build_dir/core.o"
"$wasm_cc" "${common_flags[@]}" "$root/src/timer.c" -o "$build_dir/timer.o"
"$wasm_cc" "${common_flags[@]}" -fno-builtin "$root/test/wasm_freestanding.c" -o "$build_dir/wasm_freestanding.o"
"$wasm_cc" "${common_flags[@]}" "$root/test/wasm_mutex.c" -o "$build_dir/wasm_mutex.o"

"$wasm_ld" --no-entry --import-memory --shared-memory --max-memory=33554432 --export=__stack_pointer \
	-o "$build_dir/wasm_mutex.wasm" "$build_dir"/*.o
node "$root/test/wasm_mutex.mjs" "$build_dir/wasm_mutex.wasm"
