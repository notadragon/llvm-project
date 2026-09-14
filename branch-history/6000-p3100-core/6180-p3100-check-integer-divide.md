---
id: 6180-p3100-check-integer-divide
subject: '[clang][contracts] implicit check: integer divide'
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

- clang/test/Contracts/Runnable/p3100-integer-divide-by-zero-route-observe.cpp : *
- clang/test/Contracts/p3100-div-by-zero-enforce.cpp : *
- clang/test/Contracts/p3100-div-by-zero-enforce.json : *
- clang/test/Contracts/p3100-div-by-zero-ignore.json : *
- clang/test/Contracts/p3100-div-by-zero-observe.json : *
- clang/test/Contracts/p3100-div-by-zero-quick.cpp : *
- clang/test/Contracts/p3100-div-by-zero-quick.json : *
- clang/test/Contracts/p3100-div-by-zero-throw-cleanup.cpp : *
- clang/test/Contracts/p3100-div-by-zero-throw-fntryblock.cpp : *
- clang/test/Contracts/p3100-div-by-zero-throw-noexcept.cpp : *
- clang/test/Contracts/p3100-div-by-zero-throw-nonnoexcept.cpp : *
- clang/test/Contracts/p3100-div-by-zero-throw-nonnoexcept.json : *
- clang/test/Contracts/p3100-div-by-zero.cpp : *
- clang/test/Contracts/p3100-div-by-zero.json : *
- clang/test/Contracts/p3100-div-eval.cpp : *
- clang/test/Contracts/p3100-div-overflow-enforce.cpp : *
- clang/test/Contracts/p3100-div-overflow-enforce.json : *
- clang/test/Contracts/p3100-div-overflow-independent.cpp : *
- clang/test/Contracts/p3100-div-overflow-independent.json : *
- clang/test/Contracts/p3100-div-overflow.cpp : *
- clang/test/Contracts/p3100-div-overflow.json : *
- clang/test/Contracts/p3100-div-types.cpp : *
- clang/test/Contracts/p3100-mod-by-zero-enforce.cpp : *
- clang/test/Contracts/p3100-mod-by-zero-quick.cpp : *
- clang/test/Contracts/p3100-mod-by-zero-throw.cpp : *
