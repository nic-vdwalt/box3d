#!/usr/bin/env bash
set -euo pipefail

root=$(cd "$(dirname "$0")/.." && pwd)
build_dir=${BOX3D_WASM_BUILD_DIR:-"$root/build/wasm-freestanding"}
wasm_cc=${WASM_CC:-clang}
wasm_ld=${WASM_LD:-wasm-ld}
llvm_nm=${LLVM_NM:-llvm-nm}

rm -rf "$build_dir"
mkdir -p "$build_dir"

common_flags=(
	-c -O2 -std=gnu17 --target=wasm32 -ffreestanding -nostdlibinc
	-isystem "$root/test/wasm_include" -I"$root/include" -I"$root/src" -include "$root/test/wasm_freestanding.h"
	-DBOX3D_DISABLE_SIMD -DNDEBUG
)

for source in "$root"/src/*.c; do
	object="$build_dir/$(basename "${source%.c}.o")"
	"$wasm_cc" "${common_flags[@]}" "$source" -o "$object"
done

"$wasm_cc" "${common_flags[@]}" -fno-builtin "$root/test/wasm_freestanding.c" -o "$build_dir/wasm_freestanding.o"
"$wasm_cc" "${common_flags[@]}" "$root/test/wasm_smoke.c" -o "$build_dir/wasm_smoke.o"
"$wasm_ld" --no-entry --export=main -o "$build_dir/box3d_smoke.wasm" "$build_dir"/*.o

if "$wasm_ld" --no-entry --export=main --no-gc-sections --error-limit=0 \
	-o "$build_dir/box3d_smoke_all.wasm" "$build_dir"/*.o 2>"$build_dir/full-link-errors.txt"; then
	echo "Expected the full prototype link to identify unresolved hosted APIs"
	exit 1
fi
expected=$'fclose\nfopen\nfprintf\nfread\nfscanf\nfwrite\nprintf\nqsort\nsnprintf'
actual=$(sed -n 's/.*undefined symbol: //p' "$build_dir/full-link-errors.txt" | sort -u)
if [[ "$actual" != "$expected" ]]; then
	echo "Unexpected full-link dependencies:"
	echo "$actual"
	exit 1
fi

undefined=$(
	"$llvm_nm" --undefined-only "$build_dir/box3d_smoke.wasm" |
		sed -E '/(__indirect_function_table|__stack_pointer)$/d; /^[[:space:]]*$/d'
)
if [[ -n "$undefined" ]]; then
	echo "Unexpected undefined symbols:"
	echo "$undefined"
	exit 1
fi
