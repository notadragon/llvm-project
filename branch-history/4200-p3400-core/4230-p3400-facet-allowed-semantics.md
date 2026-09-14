---
id: 4230-p3400-facet-allowed-semantics
subject: '[clang][contracts] the allowed_semantics facet'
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

- clang/lib/Basic/ContractOptions.cpp : @semanticLevel, @semanticAtLevel, /ContractOptions::clampToAllowed/
- clang/lib/Sema/SemaContract.cpp : @extractAllowedMask
- clang/test/Contracts/Runnable/allowed-mask-quick-enforce.cpp : *
- clang/test/Contracts/Runnable/p3400-facet-allowed-const.cpp : *
- clang/test/Contracts/p3400-facet-allowed-error.cpp : *
- clang/test/Contracts/p3400-facet-allowed-noexcept.cpp : *
- clang/test/Contracts/p3400-facet-allowed.cpp : *
- clang/test/Contracts/p3400-label-stateful-allowed.cpp : *
