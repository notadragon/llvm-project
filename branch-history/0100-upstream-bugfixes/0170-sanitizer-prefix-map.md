---
id: 0170-sanitizer-prefix-map
subject: '[clang][ASan] Remap the filenames sanitizers embed with -ffile-prefix-map'
depends: []
regenerates: []
fixes: [clang-881]
---

## Rationale
`-ffile-prefix-map` and `-fmacro-prefix-map` remapped `__FILE__` but not
the filenames the sanitizers embed, so the build path stayed in the object
and in the reports.

A UBSan source location took the presumed filename and applied only
`-fsanitize-undefined-strip-path-components=`; `EmitCheckSourceLocation`
now remaps it first, as `__FILE__` is, and then strips.

The ASan pass recorded the module identifier as the module name of every
global and passed the same name to `__asan_before_dynamic_init`.
`AddressSanitizerOptions` gains a `ModuleName` (the module identifier when
empty), which `ModuleAddressSanitizer` records instead; Clang's
`addSanitizers` sets it to the remapped identifier.  Both uses take the one
name, so a translation unit's own dynamic initialization is still not
reported as an initialization-order fiasco.  Under LTO the name is recorded
in the compile step, so the bitcode already carries it.  GCC had the same
defect.

## Compile gap
None: the code and its tests build and run on upstream alone.  The two
`%clang_cc1` IR tests are in `clang/test/CodeGen/`; the three run tests are
compiler-rt tests (`asan/TestCases/Posix`, `ubsan/TestCases/Misc/Posix`).

## Contents
- clang/lib/CodeGen/CGExpr.cpp : /\bFilename(String|Buf)\b|// The filename is remapped as __FILE__|// -ffile-prefix-map implies\), then stripped/
- clang/lib/CodeGen/BackendUtil.cpp : #1, #2, #3, #5
- llvm/include/llvm/Transforms/Instrumentation/AddressSanitizer.h : *
- llvm/lib/Transforms/Instrumentation/AddressSanitizer.cpp : *
- clang/test/CodeGen/sanitizer-prefix-map-ir.cpp : *
- clang/test/CodeGen/sanitizer-prefix-map-asan-lto.cpp : *
- compiler-rt/test/asan/TestCases/Posix/global-location-prefix-map.cpp : *
- compiler-rt/test/asan/TestCases/Posix/init-order-prefix-map.cpp : *
- compiler-rt/test/ubsan/TestCases/Misc/Posix/prefix-map.cpp : *
