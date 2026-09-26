# CLANG-504: `__pre` / `__post` / `__contract_assert` with contracts off fail an assertion

**Kind:** defect (assertion failure / crash on any use)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-b-8)
**Affects:** any C++11-or-later compile without `-fcontracts` (every `-std`
below c++26 by default, and `-std=c++26 -fno-contracts`) that uses the
extension spellings `__pre`, `__post` or `__contract_assert`
**Workaround:** pass `-fcontracts`
**GCC:** correct (no crash): "expected initializer before '__pre'" and
"'__contract_assert' is only available with '-fcontracts'"

## Symptom

[`extension-spelling-without-contracts.cpp`](extension-spelling-without-contracts.cpp):

```
clang++ -std=c++17 -fsyntax-only:
  ContractOptions.cpp: void clang::ContractOptions::initConfig(...) const:
  Assertion `Diags && "contract configuration initialized without a "
  "DiagnosticsEngine"' failed.
```

Same for `-std=c++11/14/20/23`, for `-std=c++26 -fno-contracts`, and for
`__contract_assert` alone (`-DASSERT_ONLY`).  The stack runs
`Sema::populateContractSemanticState` -> `precomputeDynamicTable` ->
`ContractOptions::resolveContractDynamic` -> `initConfig`.

## Cause

`Parser::getContractKeyword` (`clang/lib/Parse/ParseContracts.cpp`) accepts
`Ident___pre` / `Ident___post` without testing `getLangOpts().Contracts`
(only the plain `pre` / `post` are gated), and `__contract_assert` is a
`KEYCXX11` alias of `kw_contract_assert` in `TokenKinds.def`.  So a contract
is parsed and built, but the contract configuration (initialized from the
frontend only when contracts are enabled) was never set up with a
`DiagnosticsEngine`, and the lazy `ContractOptions::initConfig`
(`clang/lib/Basic/ContractOptions.cpp`) asserts.

Fix direction: diagnose "requires -fcontracts" in the parser for the
extension spellings (as GCC does), or initialize the contract configuration
whenever they are accepted.

## Watch test

`clang/test/Contracts/OpenBugs/extension-pre-without-contracts.cpp` and
`clang/test/Contracts/OpenBugs/extension-contract-assert-without-contracts.cpp`
(both XFAIL, checking only that there is no crash), mirrored in the GCC fork
by the expected pass
`g++.dg/contracts/cpp26/open-bug-extension-spelling-without-contracts.C`.
