# CLANG-922: a static member function's contracts may name non-static members

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/static-member-contract-this.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-2; the case comes from Chuanqi Xu's `contracts_take2` branch (`cxx26-contracts-this-access.cpp`) and EricWF's efcs `contracts-review-20261009` branch (`member-contracts.cpp`)
**Stack PR:** S3 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
struct S { int x; static void s1() pre(x > 0); static void s2() pre(this->x > 0); };
```

Accepted silently.  With a definition and a call under enforce, CodeGen asserts `CXXThisValue && "no 'this' value for this function"` (`LoadCXXThis`).

## Expected

Ill-formed: there is no `this` in a static member function ([expr.prim.this]), and `x` names a non-static member.  Our GCC rejects it.
