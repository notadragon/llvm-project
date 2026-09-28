# CLANG-513: Under observe, a non-constant predicate in a manifestly constant-evaluated context is a hard error

**Kind:** defect (rejects-valid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-c-2)
**Affects:** `-fcontracts` with `observe` (also `noexcept_observe`); a
precondition, postcondition or `contract_assert` whose predicate is not a
core constant expression, reached from a constexpr variable's initializer or
the constant-initialization attempt of a namespace-scope variable
**Workaround:** none short of making the predicate constant
**GCC:** correct -- "warning: contract condition is not constant", and the
initializer stays constant

## Symptom

[`ce-observe-nonconstant-pred.cpp`](ce-observe-nonconstant-pred.cpp),
`-fcontract-evaluation-semantic=observe`, where the predicate calls a
non-constexpr `g`:

```
constexpr int y = f(1);   Clang: error: constexpr variable 'y' must be initialized by a constant expression
                                 note: non-constexpr function 'g' cannot be used in a constant expression
constexpr int z = h(1);   Clang: same (contract_assert)
int g2 = f(1);            Clang: error: initialization of constant-initialized variable failed
                                 note: initializer is constant when evaluated with 'ignore' contract evaluation semantic
```

GCC warns once per contract and accepts all three.  [basic.contract.eval]: a
predicate that is not a core constant expression in a manifestly
constant-evaluated context is a contract violation; under observe that is a
diagnostic and evaluation continues.

## Cause

`EvaluateContract` (`clang/lib/AST/ExprConstant.cpp`): when `EvaluateCond`
fails, it returns false for every semantic, so the enclosing evaluation fails
exactly as it would under enforce.

Fix direction: in a manifestly constant-evaluated context, evaluate the
predicate speculatively; on failure treat it as a violation (observe warns and
continues; a terminating semantic gives `err_constexpr_contract_failure`).

## Watch test

`clang/test/Contracts/OpenBugs/constexpr-observe-nonconstant-predicate.cpp`
(XFAIL), mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-constexpr-observe-nonconstant-predicate.C`.

## Held

A fix is written and measured, but it breaks
`clang/test/Contracts/p2900-constexpr-potential-postcondition.cpp`, whose
observe expectations encode the opposite reading; DECISIONS.md M1.
