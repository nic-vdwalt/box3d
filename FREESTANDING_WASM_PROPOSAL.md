# Freestanding WebAssembly Proposal

This branch is a technical prototype for issue #127. It is not an upstream-ready pull request. Core C changes in this branch were produced with LLM assistance and must be replaced with human-typed implementation before any upstream submission.

## Proposed foundation

- Distinguish raw `wasm32` from hosted Emscripten so pthread and stdio behavior remain unchanged for Emscripten.
- Remove `remainderf` from the raw-WASM angle path while preserving native behavior.
- Require raw-WASM embedders to install Box3D's existing allocator callbacks before the first allocation.
- Keep assertion and logging callbacks available while making their freestanding defaults silent.
- Make convenience recording file APIs fail cleanly when no hosted filesystem exists.
- Use 32-bit multiplication fallbacks on wasm32 to avoid compiler-runtime `__multi3` imports.

## Build evidence

`test/wasm_freestanding.sh` compiles every Box3D C source for raw wasm32 without an Odin sysroot or external libc shim. It fully links and audits a world create/destroy smoke module. It also performs a no-section-GC audit to keep the remaining hosted dependencies explicit.

The unresolved full-library surface is currently:

- file and formatted I/O: `fopen`, `fclose`, `fread`, `fwrite`, `fprintf`, `fscanf`, `printf`, `snprintf`
- sorting: `qsort`

These should be removed through Box3D-owned policies rather than by adding a miniature libc. The file APIs can be disabled or routed through callbacks, diagnostics can use `b3Log`, formatting sites can use purpose-built formatting or host callbacks, and the sensor sort can use a Box3D-owned deterministic sort.

## Open design decisions

1. Whether freestanding mode should be inferred from raw `wasm32` or enabled with an explicit build definition.
2. Whether allocator callbacks are mandatory or a dedicated failure callback should report use before initialization.
3. Whether file APIs should return failure, be excluded, or receive a platform I/O callback interface.
4. Whether timer and atomics mutex hooks belong in this feature or separate approved changes.
5. Which angle reduction algorithm provides the required behavior for very large finite inputs while preserving deterministic native results.

## Host-hooks branch

The stacked `proposal/wasm-host-hooks` branch prototypes an optional monotonic microsecond clock and an acquire/release mutex for wasm atomics builds. The smoke test checks advancing and decreasing clock values, and `test/wasm_mutex.sh` stress-tests the actual mutex with one through four Node workers sharing WebAssembly memory.
