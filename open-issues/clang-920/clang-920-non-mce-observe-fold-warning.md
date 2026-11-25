# CLANG-920: under observe, a code-generation fold reports a contract violation in a call that is not manifestly constant-evaluated

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; the reporting is
ours)
**Measured:** 2026-11-25, this branch at `51ba189de792` (the install, built
from `8408bf6fe1fb`, whose compiler sources are the same; release build with
assertions), locally and in the Space
**Watch test:** `clang/test/Contracts/OpenBugs/non-mce-observe-fold-warning.cpp`
**Found by:** M3-Clang (mirroring gnu_gcc's GCC-1012 shapes)

## Symptom

```c++
constexpr int f(int x) pre(x > 0) { return x; }
constexpr int h() { return f(0); }

int r1() { return f(0); }         // warning
int r2() { return f(0) + 1; }     // warning
int r3() { int b = h(); return b; } // warning
int r4() { return h(); }          // warning, twice
int g1() { int x = f(0); return x; } // silent
```

`clang++ -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -S
-emit-llvm`: `warning: contract failed during execution of constexpr function
[-Wcontract-violation]` at `f`'s predicate, once for each of `r1`, `r2`, `r3`
and twice for `r4`, with no note naming the call; -O0 and -O2 alike.
Silent: `-fsyntax-only`; enforce, quick_enforce and ignore; `int x = f(0);`
and `int b = f(0) + 1;` in a function; `if (f(0))`.  The calls are still
checked at run time (a counting handler sees each violation once).  The
bytecode interpreter (`-fexperimental-new-constant-interpreter`) warns
for the same forms (its contract reporting is CLANG-617, deferred).

## Expected

No diagnostic.  None of these calls is manifestly constant-evaluated, so
[basic.contract.eval] gives a violation no compile-time effect; the
predicate is evaluated at run time.  The same calls under enforce are
(correctly) silent.

## Cause

`doEvaluateAsRValue` (`clang/lib/AST/ExprConstant.cpp`, behind
`Expr::EvaluateAsRValue` and `EvaluateAsInt`) wraps every evaluation in a
`ContractProblemReport`, whose `finish` reports the recorded contract
problems of any evaluation that completed, whether or not `InConstantContext`
is set.  Under a terminating semantic a recorded problem fails the
evaluation, so nothing is reported; under observe the evaluation completes
and the problem is reported as a warning.  Code generation folds these
expressions with such a non-constant-context evaluation (the exact caller
for each form was not pinned); Sema does not, which is why `-fsyntax-only`
is silent.

## Fix scope

Report only from evaluations that are manifestly constant-evaluated (or
otherwise decide a compile-time property the program depends on); a
completed fold with a recorded problem in a non-constant context should
either discard the problems silently or count as non-constant, so that the
run-time call (and its check) stays.  Check the other `ContractProblemReport`
users with `InConstantContext` false the same way.  On fixing: the watch test
XPASSes; move its shapes into `clang/test/Contracts/non-mce-false-precondition.cpp`
and drop the CLANG-920 notes there and in
`Runnable/non-mce-false-precondition-run.cpp`.
