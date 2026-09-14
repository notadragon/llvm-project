---
id: 6190-p3100-check-signed-integer-overflow
subject: '[clang][contracts] implicit check: signed integer overflow'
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

- clang/lib/CodeGen/CGContracts.cpp : @EmitImplicitSignedOverflowOp
- clang/test/Contracts/Runnable/p3100-signed-integer-overflow-route-enforce.cpp : *
- clang/test/Contracts/Runnable/p3100-signed-integer-overflow-route-observe.cpp : *
- clang/test/Contracts/Runnable/p3100-unsigned-integer-overflow-route-observe.cpp : *
- clang/test/Contracts/p3100-overflow-codegen.cpp : *
- clang/test/Contracts/p3100-overflow-codegen.json : *
- clang/test/Contracts/p3100-overflow-enforce.cpp : *
- clang/test/Contracts/p3100-overflow-enforce.json : *
- clang/test/Contracts/p3100-overflow-noexcept.cpp : *
- clang/test/Contracts/p3100-overflow-noexcept.json : *
- clang/test/Contracts/p3100-overflow-quick.cpp : *
- clang/test/Contracts/p3100-overflow-quick.json : *
- clang/test/Contracts/p3100-overflow-throw-nonnoexcept.cpp : *
- clang/test/Contracts/p3100-overflow-throw-nonnoexcept.json : *
- clang/test/Contracts/p3100-overflow.cpp : *
- clang/test/Contracts/p3100-overflow.json : *
