# CLANG-935: a statement-expression local captured by reference in a predicate is const-ified

**Status:** open
**Kind:** deferred (by the user 2026-12-01, notadragon_wg21 DECISIONS.md E234)
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/stmt-expr-local-ref-capture-contract.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-15; the case comes from EricWF's efcs `contracts-review-20261009` branch (`constification-lambdas.cpp`:221)
**Stack PR:** S3 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
void f() { contract_assert(({ int z = 0; [&] { ++z; return true; }(); })); }
```

"cannot assign to a variable captured by copy in a non-mutable lambda".

## Expected

Valid: `z` is a local of the statement expression inside the predicate, not an outer entity, so it is not const-ified.  GNU statement expressions are low priority; the user deferred this on 2026-12-01 (E234) rather than fix it in S3.
