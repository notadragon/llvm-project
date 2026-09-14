---
id: 6050-p3100-tsan-runtime
subject: '[clang][contracts] route TSan reports to the contract handler'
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

- clang/lib/CodeGen/CodeGenModule.cpp : @emitTsanContractSemanticDescriptor
- clang/test/Contracts/Runnable/p3100-tsan-report-ondemand.cpp : *
- clang/test/Contracts/Runnable/p3100-tsan-route-enforce.cpp : *
- clang/test/Contracts/Runnable/p3100-tsan-route-observe.cpp : *
- clang/test/Contracts/Runnable/p3100-tsan-route-quick.cpp : *
- clang/test/Contracts/p3100-tsan-sanitize-semantic.cpp : *
- compiler-rt/lib/tsan/rtl/tsan_rtl_report.cpp : *
