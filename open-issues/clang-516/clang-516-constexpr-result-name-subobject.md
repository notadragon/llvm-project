# CLANG-516: In constant evaluation, an in-place result name designates the complete object, not the subobject

**Kind:** defect (rejects-valid and accepts-invalid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-c-5)
**Affects:** `-fcontracts`; a postcondition naming the result of a function
returning a class type, where the call initializes a subobject (a member or
array element) in place during constant evaluation
**Workaround:** none
**GCC:** correct on all three shapes

## Symptom

[`ce-result-name-subobject.cpp`](ce-result-name-subobject.cpp), with
`constexpr S make(const int x) post(r : r.v == x)` and
`struct Outer { int a; S s; };`:

```
constexpr Outer o{7, make(2)};           Clang: error: contract failed during execution of constexpr function
constexpr S arr[2] = {make(3), make(4)}; Clang: note: read of dereferenced one-past-the-end pointer
constexpr Outer o2{7, make7(5)};         Clang: accepted  (make7: post(r : r.v == 7); r.v reads Outer::a)
```

GCC accepts `o` and `arr` and rejects `o2` ("contract predicate is false in
constant expression").

## Cause

`LValueExprEvaluator::VisitResultNameDecl` (`clang/lib/AST/ExprConstant.cpp`)
does `Success(Frame->ResultSlot->getLValueBase())`, which throws away the
slot's designator path and offset, so `r` is the complete object being
initialized.

Fix direction: copy the whole LValue (`Result = *Frame->ResultSlot`).

## Watch test

`clang/test/Contracts/OpenBugs/constexpr-result-name-subobject.cpp` (XFAIL),
mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-constexpr-result-name-subobject.C`.
