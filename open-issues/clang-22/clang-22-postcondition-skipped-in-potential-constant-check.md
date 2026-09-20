# CLANG-22: A postcondition is skipped by potential-constant-expression checking, a precondition is not

**Kind:** defect
**Status:** Open
**Affects:** `-fcontracts` at the `enforce` semantic; a `constexpr` function
whose postcondition predicate can never be constant-evaluated
**Workaround:** none needed -- the missing diagnostic is ill-formed-NDR, so
nothing is miscompiled; the inconsistency is the problem

## Symptom

`Expr::isPotentialConstantExpr` decides whether a `constexpr` function could
ever be called in a constant expression, and drives
"constexpr function never produces a constant expression"
(`-Winvalid-constexpr`).  A precondition takes part in that check; a
postcondition does not.

```cpp
int global = 1;
constexpr int badpre (int x) pre(global > 0)      { return x; }  // diagnosed
constexpr int badpost(int x) post(r: global > 0)  { return x; }  // silent
constexpr int badbody(int x) { return global + x; }              // diagnosed
```

Measured 2026-09-20, `-std=c++26 -fcontracts-p3850 -Winvalid-constexpr`:
`badpre` and `badbody` are diagnosed, `badpost` is not.  The two contract
predicates are the same expression in the same function.

## Cause

`EvaluatePostContracts` (`clang/lib/AST/ExprConstant.cpp`) opens with

```c++
  if (Info.checkingPotentialConstantExpression())
    return false;
```

and `EvaluatePreContracts` has no counterpart.  `isPotentialConstantExpr`
reports on collected diagnostics rather than on the evaluation's return
value, so the early `return false` is a silent skip, not a failure.

The guard is not baseless: in that mode the body ran with unknown arguments
and there is no real return value, so a postcondition that **names the
result** would bind garbage.  But it is far wider than that concern -- it
skips every postcondition, including the ones that never mention the result
name.

## The check is semantic-aware, which is what makes the pre side defensible

The precondition diagnostic fires only at `enforce`:

| default semantic | `badpre` diagnosed |
|---|---|
| `enforce` (default) | yes |
| `observe` | no |
| `ignore` | no |

That is the right shape -- under `observe` a failing predicate does not stop
the program, and under `ignore` it is never evaluated, so in neither case
does a non-constant predicate prevent the call from being a constant
expression.  So the precondition side looks correct and the postcondition
side looks like the gap, rather than the reverse.

## Likely fix shape

Narrow the guard to the case it was written for: skip only when the
postcondition needs a result value that does not exist in this mode, rather
than skipping unconditionally.  Not attempted.

## Divergence note

**GCC diagnoses none of the three contract cases** (it does not run
predicates through its potential-constant check at all), so a fix here
widens an existing divergence rather than closing one.  Which compiler is
right is not settled by the standard: the diagnostic is ill-formed-NDR, so
both are conforming.

## Provenance

**Ours, not upstream.**  Contracts are not upstream in Clang.

## How it was found

cor3ntin asked exactly this in his 2025-08-03 review of the branch we
descend from (CR-21,
[r2249842154](https://github.com/efcs/llvm-project/pull/9#discussion_r2249842154)):
"We do that for post conditions and not pre conditions. Is that intended?"
It was never answered.  Measuring it in 2026-09 gives the answer: no.
