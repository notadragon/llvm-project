# CLANG-511: Under observe, the unused-variable check's speculative evaluation reports a contract violation

**Kind:** defect (bogus diagnostic; low priority)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-b-21)
**Affects:** `-fcontract-evaluation-semantic=observe` (or any observe
contract); an unused local of a class type with a non-trivial constructor
that Clang can constant-evaluate, whose initialization calls a function with
a failing contract (here a lambda in a default member initializer)
**Workaround:** use the variable, or `-Wno-contract-violation`
**GCC:** correct (no diagnostic)

## Symptom

[`observe-warning-nsdmi-lambda.cpp`](observe-warning-nsdmi-lambda.cpp):

```
struct N { bool r = [](int x) pre(x > 5) { return true; }(1); };
int main() { N n; }

observe: warning: contract failed during execution of constexpr function [-Wcontract-violation]
```

Gone when `n` is used (`-DUSED`) and under enforce, so this is not a
manifestly constant-evaluated context; the run-time check is unaffected.

## Cause

`ShouldDiagnoseUnusedDecl` (`clang/lib/Sema/SemaDecl.cpp`) calls
`VD->evaluateValue()` to decide whether a non-trivially-constructed local is
worth an unused-variable warning.  That speculative evaluation runs the
lambda's precondition, and under observe `ExprConstant` emits the
`-Wcontract-violation` warning from it instead of just treating the
evaluation as not constant.

Fix direction: emit contract-violation diagnostics only from manifestly
constant-evaluated evaluations (or have `evaluateValue` callers that only
probe suppress them).

## Watch test

`clang/test/Contracts/OpenBugs/observe-warning-unused-var-eval.cpp` (XFAIL),
mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-observe-warning-unused-var-eval.C`.
