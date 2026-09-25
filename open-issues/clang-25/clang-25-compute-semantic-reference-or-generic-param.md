# CLANG-25: A `compute_semantic` facet taking `const evaluation_semantic&`, or with an explicit object parameter, asserts, and one taking `auto` is rejected

**Kind:** defect (crash, rejects-valid)
**Status:** Open -- found 2026-09-25 (review round #12, R12-6); explicit-object
shape added 2026-09-25 (review round #12, B-misc#43)
**Affects:** `-fcontracts-p3400`, a label used directly (not through
`operator|`, whose library wrapper takes the parameter by value) whose
`compute_semantic` takes its parameter by reference, is a template or
overload set, or is an explicit-object member function; `allowed_semantics`
types whose `contains` does the same
**Workaround:** take `evaluation_semantic` by value in an implicit-object,
non-template member
**GCC:** same defect -- rejected for the reference shape, an ICE for the
generic one, silently ignored for the explicit-object one

## Symptom

Every shape satisfies the library concept (the reproducers `static_assert` it).

| shape | result |
|-------|--------|
| [`compute-semantic-reference-param.cpp`](compute-semantic-reference-param.cpp) | assertion `(t.isNull() \|\| !t->isReferenceType()) && "Expressions can't have reference type"` in `Expr::setType`, from `ActOnContractAssert` |
| [`compute-semantic-generic-param.cpp`](compute-semantic-generic-param.cpp) | "invalid operands to binary expression ('unsigned char' and 'std::contracts::evaluation_semantic')", then "compute_semantic facet ... must be usable in a constant expression" |
| [`compute-semantic-explicit-object.cpp`](compute-semantic-explicit-object.cpp) (`this const xobj_t&`) | the same `Expr::setType` assertion, from `callLabelMethod` via `applyLabelFacets` |

An explicit object parameter taken by value (`this xobj_t`) does not assert:
the call fails to build, and the facet is silently ignored (the program
aborts under `enforce`).

## Cause

`callLabelMethod` (`clang/lib/Sema/SemaContract.cpp`) builds the argument as
an 8-bit `IntegerLiteral` wrapped in an `ImplicitCastExpr` (`CK_IntegralCast`)
to the member's first parameter type.  For a reference parameter that makes a
prvalue of reference type.  For a template or overload set there is no single
`FunctionDecl`, the parameter type falls back to `unsigned char`, and
deduction sees `unsigned char`.  For an explicit-object member,
`getParamDecl(0)` is the object parameter, so the cast is to `const xobj_t&`
(the assertion) or to `xobj_t` (a call that fails inside the `SFINAETrap`,
read as "no facet").  `FacetProbeArgs::build` in the same file already strips
the reference, so the probe and the call disagree.  `extractAllowedMask`
builds its `contains` argument the same way.

Fix: build a prvalue of `std::contracts::evaluation_semantic`, the type the
concept uses (a cast of the literal to the enum), and let `BuildCallExpr` do
overload resolution and any reference binding.  CLANG-31 (member templates
silently ignored) is the same cause.

## Watch test

`clang/test/Contracts/OpenBugs/compute-semantic-reference-param.cpp`,
`...-generic-param.cpp` and `...-explicit-object.cpp` (all XFAIL), mirrored in
the GCC fork.
