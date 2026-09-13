---
id: 1140-p2900-base-driver
subject: '[clang][contracts] driver and frontend plumbing for -fcontracts'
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
- clang/include/clang/Driver/CommonArgs.h : *
- clang/include/clang/Options/Options.td : @contracts, @exceptions, @constification, @restrictions
- clang/lib/Driver/ToolChains/Clang.cpp : #0, #1
- clang/lib/Driver/ToolChains/CommonArgs.cpp : *
- clang/test/Contracts/contracts-inactive.cpp : *
- clang/test/Contracts/contracts-std-versions.cpp : *
- clang/test/Contracts/ftm-value.cpp : *
- clang/test/Contracts/p3850-implies.cpp : *
- clang/test/Contracts/virtual-contracts-require-p3097.cpp : *
