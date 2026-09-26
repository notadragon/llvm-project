# CLANG-520: libclang (ASTUnit) hits an assertion in ContractOptions::initConfig

**Kind:** defect (assertion failure)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-c-9)
**Affects:** every ASTUnit client (c-index-test, libclang-based IDEs, clangd
preambles) parsing any contract with contracts enabled
**Workaround:** none for libclang clients
**GCC:** n/a (no libclang counterpart)

## Symptom

[`libclang-initconfig-assert.cpp`](libclang-initconfig-assert.cpp):

```
$ c-index-test -test-load-source all -std=c++26 -fcontracts libclang-initconfig-assert.cpp
c-index-test: .../clang/lib/Basic/ContractOptions.cpp:474: void clang::ContractOptions::initConfig(...) const:
  Assertion `Diags && "contract configuration initialized without a " "DiagnosticsEngine"' failed.
libclang: crash detected during parsing: {
Failure: libclang crashed
```

`clang-check -ast-dump ... -- -std=c++26 -fcontracts` (tooling, which goes
through `ExecuteAction`) is fine.  By source reading, a release build does not
assert but has a null `Diags`/`VFS`, and dereferences them once a
configuration source (`-fcontract-configuration-file=` etc.) needs reading or
reporting (not measured: only the assertions build is installed).

## Cause

`CompilerInstance::ExecuteAction` (`clang/lib/Frontend/CompilerInstance.cpp`)
is the only eager `ContractOptions::initConfig(&Diags, &VFS)` call.  ASTUnit
does not go through it, so the first `resolveContractSemantic` (from
`ContractStmt` `getSemantic` / the `ensure*Semantic` helpers) initializes the
configuration lazily with the default null arguments
(`ContractOptions::initConfig`, `clang/lib/Basic/ContractOptions.cpp`).
CLANG-413 is a cleanup on the same signature; this is its behaviour
consequence.

Fix direction: initialize at a point every frontend path reaches
(`FrontendAction::BeginSourceFile`, or Sema construction), or pass the
DiagnosticsEngine and VFS in when the LangOptions are finalized, and drop the
null defaults.

## Watch test

`clang/test/Contracts/OpenBugs/libclang-initconfig-assert.cpp` (XFAIL;
`c-index-test -test-load-source local`, FileCheck on the two FunctionDecl
cursors -- the same file with the contract removed passes).  No GCC mirror.
