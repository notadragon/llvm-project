---
id: 1090-p2900-base-sema-constexpr
subject: '[clang][contracts] evaluate contracts during constant evaluation'
depends: []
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
- clang/lib/AST/ByteCode/State.h : *
- clang/lib/AST/ExprConstant.cpp : *
- clang/test/Contracts/Sema/expr.const.cpp : *
- clang/test/Contracts/constexpr.cpp : *
- clang/test/Contracts/contract-constexpr-multi-observe.cpp : *
- clang/test/Contracts/contract-constexpr-observe-cap.cpp : *
- clang/test/Contracts/contract-constexpr-repeat-call.cpp : *
- clang/test/Contracts/contract-constexpr-side-effect.cpp : *
- clang/test/Contracts/contract-postcondition-constexpr.cpp : *
