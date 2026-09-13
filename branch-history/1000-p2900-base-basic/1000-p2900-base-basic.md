---
id: 1000-p2900-base-basic
subject: '[clang][contracts] contract options, tokens and diagnostics'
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
- clang/include/clang/Basic/Builtins.td : *
- clang/include/clang/Basic/ContractOptions.h : /C\+\+ Contract Options/, @llvm, @clang, @DiagnosticsEngine, @SourceManager, @Yes, @No, @ContractKind, @ContractAssertionKind, @ContractEvaluationSema*, @AllContractSemanticsMa*, @gatedContractSemantics*, @contractSemanticFromNa*, @contractSemanticName, @ContractDetectionMode, @ContractEmissionStyle, @FunctionContext, @ContractOptions
- clang/include/clang/Basic/DiagnosticGroups.td : #0:0
- clang/include/clang/Basic/IdentifierTable.h : *
- clang/include/clang/Basic/LangOptions.def : *
- clang/include/clang/Basic/LangOptions.h : *
- clang/include/clang/Basic/TokenKinds.def : #0:0, #1, #2:0, #3, #4:1
- clang/include/clang/Basic/TokenKinds.h : *
- clang/lib/Basic/CMakeLists.txt : *
- clang/lib/Basic/ContractOptions.cpp : /ContractOptions\.cpp - C\+\+ Contract Options/, @clang, /Delegates to contractSemanticFromName/
- clang/lib/Basic/IdentifierTable.cpp : #0:0, #1, #2, #3, #4, #5
- clang/lib/Frontend/InitPreprocessor.cpp : #0:0
- clang/lib/Lex/Preprocessor.cpp : *
- clang/test/CXX/temp/temp.deduct.guide/p1.cpp : *
- clang/test/Contracts/lit.local.cfg : *
