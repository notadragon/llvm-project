---
id: 6220-p3100-check-bounds
subject: '[clang][contracts] implicit check: array bounds'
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

- clang/lib/CodeGen/CGContracts.cpp : @EmitImplicitArrayBoundsGuard
- clang/test/Contracts/Runnable/p3100-bounds-route-observe.cpp : *
- clang/test/Contracts/Runnable/p3100-local-bounds-route-observe.cpp : *
- clang/test/Contracts/p3100-array-bounds-codegen.cpp : *
- clang/test/Contracts/p3100-array-bounds-codegen.json : *
- clang/test/Contracts/p3100-array-bounds-enforce.cpp : *
- clang/test/Contracts/p3100-array-bounds-enforce.json : *
- clang/test/Contracts/p3100-array-bounds-noexcept.cpp : *
- clang/test/Contracts/p3100-array-bounds-noexcept.json : *
- clang/test/Contracts/p3100-array-bounds-onepast.cpp : *
- clang/test/Contracts/p3100-array-bounds-onepast.json : *
- clang/test/Contracts/p3100-array-bounds-quick.cpp : *
- clang/test/Contracts/p3100-array-bounds-quick.json : *
- clang/test/Contracts/p3100-array-bounds-throw-nonnoexcept.cpp : *
- clang/test/Contracts/p3100-array-bounds-throw-nonnoexcept.json : *
- clang/test/Contracts/p3100-array-bounds.cpp : *
- clang/test/Contracts/p3100-array-bounds.json : *
