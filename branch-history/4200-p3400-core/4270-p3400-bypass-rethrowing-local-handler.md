---
id: 4270-p3400-bypass-rethrowing-local-handler
subject: '[clang][contracts] bypass the checkpoint for an always-rethrowing local handler'
depends: [4200-p3400-core]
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

- clang/include/clang/Options/Options.td : @contract_bypass_rethro*
- clang/lib/CodeGen/CGContracts.cpp : @namespace, @AValKind, @AVal, @avUnknown, @RethrowOutcome, @RethrowMaxDepth, @assertionKindValue, @RethrowAnalysis, /AVal eval\(const Expr \*E\)/, @accessorValue, @callOutcome, @eval, @walkStmt, @contractLocalHandlerAlwaysRethrows
- clang/test/Contracts/Runnable/p3400-bypass-rethrowing-local-handler-1.cpp : *
- clang/test/Contracts/Runnable/p3400-bypass-rethrowing-local-handler-2.cpp : *
- clang/test/Contracts/Runnable/p3400-bypass-rethrowing-local-handler-3.cpp : *
- clang/test/Contracts/p3400-bypass-rethrowing-local-handler-codegen.cpp : *
- clang/test/Contracts/p3400-bypass-rethrowing-local-handler-disable-codegen.cpp : *
- clang/test/Contracts/p3400-bypass-rethrowing-local-handler-negative-codegen.cpp : *
- clang/test/Contracts/p3400-bypass-rethrowing-local-handler-noexcept-codegen.cpp : *
- clang/test/Contracts/p3400-bypass-rethrowing-local-handler-semantics-codegen.cpp : *
