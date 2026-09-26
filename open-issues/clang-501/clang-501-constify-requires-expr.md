# CLANG-501: Inside a requires-expression in a template's predicate, parameters are not constified

**Kind:** defect (wrong code: wrong value of a requires-expression)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-b-2)
**Affects:** `-fcontracts`; a requires-expression naming a parameter (or other
variable declared outside the contract) in a precondition, postcondition or
`contract_assert` of a function template or a member of a class template
**Workaround:** none
**GCC:** correct

## Symptom

[`constify-requires-expr.cpp`](constify-requires-expr.cpp), observe:

```
Clang:  constify-requires-expr.cpp:14: pre(!requires { ++x; }) failed
        free_pre
        constify-requires-expr.cpp:15: contract_assert(!requires { ++x; }) failed
        body_assert
        constify-requires-expr.cpp:17: pre(!requires { ++x; }) failed
        mem_pre
        mem_this
GCC:    free_pre / body_assert / mem_pre / mem_this, no violations
```

The `this` form (`!requires { ++m; }`) is right.  In a non-template,
`void f(int x) pre(!requires { ++x; })` is diagnosed by both compilers
("cannot assign to variable 'x' because it is considered 'const' inside of a
contract"), so only the instantiation path is wrong.

## Cause

Not isolated.  The requirement is substituted when the template is
instantiated (`TreeTransform::TransformRequiresExpr`), and the constification
decision there (`Sema::getContractConstification` /
`Sema::isUsageAcrossContract`, `clang/lib/Sema/SemaContract.cpp`) does not see
the use as inside the predicate: the `RequiresExprBodyDecl` context and the
unevaluated context the requires-expression pushes hide the contract scope
(decltype and sizeof operands are fine).

Fix direction: treat a use inside a `RequiresExprBodyDecl` nested in the
predicate as a use inside the predicate, on the instantiation path too.

## Watch test

`clang/test/Contracts/OpenBugs/constify-requires-expr.cpp` (XFAIL), mirrored
in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-constify-requires-expr.C`.
