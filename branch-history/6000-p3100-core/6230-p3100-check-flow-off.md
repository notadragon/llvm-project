---
id: 6230-p3100-check-flow-off
subject: '[clang][contracts] implicit check: flowing off the end'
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

- clang/lib/CodeGen/CGContracts.cpp : @EmitImplicitFlowOffReaction
- clang/lib/CodeGen/CodeGenFunction.cpp : #8
- clang/test/Contracts/Runnable/p3100-return-route-observe.cpp : *
- clang/test/Contracts/p3100-flow-off-default.cpp : *
- clang/test/Contracts/p3100-flow-off-enforce-aggregate.cpp : *
- clang/test/Contracts/p3100-flow-off-enforce.cpp : *
- clang/test/Contracts/p3100-flow-off-enforce.json : *
- clang/test/Contracts/p3100-flow-off-fntryblock-handler.cpp : *
- clang/test/Contracts/p3100-flow-off-fntryblock-noexcept-terminate.cpp : *
- clang/test/Contracts/p3100-flow-off-fntryblock-noexcept.cpp : *
- clang/test/Contracts/p3100-flow-off-fntryblock-observe.json : *
- clang/test/Contracts/p3100-flow-off-fntryblock.cpp : *
- clang/test/Contracts/p3100-flow-off-fntryblock.json : *
- clang/test/Contracts/p3100-flow-off-ignore.cpp : *
- clang/test/Contracts/p3100-flow-off-ignore.json : *
- clang/test/Contracts/p3100-flow-off-noexcept.cpp : *
- clang/test/Contracts/p3100-flow-off-noexcept.json : *
- clang/test/Contracts/p3100-flow-off-observe.cpp : *
- clang/test/Contracts/p3100-flow-off-observe.json : *
- clang/test/Contracts/p3100-flow-off-quick.cpp : *
- clang/test/Contracts/p3100-flow-off-quick.json : *
- clang/test/Contracts/p3100-flow-off-throw-cleanup.cpp : *
- clang/test/Contracts/p3100-flow-off-throw-enforce.json : *
- clang/test/Contracts/p3100-flow-off-throw-no-return-dtor.cpp : *
- clang/test/Contracts/p3100-flow-off-throw-noexcept-enforce.cpp : *
- clang/test/Contracts/p3100-flow-off-throw-noexcept-observe.cpp : *
- clang/test/Contracts/p3100-flow-off-throw-nonnoexcept.cpp : *
- clang/test/Contracts/p3100-flow-off-throw-nonnoexcept.json : *
- clang/test/Contracts/p3100-flow-off-throw-observe.json : *
- clang/test/Contracts/p3100-flow-off-throw-trycatch.cpp : *
- clang/test/Contracts/p3100-flow-off-zero-return-observe.cpp : *
- clang/test/Contracts/p3100-flow-off-zero-return.cpp : *
