---
id: 6320-p3100-check-coroutine-flow-off
subject: '[clang][contracts] implicit check: flowing off a coroutine'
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

- clang/lib/CodeGen/CGContracts.cpp : @EmitImplicitCoroutineFlowOffReaction
- clang/lib/CodeGen/CGCoroutine.cpp : #1, #2
- clang/test/Contracts/p3100-coro-flow-off-noexcept.cpp : *
- clang/test/Contracts/p3100-coro-flow-off-noexcept.json : *
- clang/test/Contracts/p3100-coro-flow-off-quick.cpp : *
- clang/test/Contracts/p3100-coro-flow-off-quick.json : *
- clang/test/Contracts/p3100-coro-flow-off-throw.cpp : *
- clang/test/Contracts/p3100-coro-flow-off-throw.json : *
- clang/test/Contracts/p3100-coro-flow-off.cpp : *
- clang/test/Contracts/p3100-coro-flow-off.json : *
