# CLANG-22: A postcondition is skipped by potential-constant-expression checking, a precondition is not

**Kind:** defect
**Status:** Open -- **narrowed 2026-09-20**, see "What was fixed" below
**Affects:** `-Winvalid-constexpr` with `-fcontracts` at any semantic other
than `ignore`; a `constexpr` function whose postcondition predicate can never
be constant-evaluated **and whose body cannot be evaluated with unknown
arguments**
**Workaround:** none needed -- the diagnostic is an opt-in lint with no rule
behind it since P2448; the inconsistency with `pre` is the problem

## Symptom

`Expr::isPotentialConstantExpr` decides whether a `constexpr` function could
ever be called in a constant expression, and drives
"constexpr function never produces a constant expression"
(`-Winvalid-constexpr`).  A precondition takes part in that check; a
postcondition did not.

**This is an opt-in lint, not a conformance gate.** The diagnostic is an
`ExtWarn` in group `invalid-constexpr` marked `DefaultError`, and P2448
removed the ill-formed-NDR rule in C++23, so `Sema` skips the whole
`isPotentialConstantExpr` computation at C++23 and later unless
`-Winvalid-constexpr` is passed.  At C++26 -- the only dialect where
contracts are a standard feature -- nothing here is visible by default.  It
is on by default at C++17 and C++20, where contracts are an extension.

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

## The check is semantic-aware, which is what makes the pre side right

`-fcontract-evaluation-semantic=<s>`, measured:

| semantic | `bad_pre` diagnosed |
|---|---|
| `enforce` | yes |
| `observe` | yes |
| `ignore` | no |

The split is at `ignore`, and that is correct.  What matters is whether the
predicate is **evaluated**, not whether a failure stops the program: a
predicate that cannot be constant-evaluated makes the call non-constant
under `observe` exactly as under `enforce`, because it has to be evaluated
either way to decide whether to report.  Only `ignore` does not evaluate it.

So the precondition side is right and the postcondition side was the gap.

## What was fixed, 2026-09-20

`EvaluatePostContracts` returned false for the whole sequence in this mode.
It now skips only the postconditions that bind the result name -- for those
there genuinely is no return value to bind -- and evaluates the rest.

## What is still open, and why the row stays

**A postcondition is only reached when the body evaluates.**
`isPotentialConstantExpr` calls the function with no arguments, so a body
that reads a parameter fails first, and `HandleFunctionCall` runs the
postconditions only on `ESR_Succeeded` / `ESR_Returned`.  A precondition is
evaluated *before* the body and so is always reached.

Measured on the fixed compiler:

| | diagnosed |
|---|---|
| `constexpr int f()      post(global > 0) { return 1; }` | **yes** (the fix) |
| `constexpr int f(int x) post(global > 0) { return x; }` | **no** (residue) |
| `constexpr int f(int x) pre (global > 0) { return x; }` | yes (always was) |

Closing the residue means checking the predicates outside the call flow --
for instance running them through their own potential-constant check in
`CheckConstexprFunctionDefinition` rather than through `HandleFunctionCall`.
That is a design change, not a local patch, and given the diagnostic is an
opt-in lint it has not been attempted.

Pinned by `clang/test/Contracts/p2900-constexpr-potential-postcondition.cpp`,
which asserts both the fixed case and the residue.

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

**Two measurement errors were made while first writing this row, both worth
remembering.**  The first table of semantics here was produced with
`-fcontract-default-evaluation-semantic=`, which **does not exist**; the
driver rejected the argument, nothing compiled, and the empty output was
read as "not diagnosed".  Check that a probe compiled before believing a
negative result.  The second was concluding the fix worked from the code
change alone -- the first test written against it failed, and that failure
is what exposed the body-must-evaluate residue above.
