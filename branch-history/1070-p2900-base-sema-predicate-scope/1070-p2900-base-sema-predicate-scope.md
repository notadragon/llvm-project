---
id: 1070-p2900-base-sema-predicate-scope
subject: '[clang][contracts] predicate scope: constification, odr-use and result names'
depends: []
regenerates: []
fixes: []
---

## Rationale

WRITE ME.  Why this commit exists as a unit, and what a reviewer should be
looking at.  Becomes the commit message body.

## Compile gap

WRITE ME.  The forward references this commit would need stubbed, and any
semantic trap that identifiers cannot show.

## Contents
- clang/include/clang/AST/LambdaCapture.h : *
- clang/include/clang/Sema/Scope.h : *
- clang/include/clang/Sema/ScopeInfo.h : *
- clang/include/clang/Sema/Sema.h : #4, #5, #6, #7, #8, #9
- clang/lib/Sema/Scope.cpp : *
- clang/lib/Sema/SemaCoroutine.cpp : *
- clang/lib/Sema/SemaExpr.cpp : *
- clang/lib/Sema/SemaExprCXX.cpp : *
- clang/lib/Sema/SemaLambda.cpp : *
- clang/lib/Sema/SemaLookup.cpp : *
- clang/test/Contracts/Sema/contract-predicate-constify-in-lambda.cpp : *
- clang/test/Contracts/Sema/contract-predicate-constify-storage.cpp : *
- clang/test/Contracts/Sema/deducing-this-no-this-in-predicate.cpp : *
- clang/test/Contracts/Sema/deducing-this-postcondition-param.cpp : *
- clang/test/Contracts/Sema/expr.prim.closure.cpp : *
- clang/test/Contracts/Sema/postcondition-discarded-operand-dependent.cpp : *
- clang/test/Contracts/Sema/postcondition-lambda-param.cpp : *
- clang/test/Contracts/Sema/postcondition-unevaluated-operand.cpp : *
- clang/test/Contracts/Sema/pr126897.cpp : *
- clang/test/Contracts/constification.cpp : *
- clang/test/Contracts/contract-capture-note-location.cpp : *
- clang/test/Contracts/contract-lambda-capture-constify.cpp : *
- clang/test/Contracts/coroutine-compat.cpp : *
- clang/test/Contracts/coroutine-postcondition-param.cpp : *
- clang/test/Contracts/lambda-capture-constify-generic-function.cpp : *
- clang/test/Contracts/lambda-capture-in-contract-error.cpp : *
- clang/test/Contracts/lambda-capture-scope-diagnostics.cpp : *
- clang/test/Contracts/lambda-contract-diagnostics.cpp : *
- clang/test/Contracts/nested-lambda-contract-capture-depth.cpp : *
- clang/test/Contracts/postcondition-param-and-capture-diagnostics.cpp : *
- clang/test/Contracts/postcondition-param-lambda.cpp : *
- clang/test/Contracts/result-name-shadows-template-param.cpp : *
- clang/test/Contracts/scope-rules.cpp : *
- clang/test/Contracts/unused-param-in-contract.cpp : *
