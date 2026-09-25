# CLANG-53: ODRHash ignores contracts

**Kind:** defect (missing diagnostic)
**Status:** Open -- found 2026-09-25 (review round #12, F1-clang10ae#e40)
**Affects:** Clang header modules and C++20 modules: definitions that differ
only in their contracts merge silently
**Workaround:** none
**GCC:** no counterpart

## Symptom

[`odr-hash-ignores-contracts/`](odr-hash-ignores-contracts/): modules `A` and
`B` both define `inline int f(int x)`, with `pre(x > 0)` and `pre(x > 1)`
respectively, and an `inline int g` whose bodies differ.  Importing both
diagnoses only `g`:

```
b.h:2:12: error: 'g' has different definitions in different modules; definition in module 'B' first difference is function body
```

`f` merges without a word, and which contract survives is unspecified.

## Cause

`clang/lib/AST/ODRHash.cpp` has no handling of ContractSpecifierDecl,
ContractStmt or ResultNameDecl (`grep Contract\|ResultName` = 0 hits), so
`ODRHash::AddFunctionDecl` produces the same hash whatever the contracts are.

## Watch test

`clang/test/Contracts/OpenBugs/odr-hash-ignores-contracts.cpp` (XFAIL; `g` is
the in-test control).  No GCC mirror.
