---
id: 6330-p3100-check-assume-attribute
subject: '[clang][contracts] implicit check: the [[assume]] attribute'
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

- clang/include/clang/Options/Options.td : @assume
- clang/lib/AST/StmtCXX.cpp : @applyAssumeGate
- clang/lib/CodeGen/CGContracts.cpp : @EmitCXXAssumeCheck, @EmitCXXAssumeAttr
- clang/lib/CodeGen/CGStmt.cpp : #2
- clang/lib/CodeGen/CodeGenFunction.cpp : #4
- clang/lib/Frontend/InitPreprocessor.cpp : #0:9
- clang/test/Contracts/Runnable/p3100-assume-allowed.cpp : *
- clang/test/Contracts/Runnable/p3100-assume-ignore.cpp : *
- clang/test/Contracts/Runnable/p3100-assume-nonpure-p4298.cpp : *
- clang/test/Contracts/Runnable/p3100-assume-nonpure-p4298.json : *
- clang/test/Contracts/p3100-allow-assume-ftm.cpp : *
- clang/test/Contracts/p3100-allow-assume-no-flag.cpp : *
- clang/test/Contracts/p3100-assume-attr-codegen.cpp : *
- clang/test/Contracts/p3100-assume-attr-codegen.json : *
- clang/test/Contracts/p3100-assume-attr-enforce-predicates.cpp : *
- clang/test/Contracts/p3100-assume-attr-enforce-predicates.json : *
- clang/test/Contracts/p3100-assume-attr-predicates.cpp : *
- clang/test/Contracts/p3100-assume-attr-predicates.json : *
- clang/test/Contracts/p3100-assume-attr-pure-group.cpp : *
- clang/test/Contracts/p3100-assume-attr-pure-group.json : *
- clang/test/Contracts/p3100-assume-attr-pure.cpp : *
- clang/test/Contracts/p3100-assume-attr-pure.json : *
- clang/test/Contracts/p3100-assume-attr-quick.cpp : *
- clang/test/Contracts/p3100-assume-attr-quick.json : *
- clang/test/Contracts/p3100-assume-attr-throw-noexcept.cpp : *
- clang/test/Contracts/p3100-assume-attr-throw-noexcept.json : *
- clang/test/Contracts/p3100-assume-attr-throw.cpp : *
- clang/test/Contracts/p3100-assume-attr-throw.json : *
- clang/test/Contracts/p3100-assume-attr.cpp : *
- clang/test/Contracts/p3100-assume-attr.json : *
