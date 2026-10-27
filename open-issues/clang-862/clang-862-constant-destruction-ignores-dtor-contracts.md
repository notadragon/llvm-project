# CLANG-862: a variable's constant destruction ignores the destructor's contract assertions

**Status:** Open -- filed 2026-10-27 (AE7d-Clang)
**Kind:** defect (an ill-formed program is accepted; a precondition is
never evaluated)
**Upstream:** `--` (contracts are not upstream in Clang)
**Mirror:** gnu_gcc rejects the `constexpr` cases and registers the
destructor of the non-`constexpr` one (found by gnu_gcc's AE7c-GCC,
`43957f49b27`)
**Affects:** `EvaluateDestruction` / `doEvaluateDestruction` in
`clang/lib/AST/ExprConstant.cpp` (the tree evaluator; the bytecode
interpreter checks no constructor or destructor contract at all, which is
CLANG-617's)
**Workaround:** none
**Measured:** 2026-10-27, this branch's install of `32665849f736`, by hand
**Watch test:** `clang/test/Contracts/constexpr-dtor-contracts-constant-destruction.cpp`
(lands with the fix)

## Symptoms

```c++
struct DF { constexpr DF () {} constexpr ~DF () pre (false) {} };
constexpr DF f2;                       // accepted silently
template <DF x> struct X {};
X<DF{}> xv;                            // accepted silently

int g;
struct DE { constexpr ~DE () pre (g > 0) {} };
constexpr DE e2;                       // accepted silently
DE e1;                                 // no __cxa_atexit: never destroyed
void f () { static DE e; }             // the same
```

The same precondition is enforced when the destructor runs inside a
constant evaluation (`constexpr bool h () { DF d; return true; }
static_assert (h ());` is rejected, `constexpr-dtor-contracts.cpp`).

A `constexpr` variable must have constant destruction ([dcl.constexpr]),
and a contract violation in a manifestly constant-evaluated destruction
(a false predicate, or one that is not a core constant expression) makes
it ill-formed under a terminating semantic and is a warning under
`observe` ([basic.contract.eval]).  A non-`constexpr` variable whose
destruction Clang evaluates as constant is not destroyed at exit at all
(`VarDecl::needsDestruction`), so its destructor's precondition, which may
depend on run-time state (`g`), is never evaluated.

## Cause

`EvaluateDestruction` (variables, and a class-type template argument)
makes an `EvalInfo` of its own with `InConstantContext` set.  In such a
context `EvaluateContract` does not fail the evaluation on a contract
problem: it records it in `EvalInfo::ContractProblems` and leaves the
report to the `ContractProblemReport` of the evaluation's entry point
(DECISIONS.md M7-M9).  `EvaluateDestruction` has none, so the problems are
dropped and the destruction succeeds.

## Fix

`EvaluateDestruction` reports the problems it recorded: for a `constexpr`
variable and a template argument as every other constant evaluation does
(a terminating problem fails the destruction, so `err_constexpr_var_requires_const_destruction`
follows with the contract note; `observe` warns once and the destruction
stays constant).  For any other variable the destruction's constancy only
decides whether the object is destroyed at exit, so any contract problem
makes it non-constant, silently: the object is destroyed at run time and
the precondition evaluated there.  `DE e1;` is then destroyed through its
destructor's address, so D4405R0 section 2.1's rule (CLANG-861) applies to
it.
