# CLANG-660: a by-reference capture made from a lambda's own contract is const in its body

**Kind:** defect.  **Found:** 2026-10-09, M13-Clang, by
`Runnable/generic-lambda-own-contracts.cpp` once CLANG-597's fix committed a
generic lambda's captures at its contract predicate.

When a lambda's by-reference capture is first made from one of the lambda's
own contract assertions -- its precondition or postcondition, or a
`contract_assert` in its body before any other use -- the capture is made
const, and the lambda's body can no longer modify the entity through it:

```c++
int f() {
  int t = 3;
  auto l = [&](const int u) post(u > t) { t = 5; return u; };
  auto l2 = [&](const int u) { contract_assert(u > t); t = 5; return u; };
  return l(4) + l2(4);
}
```

Clang rejects both assignments ("cannot assign to a variable captured by
copy in a non-mutable lambda" -- the wording is wrong too); GCC accepts.  A
use inside the predicate is const by [expr.prim.id.unqual]/3 whatever the
capture is; the capture itself is const only for a lambda that lies inside
a contract predicate.  Reversing the order (`t = 5;` first, then the
`contract_assert`) is accepted, so the capture's type depends on which use
came first.

Cause: `tryCaptureVariable` (`SemaExpr.cpp`) starts its walk down the
capturing lambdas with const-qualification enabled whenever the use is
constified (`getContractConstification(Var) == CC_ApplyConst`), so the
lambda whose contract the use is in constifies its own capture.  The two
other rules in the same place already say when a capture crosses into a
predicate: the declaring scope is inside one, or a lambda the walk passed
is.

## Watch test

`clang/test/Contracts/OpenBugs/lambda-capture-constified-by-own-contract.cpp`.
