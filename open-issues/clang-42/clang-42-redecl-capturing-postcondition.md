# CLANG-42: Redeclaring a function with a token-identical capturing postcondition is rejected

**Kind:** defect (rejects-valid)
**Status:** Open -- found 2026-09-25 (review round #12, F1-clang10ae#b32)
**Affects:** `-fcontracts-p3098`; any redeclaration that repeats a
postcondition whose predicate names one of its captures
**Workaround:** omit the contracts on every declaration after the first
**GCC:** accepts it

## Symptom

[`redecl-capturing-postcondition.cpp`](redecl-capturing-postcondition.cpp):

```
error: function redeclaration differs in contract specifier sequence
note: in contract specified here
note: contract previously specified with a non-equivalent condition
```

Under P3098 (D3098R3 wording, [dcl.contract.func]/5) two
function-contract-specifiers are the same if their constituent statements --
the captures and the predicate -- would satisfy the one-definition rule,
allowing for renaming of parameters and the result binding.  Token-identical
captures and predicates do.  `clang/test/Contracts/p3098-redecl.cpp` tests
only differing cases.

## Cause

`Sema::CheckEquivalentContractSequence` (`clang/lib/Sema/SemaContract.cpp`)
compares predicates with `ASTContext::hasSameExpr` before it looks at the
captures.  Each declaration has its own `PostconditionCaptureDecl`s, so the
`DeclRefExpr` to `x` in the predicate refers to a different declaration on
each side, and the profile (which maps parameters by index but a capture by
identity) differs.  Captures need the same positional treatment as
parameters: the i-th capture of one contract corresponds to the i-th capture
of the other.

## Watch test

`clang/test/Contracts/OpenBugs/redecl-capturing-postcondition.cpp` (XFAIL),
mirrored in the GCC fork as an expected pass.

## More shapes (review round #12, 2026-09-25)

Found again as fan-out finding g-a-4 (its ID, CLANG-542, was retired as a
duplicate of this one).  The same `CheckEquivalentContractSequence` /
`hasSameExpr` comparison, made before captures are mapped, also rejects: an
init-capture repeated on a redeclaration, the redeclaration following the
definition, two declarations then the definition, and a redeclaration that
renames the parameter.  All are covered by the XFAIL watch test
`clang/test/Contracts/OpenBugs/redecl-capture-after-definition.cpp`.
