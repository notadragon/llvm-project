# CLANG-512: Contracts on constexpr constructors and destructors are not checked in constant evaluation

**Kind:** defect (accepts-invalid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-c-1)
**Affects:** `-fcontracts`; a constexpr constructor with a precondition or
postcondition, or a constexpr destructor with a precondition, run during
constant evaluation
**Workaround:** none
**GCC:** correct -- "contract predicate is false in constant expression" for
all three shapes

## Symptom

[`ce-ctor-dtor.cpp`](ce-ctor-dtor.cpp), `-fsyntax-only`:

```
constexpr S s(-1);       // S(int x) pre(x > 0)          Clang: accepted
constexpr T t(1);        // T(int x) post(v == 99)       Clang: accepted
static_assert(fu());     // runs ~U() pre(v == 99)       Clang: accepted
```

GCC rejects each with "contract predicate is false in constant expression".
The same contracts are checked at run time by Clang; only the constant
evaluator skips them.

## Cause

`clang/lib/AST/ExprConstant.cpp`: only `HandleFunctionCall` calls
`EvaluatePreContracts`, `EvaluatePostconditionCaptures` and
`EvaluatePostContracts`.  `HandleConstructorCall` and `HandleDestructorCall`
run the mem-initializers / body / member destruction without them.

Fix direction: run the same three steps in both handlers -- preconditions
before the mem-initializers, P3098 captures and postconditions around the
body (and the destructor's around its body, before member destruction).

## Watch test

`clang/test/Contracts/OpenBugs/constexpr-ctor-contracts.cpp` and
`constexpr-dtor-contracts.cpp` (both XFAIL), mirrored in the GCC fork by the
expected pass `g++.dg/contracts/cpp26/open-bug-constexpr-cdtor-contracts.C`.
