---
id: 4240-p3400-facet-identification
subject: '[clang][contracts] the identification facet and group names'
depends: [4200-p3400-core]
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

- clang/lib/Sema/SemaContract.cpp : @decodeGroupNameArray, @extractGroupNames
- clang/test/Contracts/Runnable/p3400-facet-group-const.cpp : *
- clang/test/Contracts/Runnable/p3400-group-basic.cpp : *
- clang/test/Contracts/Runnable/p3400-group-combined.cpp : *
- clang/test/Contracts/Runnable/p3400-group-multi.cpp : *
- clang/test/Contracts/Runnable/p3400-group-postcondition.cpp : *
- clang/test/Contracts/Runnable/p3400-group-runtime.cpp : *
- clang/test/Contracts/Runnable/p3400-group-with-facets.cpp : *
- clang/test/Contracts/p3400-facet-group.cpp : *
- clang/test/Contracts/p3400-group-config.cpp : *
