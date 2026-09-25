# CLANG-40: An init-capture pack `post [...c = t]` cannot be expanded in the predicate

**Kind:** defect (rejects-valid)
**Status:** Open -- found 2026-09-25 (review round #12, B-misc#57)
**Affects:** `-fcontracts-p3098`; an init-capture pack (`[...c = expr]`) used
as a pack in the predicate
**Workaround:** capture the parameter pack directly (`post [t...]`), which
works
**GCC:** accepts and runs all three

## Symptom

[`init-capture-pack-in-predicate.cpp`](init-capture-pack-in-predicate.cpp):

```
error: pack expansion does not contain any unexpanded parameter packs    (sum(c...))
error: pack expansion does not contain any unexpanded parameter packs    ((c > 0) && ...)
error: 'c' does not refer to the name of a parameter pack                (sizeof...(c))
```

The capture itself is accepted: `Sema::ActOnPostconditionCapture` checks that
the initializer contains an unexpanded pack.  Only its uses fail.
`clang/test/Contracts/Runnable/p3098-pack-run.cpp` covers `[args...]` but not
this form; GCC's `p3098-pack-run.C` does.

## Cause

`Sema::ActOnPostconditionCapture` (`clang/lib/Sema/SemaContract.cpp`), in the
init-capture path, gives the `PostconditionCaptureDecl` the initializer's type
and records `setIsPackExpansion(true)`, but never makes the variable a pack:
its type is not wrapped in a `PackExpansionType` (compare
`Sema::createLambdaInitCaptureVarDecl` / `buildLambdaInitCaptureInitialization`
for lambdas).  So `VarDecl::isParameterPack()` is false, a `DeclRefExpr` to
`c` carries no unexpanded pack, and every expansion of it is rejected.
Instantiation (`SemaTemplateInstantiateDecl.cpp`) must then expand the capture
into one variable per element, as it does for a lambda init-capture pack.

## Watch test

`clang/test/Contracts/OpenBugs/init-capture-pack-in-predicate.cpp` (XFAIL,
run test), mirrored in the GCC fork as an expected pass.
