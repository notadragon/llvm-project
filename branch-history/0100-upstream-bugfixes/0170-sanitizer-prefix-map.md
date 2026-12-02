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
None in the code.  The tests do not stand alone: they sit in
`clang/test/Contracts/`, and the three under `Runnable/` use
`%libcxx_flags` and need the `contracts-libcxx` feature, which needs
libcontracts (`clang/test/Contracts/lit.local.cfg` and
`Runnable/lit.local.cfg`, added by later bands).  Their comments also cite
this fork's CLANG-881 and GCC mirrors.  For posting: the two `%clang_cc1`
IR tests (`sanitizer-prefix-map-ir.cpp`, `sanitizer-prefix-map-asan-lto.cpp`)
move to `clang/test/CodeGen/` unchanged apart from the comments, and the
three run tests become compiler-rt tests (`compiler-rt/test/asan/TestCases`,
`compiler-rt/test/ubsan/TestCases`) without `%libcxx_flags`; not moved here.

## Contents
- clang/lib/CodeGen/CGExpr.cpp : /\bFilename(String|Buf)\b|// The filename is remapped as __FILE__|// -ffile-prefix-map implies\), then stripped/
- clang/lib/CodeGen/BackendUtil.cpp : #1, #2, #3, #5
- llvm/include/llvm/Transforms/Instrumentation/AddressSanitizer.h : *
- llvm/lib/Transforms/Instrumentation/AddressSanitizer.cpp : *
- clang/test/Contracts/sanitizer-prefix-map-ir.cpp : *
- clang/test/Contracts/sanitizer-prefix-map-asan-lto.cpp : *
- clang/test/Contracts/Runnable/sanitizer-prefix-map-asan.cpp : *
- clang/test/Contracts/Runnable/sanitizer-prefix-map-asan-init-order.cpp : *
- clang/test/Contracts/Runnable/sanitizer-prefix-map-ubsan.cpp : *
