---
id: 6040-p3100-asan-runtime
subject: '[clang][contracts] route ASan reports to the contract handler'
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

- clang/lib/CodeGen/CodeGenModule.cpp : #0, @emitAsanContractSemanticDescriptor
- clang/lib/CodeGen/CodeGenModule.h : #3
- clang/test/Contracts/Runnable/p3100-asan-guardrail-optout.cpp : *
- clang/test/Contracts/Runnable/p3100-asan-guardrail-report-callback-quick.cpp : *
- clang/test/Contracts/Runnable/p3100-asan-guardrail-report-callback.cpp : *
- clang/test/Contracts/Runnable/p3100-asan-report-default.cpp : *
- clang/test/Contracts/Runnable/p3100-asan-report-lazy.cpp : *
- clang/test/Contracts/Runnable/p3100-asan-report-ondemand.cpp : *
- clang/test/Contracts/Runnable/p3100-asan-route-assume.cpp : *
- clang/test/Contracts/Runnable/p3100-asan-route-enforce.cpp : *
- clang/test/Contracts/Runnable/p3100-asan-route-observe-multi.cpp : *
- clang/test/Contracts/Runnable/p3100-asan-route-observe-repeat.cpp : *
- clang/test/Contracts/Runnable/p3100-asan-route-observe.cpp : *
- clang/test/Contracts/Runnable/p3100-asan-route-quick.cpp : *
- clang/test/Contracts/p3100-asan-descriptor.cpp : *
- compiler-rt/lib/asan/asan_report.cpp : *
