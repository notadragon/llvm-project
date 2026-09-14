---
id: 6030-p3100-ubsan-runtime
subject: '[clang][contracts] route UBSan reports to the contract handler'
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

- clang/lib/CodeGen/CodeGenModule.cpp : @emitUbsanContractSemanticDescriptor
- compiler-rt/lib/ubsan/ubsan_diag.cpp : *
- compiler-rt/lib/ubsan/ubsan_diag.h : *
