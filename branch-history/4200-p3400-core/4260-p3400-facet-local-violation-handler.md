---
id: 4260-p3400-facet-local-violation-handler
subject: '[clang][contracts] the local_violation_label facet and its trampoline'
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

- clang/lib/CodeGen/CGContracts.cpp : @LabelMethod, @findDirectMethod, @CXXMethodDecl, @adjustToBase, /^getOrCreateLocalHandlerTrampoline\(/
- clang/test/Contracts/Runnable/p3400-combine-local-handler.cpp : *
- clang/test/Contracts/Runnable/p3400-facet-local-chain.cpp : *
- clang/test/Contracts/Runnable/p3400-facet-local-exception.cpp : *
- clang/test/Contracts/Runnable/p3400-local-handler-exception-path.cpp : *
- clang/test/Contracts/Runnable/p3400-local-handler-static.cpp : *
- clang/test/Contracts/Runnable/p3400-local-handler.cpp : *
- clang/test/Contracts/p3400-facet-local-handler.cpp : *
- clang/test/Contracts/p3400-local-handler-exception-path-codegen.cpp : *
