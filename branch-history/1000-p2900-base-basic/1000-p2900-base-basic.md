---
id: 1000-p2900-base-basic
subject: '[clang][contracts] contract options, tokens and diagnostics'
depends: []
regenerates: []
fixes: []
---

## Rationale
The vocabulary every other contracts commit is written against: the language
options, the token kinds, the contract and semantic enumerations, and the
diagnostic groups.

Nothing here does anything on its own, which is the point -- it is the
header layer that lets the AST, parser, Sema and CodeGen commits that follow
refer to the same types.

Two things in here are worth a reviewer's attention.  The
`AllContractSemanticsMask*` constants name P3100's `assume` and P4298's
noexcept-terminating semantics even though neither paper has landed at this
point in the series; they are masks over the base enumeration, and the
comment says explicitly that the gates are applied elsewhere.  And
`Scope::ScopeFlags` is widened from `unsigned long` to `uint64_t` because
`ContractAssertScope` is bit 32, which is not representable in a 32-bit
underlying type -- on LLP64 the enumerator was not representable in its own
type and Clang did not build on Windows at all.  The `static_assert` beside
it now checks the width, not just the signedness it was checking before.

## Compile gap
`clang/test/CXX/temp/temp.deduct.guide/p1.cpp` is claimed here, and it is
a workaround rather than a feature: it adds `-fno-contracts` to an upstream
test that contains no contract syntax.  It is needed because
`LANGOPT(Contracts, 1, 1, ...)` defaults contracts ON, and nothing clears
the option for a pre-C++26 standard, so a bare `-cc1 -std=c++1z` has
contracts enabled.  **That default is a defect, tracked separately.**  When
it is fixed the workaround comes out and this commit loses a claimed path.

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
