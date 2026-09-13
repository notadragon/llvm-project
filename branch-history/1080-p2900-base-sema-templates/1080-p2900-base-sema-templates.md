---
id: 1080-p2900-base-sema-templates
subject: '[clang][contracts] instantiate contracts in templates and lambdas'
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
- clang/lib/Sema/SemaTemplateInstantiate.cpp : *
- clang/lib/Sema/SemaTemplateInstantiateDecl.cpp : *
- clang/lib/Sema/TreeTransform.h : #0, #1, #2:0, #2:2, #3, #4, #5, #6, #7, #8, #9
- clang/test/Contracts/Sema/contract-unexpanded-pack.cpp : *
- clang/test/Contracts/Sema/deducing-this-postcondition-param-dependent.cpp : *
- clang/test/Contracts/Sema/postcondition-pack-const.cpp : *
- clang/test/Contracts/Sema/postcondition-pack-empty.cpp : *
- clang/test/Contracts/Sema/postcondition-redecl-dependent-param.cpp : *
- clang/test/Contracts/constify-template-params.cpp : *
- clang/test/Contracts/contract-dependent-predicate-temporary-ast.cpp : *
- clang/test/Contracts/contract-instantiate-on-use.cpp : *
- clang/test/Contracts/lambda-in-generic-lambda-smoke.cpp : *
- clang/test/Contracts/lambda-templ.cpp : *
- clang/test/Contracts/sfinae-test.cpp : *
- clang/test/Contracts/template-contract-diagnostics.cpp : *
- clang/test/Contracts/variadic-contracts.cpp : *
