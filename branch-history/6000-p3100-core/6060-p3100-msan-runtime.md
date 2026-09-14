---
id: 6060-p3100-msan-runtime
subject: '[clang][contracts] route MSan reports to the contract handler'
depends: [6000-p3100-core]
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

- clang/lib/CodeGen/CodeGenModule.cpp : @emitMsanContractSemanticDescriptor
- clang/test/Contracts/Runnable/p3100-msan-report-ondemand.cpp : *
- clang/test/Contracts/Runnable/p3100-msan-route-enforce.cpp : *
- clang/test/Contracts/Runnable/p3100-msan-route-observe.cpp : *
- clang/test/Contracts/Runnable/p3100-msan-route-quick.cpp : *
- clang/test/Contracts/p3100-msan-sanitize-semantic.cpp : *
- compiler-rt/lib/msan/msan.cpp : *
