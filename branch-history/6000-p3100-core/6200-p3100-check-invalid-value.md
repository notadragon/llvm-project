---
id: 6200-p3100-check-invalid-value
subject: '[clang][contracts] implicit check: invalid value'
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

- clang/lib/CodeGen/CGContracts.cpp : /EmitImplicitInvalidValueGuard/
- clang/test/Contracts/Runnable/p3100-bool-route-observe.cpp : *
- clang/test/Contracts/p3100-invalid-value-codegen.cpp : *
- clang/test/Contracts/p3100-invalid-value-codegen.json : *
- clang/test/Contracts/p3100-invalid-value-enforce.cpp : *
- clang/test/Contracts/p3100-invalid-value-enforce.json : *
- clang/test/Contracts/p3100-invalid-value-noexcept.cpp : *
- clang/test/Contracts/p3100-invalid-value-noexcept.json : *
- clang/test/Contracts/p3100-invalid-value-quick.cpp : *
- clang/test/Contracts/p3100-invalid-value-quick.json : *
- clang/test/Contracts/p3100-invalid-value-throw-nonnoexcept.cpp : *
- clang/test/Contracts/p3100-invalid-value-throw-nonnoexcept.json : *
- clang/test/Contracts/p3100-invalid-value.cpp : *
- clang/test/Contracts/p3100-invalid-value.json : *
