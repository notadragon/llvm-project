# CLANG-506: A result binding named in a lambda in a postcondition is not captured (wrong code)

**Kind:** defect (wrong code; also rejects valid and accepts invalid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-b-10)
**Affects:** `-fcontracts`; a postcondition whose predicate contains a lambda
that names the result binding, implicitly (`[&]`, `[=]`) or explicitly
(`[r]`)
**Workaround:** do not name the result binding inside a lambda
**GCC:** correct at run time and in constant evaluation, and rejects `++r`
through `[&]`; it wrongly rejects `[r]() mutable { return ++r; }` (the
closure member is not const)

## Symptom

[`result-binding-in-lambda.cpp`](result-binding-in-lambda.cpp), observe:

```
Clang:  result-binding-in-lambda.cpp:19: post(r: [&]{ return r; }() == 5) failed
        result-binding-in-lambda.cpp:20: post(r: [=]{ return r; }() == 5) failed
        result-binding-in-lambda.cpp:21: post(r: [&]{ return r; }() == 6) failed
        5 5 5
GCC:    only the f3 violation
```

With `-DBAD`, Clang:

- `[r]{ return r; }` and `[r]() mutable { return ++r; }`: "error: 'r' in
  capture list does not name a variable";
- `[&]{ return ++r; }` is accepted although `r` is const in the predicate;
- in a `static_assert`, the postcondition of a constexpr function is "not an
  integral constant expression", the note printing the lambda as
  `[&] {}` -- no captures.

## Cause

A `ResultNameDecl` is never treated as a capturable local entity:

- `clang/lib/Sema/SemaExpr.cpp`: `tryCaptureVariable` /
  `MarkDeclRefReferenced` and the `Decl::ResultName` case of
  `BuildDeclarationNameExpr` build a plain reference to the result name from
  inside the lambda, with no capture, so the closure's call operator reads an
  unrelated frame slot;
- `clang/lib/Sema/SemaLambda.cpp`: the explicit-capture handling in
  `ActOnLambdaExpressionAfterIntroducer` issues
  `err_capture_does_not_name_variable` for anything that is not a `VarDecl`.

Fix direction: make `ResultNameDecl` capturable like a local variable
(implicit and explicit captures), with the contract constification applied
to by-reference captures.

## Watch test

`clang/test/Contracts/OpenBugs/result-binding-lambda-capture.cpp` (run and
constant evaluation), `result-binding-lambda-explicit-capture.cpp` and
`result-binding-lambda-ref-constify.cpp` (all XFAIL), mirrored in the GCC fork
by the expected passes `g++.dg/contracts/cpp26/open-bug-result-binding-lambda-capture.C`
and `open-bug-result-binding-lambda-ref-constify.C`.
