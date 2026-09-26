# CLANG-602: A capturing lambda in the contract of a qualified out-of-line declarator crashes

**Kind:** defect (crash on ill-formed code, no diagnostic required)
**Status:** Open -- found 2026-09-26
**Affects:** a lambda that captures a parameter, in the contract of a
declarator whose name is qualified (`S<T>::f`, `A::g`, `B::h`, `N::h`):
out-of-line member definitions, template or not, and namespace members
defined outside their namespace.  An unqualified redeclaration (`fa`, `fb`)
does not crash; it is rejected, which [dcl.contract.func] allows (the
repeated lambda-expressions are not the same within one translation unit,
no diagnostic required)
**Workaround:** omit the contract on the out-of-line definition (a
redeclaration need not repeat it)
**GCC:** rejects every shape ("mismatched contract condition in
declaration"), as it may; stock Clang has no contracts

## Symptom

[`redecl-contract-lambda-capture-crash.cpp`](redecl-contract-lambda-capture-crash.cpp):

```
struct B { void h(int x) pre([&] { return x > 0; }()); };
void B::h(int x) pre([&] { return x > 0; }()) {}

Assertion `idx < size()' failed (SmallVector<FunctionScopeInfo *>::operator[])
  Sema::tryCaptureVariable <- getCapturedDeclRefType <- BuildDeclarationNameExpr
  <- ... ParseLambdaExpression <- ParseFunctionContractSpecifierImpl
  <- ParseContractSpecifierSequenceWithScope <- ParseDeclGroup
```

The crash is on the reference to `x` inside the lambda, while the
out-of-line declarator's contract is parsed; the first declaration is
irrelevant (`struct B { void h(int x); };` crashes the same way).

## Cause

Not confirmed in a debugger.  `Sema::tryCaptureVariable`
(`clang/lib/Sema/SemaExpr.cpp`) walks from the lambda outward, one
`FunctionScopes` entry per capturing context, until it reaches the
variable's DeclContext.  A declarator's contract is parsed before the
parameters are reparented onto the function; the contract carve-out (the
comment above the `isa<ParmVarDecl>(Var) && !VarDC->isFunctionOrMethod()`
early return) relies on the walk ending on "the enclosing context the
parameter does belong to".  For a qualified declarator the parser has
entered the named scope (`B`, `N`), so the lambda's parent context is that
scope and not the parameter's, the walk never meets `VarDC`, and
`FunctionScopesIndex` runs below zero.

Fix direction: for a parameter of the declarator being parsed, stop the
walk at the outermost capturing scope (the contract scope) instead of
matching on DeclContext -- e.g. compare against the declarator's parameter
list, or reparent the parameters before the contract is parsed.

## Watch test

`clang/test/Contracts/OpenBugs/redecl-contract-lambda-template.cpp`
(XFAIL; expects the usual "differs in contract specifier sequence" rejection).
No GCC mirror: GCC rejects these shapes, as it may.
