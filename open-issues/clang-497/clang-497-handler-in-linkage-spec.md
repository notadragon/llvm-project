# CLANG-497: A replacement violation handler defined inside `extern "C++" { }` is not installed

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-a-15)
**Affects:** `-fcontracts` (and the D4299 C handler path); a replacement
`::handle_contract_violation` defined inside a linkage-specification block, or
(same shape, not probed) inside an `export { }` block of a module interface
**Workaround:** define the handler outside the block
**GCC:** correct (the handler is installed)

## Symptom

[`handler-in-linkage-spec.cpp`](handler-in-linkage-spec.cpp) defines the
handler inside `extern "C++" { ... }` and calls `f(-1)` against `pre(x > 0)` at
observe:

```
Clang:  <file>:16: pre(x > 0) failed      (default handler)
        handled=0
GCC:    handled=1
```

## Cause

`CodeGenModule::EmitGlobalFunctionDefinition`
(`clang/lib/CodeGen/CodeGenModule.cpp`) emits the `__handle_contract_violation`
alias only when `D->getDeclContext()->isTranslationUnit()`; for a function in
a `LinkageSpecDecl` (or `ExportDecl`) the context is that block, so no alias is
emitted and the runtime falls back to the default handler.  Both alias blocks
(C++ and D4299 C) test the same way.

Fix direction: test `getDeclContext()->getRedeclContext()->isTranslationUnit()`
in both blocks.

## Watch test

`clang/test/Contracts/OpenBugs/handler-in-linkage-spec.cpp` (XFAIL), mirrored
in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-handler-in-linkage-spec.C`.
