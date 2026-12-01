# CLANG-948: compiling a module file to code ignores the evaluation semantic

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/module-pcm-codegen-semantic.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-28; the case comes from EricWF's efcs `contracts-review-20261009` branch (`Modules/contracts-evaluation-semantic-pcm.cppm`)
**Stack PR:** S4 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
// M.cppm: export module M; export int f(int x) pre(x > 0) { return x; }
// -fcontract-evaluation-semantic=ignore M.cppm -emit-module-interface -o M.pcm
// -fcontract-evaluation-semantic=ignore M.pcm -emit-llvm
```

The module's functions are compiled with enforce (`__cxa_contract_violation_pre_enforce_pf`), whatever semantic either phase was given (ignore/observe/enforce measured for the second phase).

## Expected

The semantic of the command compiling the module file applies (the semantic is a property of the translation unit that evaluates the assertion, not of the module file).
