# CLANG-972: an importer merges a contract lambda with the body lambda of a separate definition

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-04, `contracts-p3850-working` with M6b's closure
numbering fix (the Space build)
**Watch test:** `clang/test/Contracts/OpenBugs/module-contract-lambda-separate-definition.cpp`
**Found by:** M6b (porting EricWF's `Modules/contracts-lambda-redeclaration.cppm`)
**Band:** `1062-p2900-base-serialization`

## Symptom

```
export module M;
export inline int g(int x) pre([](int v) { return v > 0; }(x));
inline int g(int x) { auto l = [](int v) { return v + 1; }; return l(x); }
```

The interface itself compiles, and M6b gives the two closure types
different mangling numbers.  An importer that uses `g` reports
"'(lambda at M.cppm:2:32)' has different definitions in different modules;
first difference is definition in module 'M' found method 'operator()' with
body".

The same happens to an inline function defined with its contracts in a
header that is included both in a module's global module fragment and in
the importing translation unit (`hf` in the watch test).

## Expected

Accepted, with `g` emitted calling the precondition's closure
(`_ZZW1M1giENKUliE_clEi`) and its body's (`_ZZW1M1giENKUliE0_clEi`).

## Cause (not yet confirmed)

Neither lambda has a lambda context declaration, so the reader merges them
as anonymous declarations of their declaration context: each is the first
anonymous declaration of a different declaration of `g` (the contract
lambda's of the first declaration, the body's of the definition), and the
reader keys anonymous declarations on the canonical context and the number,
so the two collide.  Only contracts put numbered closure types into two
declarations of one function.
