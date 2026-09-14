---
id: 6110-p3100-check-null-and-alignment
subject: '[clang][contracts] implicit checks: null dereference and misalignment'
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

- clang/lib/CodeGen/CGContracts.cpp : @EmitImplicitNullDerefGuard, @EmitImplicitMisalignedGuard
- clang/lib/CodeGen/CGExpr.cpp : *
- clang/lib/CodeGen/CodeGenFunction.h : #5, #6
- clang/test/Contracts/Runnable/p3100-align-aligned.cpp : *
- clang/test/Contracts/Runnable/p3100-align-enforce.cpp : *
- clang/test/Contracts/Runnable/p3100-align-enforce.json : *
- clang/test/Contracts/Runnable/p3100-align-ignore.cpp : *
- clang/test/Contracts/Runnable/p3100-align-ignore.json : *
- clang/test/Contracts/Runnable/p3100-align-noexcept-observe.cpp : *
- clang/test/Contracts/Runnable/p3100-align-noexcept-observe.json : *
- clang/test/Contracts/Runnable/p3100-align-observe.cpp : *
- clang/test/Contracts/Runnable/p3100-align-observe.json : *
- clang/test/Contracts/Runnable/p3100-align-quick.cpp : *
- clang/test/Contracts/Runnable/p3100-align-quick.json : *
- clang/test/Contracts/Runnable/p3100-align-throw.cpp : *
- clang/test/Contracts/Runnable/p3100-alignment-report-ondemand.cpp : *
- clang/test/Contracts/Runnable/p3100-alignment-route-enforce.cpp : *
- clang/test/Contracts/Runnable/p3100-alignment-route-observe.cpp : *
- clang/test/Contracts/Runnable/p3100-alignment-route-quick.cpp : *
- clang/test/Contracts/Runnable/p3100-null-route-observe.cpp : *
- clang/test/Contracts/p3100-alignment-sanitize-semantic.cpp : *
- clang/test/Contracts/p3100-null-deref-addr-of.cpp : *
- clang/test/Contracts/p3100-null-deref-assume.cpp : *
- clang/test/Contracts/p3100-null-deref-noexcept-enforce.cpp : *
- clang/test/Contracts/p3100-null-deref-noexcept-enforce.json : *
- clang/test/Contracts/p3100-null-deref-noexcept-observe.cpp : *
- clang/test/Contracts/p3100-null-deref-noexcept-observe.json : *
- clang/test/Contracts/p3100-null-deref-observe.json : *
- clang/test/Contracts/p3100-null-deref-quick.cpp : *
- clang/test/Contracts/p3100-null-deref-quick.json : *
- clang/test/Contracts/p3100-null-deref-resolution.cpp : *
- clang/test/Contracts/p3100-null-deref-resolution.json : *
- clang/test/Contracts/p3100-null-deref-throw-cleanup.cpp : *
- clang/test/Contracts/p3100-null-deref-throw-fntryblock.cpp : *
- clang/test/Contracts/p3100-null-deref-throw-noexcept.cpp : *
- clang/test/Contracts/p3100-null-deref-throw-nonnoexcept.cpp : *
- clang/test/Contracts/p3100-null-deref-throw-nonnoexcept.json : *
- clang/test/Contracts/p3100-null-ref-and-call.cpp : *
- clang/test/Contracts/p3100-null-ref-and-call.json : *
