# CLANG-25: A `compute_semantic` facet taking `const evaluation_semantic&` asserts, and one taking `auto` is rejected

**Kind:** defect (crash, rejects-valid)
**Status:** Open -- found 2026-09-25 (review round #12, R12-6)
**Affects:** `-fcontracts-p3400`, a label used directly (not through
`operator|`, whose library wrapper takes the parameter by value) whose
`compute_semantic` takes its parameter by reference or is a template or
overload set; `allowed_semantics` types whose `contains` does the same
**Workaround:** take `evaluation_semantic` by value
**GCC:** same defect -- rejected for the reference shape, an ICE for the
generic one

## Symptom

Both shapes satisfy the library concept (the reproducers `static_assert` it).

| shape | result |
|-------|--------|
| [`compute-semantic-reference-param.cpp`](compute-semantic-reference-param.cpp) | assertion `(t.isNull() \|\| !t->isReferenceType()) && "Expressions can't have reference type"` in `Expr::setType`, from `ActOnContractAssert` |
| [`compute-semantic-generic-param.cpp`](compute-semantic-generic-param.cpp) | "invalid operands to binary expression ('unsigned char' and 'std::contracts::evaluation_semantic')", then "compute_semantic facet ... must be usable in a constant expression" |

## Cause

`callLabelMethod` (`clang/lib/Sema/SemaContract.cpp`) builds the argument as
an 8-bit `IntegerLiteral` wrapped in an `ImplicitCastExpr` (`CK_IntegralCast`)
to the member's first parameter type.  For a reference parameter that makes a
prvalue of reference type.  For a template or overload set there is no single
`FunctionDecl`, the parameter type falls back to `unsigned char`, and
deduction sees `unsigned char`.  `FacetProbeArgs::build` in the same file
already strips the reference, so the probe and the call disagree.
`extractAllowedMask` builds its `contains` argument the same way.

Fix: build a prvalue of `std::contracts::evaluation_semantic`, the type the
concept uses (a cast of the literal to the enum), and let `BuildCallExpr` do
overload resolution and any reference binding.

## Watch test

`clang/test/Contracts/OpenBugs/compute-semantic-reference-param.cpp` and
`...-generic-param.cpp` (both XFAIL), mirrored in the GCC fork.
