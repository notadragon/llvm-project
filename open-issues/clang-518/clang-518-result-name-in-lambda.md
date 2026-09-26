# CLANG-518: A result name used from a lambda is rejected in constant evaluation, and cannot be captured explicitly

**Kind:** defect (rejects-valid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-c-7)
**Affects:** `-fcontracts`; a lambda in a postcondition that names the result
binding -- by implicit capture during constant evaluation, or by explicit
capture anywhere
**Workaround:** use implicit capture, and only outside constant evaluation
**GCC:** correct -- accepts both, and evaluates them in constant expressions

## Symptom

[`ce-result-name-in-lambda.cpp`](ce-result-name-in-lambda.cpp):

```
constexpr int fl(const int x) post(r : [&]{ return r == x; }())
static_assert(fl(4) == 4);
  Clang: error: static assertion expression is not an integral constant expression
         note: subexpression not valid in a constant expression
constexpr int fc(const int x) post(r : [r]{ return r > 0; }())
  Clang: error: 'r' in capture list does not name a variable
```

At run time the implicit form works (a violated one reports
`post(...) failed`).  A result binding is a local entity ([basic.pre]), so a
simple-capture may name it.

## Cause

Two independent causes:

- `LValueExprEvaluator::VisitResultNameDecl`
  (`clang/lib/AST/ExprConstant.cpp`) builds its LValueBase against
  `Info.CurrentCall`, which inside the lambda is the lambda's call frame, not
  the frame of the function that owns the result name (and its
  `ResultSlot`).  Fix direction: walk `Caller` to the frame whose callee owns
  the ResultNameDecl's ContractSpecifierDecl.
- The lambda capture-list lookup in Sema accepts only `VarDecl`s.  Fix
  direction: let a simple-capture name a ResultNameDecl.

## Watch test

`clang/test/Contracts/OpenBugs/constexpr-result-name-in-lambda.cpp` and
`result-name-explicit-capture.cpp` (both XFAIL), mirrored in the GCC fork by
the expected pass `g++.dg/contracts/cpp26/open-bug-result-name-in-lambda.C`.
