---
id: 6300-p3100-check-pure-virtual
subject: '[clang][contracts] implicit check: pure virtual call'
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

- clang/lib/CodeGen/CGContracts.cpp : @StringRef
- clang/lib/CodeGen/CGVTables.cpp : *
- clang/test/Contracts/Runnable/p3100-function-route-enforce.cpp : *
- clang/test/Contracts/Runnable/p3100-function-route-observe.cpp : *
- clang/test/Contracts/Runnable/p3100-function-route-quick.cpp : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-enforce.cpp : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-enforce.json : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-noexcept-observe.cpp : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-noexcept-observe.json : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-observe.cpp : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-observe.json : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-quick.cpp : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-quick.json : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-throw-noexcept.cpp : *
- clang/test/Contracts/Runnable/p3100-pure-virtual-throw.cpp : *
- clang/test/Contracts/p3100-function-sanitize-semantic.cpp : *
