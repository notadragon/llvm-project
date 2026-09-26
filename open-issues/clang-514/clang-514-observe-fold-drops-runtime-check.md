# CLANG-514: Observe violations are folded outside constant evaluation, so run-time checks disappear

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-c-3)
**Affects:** `-fcontracts` with `observe` (and `noexcept_observe`); a violated
contract in a constexpr function called from an initializer that CodeGen
tries to emit as a constant (aggregate / array initializers), and every
speculative fold in Sema
**Workaround:** none
**GCC:** correct -- checks each call at run time (`violations=3`)

## Symptom

[`ce-observe-fold-drops-runtime-check.cpp`](ce-observe-fold-drops-runtime-check.cpp),
`-fcontract-evaluation-semantic=observe`, in `main`:
`P p = {f(-1), 2}; int arr[2] = {f(-2), 3};` with
`constexpr int f(int x) pre(x > 0)`:

```
Clang -O0 / -O2:  7 x "warning: contract failed during execution of constexpr function" at compile time
                  violations=1 (expect 3)
GCC:              violations=3 (expect 3)
```

Only the call that could not be folded (it reads a global) reaches the
handler.  Speculative folding in Sema (`int x = f(-1);`, `if (f(-1))`,
`char c = f(-1000);`) also produces compile-time warnings for calls that only
run at run time.

## Cause

`EvaluateContract` (`clang/lib/AST/ExprConstant.cpp`): for `Observe` /
`NoexceptObserve` it emits the diagnostic directly (`Info.report`) and returns
true in every `EvaluationMode`, so a ConstantFold evaluation succeeds and
CodeGen's `ConstantEmitter` uses the folded value.

Fix direction: warn and continue only in a manifestly constant-evaluated
context (`Info.InConstantContext`); otherwise fail the evaluation without a
diagnostic, so the check is emitted.

## Watch test

`clang/test/Contracts/OpenBugs/constexpr-observe-fold-drops-runtime-check.cpp`
(XFAIL, -O0 and -O2), mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-constexpr-observe-fold-drops-runtime-check.C`.
