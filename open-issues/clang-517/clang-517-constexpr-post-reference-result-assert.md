# CLANG-517: A postcondition on a reference-returning function fails an assertion in constant evaluation

**Kind:** defect (assertion failure)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-c-6)
**Affects:** `-fcontracts`; a postcondition with a result name on a constexpr
function returning a reference (or `decltype(auto)` deducing one), evaluated
in a constant expression
**Workaround:** none (drop the result name, or the constexpr use)
**GCC:** correct -- accepts the valid calls, "contract predicate is false in
constant expression" for the violated one

## Symptom

[`ce-post-reference-result.cpp`](ce-post-reference-result.cpp):
`constexpr const int &pick(const int &a) post(r : r > 0)`, then
`constexpr int v = pick(g);` on the assertions build:

```
clang: .../clang/lib/AST/ExprConstant.cpp:7339: bool EvaluatePostContracts(...):
  Assertion `RND->getType().isTriviallyCopyableType(Info.Ctx)' failed.
```

`constexpr decltype(auto) pick2() post(r : r > 0) { return (gx); }` fails the
same way.

## Cause

`EvaluatePostContracts` (`clang/lib/AST/ExprConstant.cpp`), the
`NeedsResultSlot` path: it assumes a prvalue result of scalar or trivially
copyable type and copies `ResultValue` into a temporary, but for a glvalue
call `ResultValue` is an LValue and the result name's type is a reference.

Fix direction: for a reference result type, bind the result name to the
returned lvalue (resolve the ResultNameDecl to `ResultValue`'s LValue) instead
of materializing a copy.

## Watch test

`clang/test/Contracts/OpenBugs/constexpr-post-reference-result.cpp` (XFAIL),
mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-constexpr-post-reference-result.C`.
