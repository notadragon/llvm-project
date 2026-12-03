---
id: 1000-p2900-base-basic
subject: '[clang][contracts][P2900] contract options, tokens and diagnostics'
depends: []
regenerates: []
fixes: []
coauthors: ['Eric Fiselier <eric@efcs.ca>']
---

## Rationale
The vocabulary every other contracts commit is written against: the language
options, the token kinds, the contract and semantic enumerations, and the
diagnostic groups.

Nothing here does anything on its own, which is the point -- it is the
header layer that lets the AST, parser, Sema and CodeGen commits that follow
refer to the same types.

`contract_assert` is a keyword in C++26 and later whether or not contracts
are enabled, and in every C++ mode with `-fcontracts` (a C++26 keyword
offered as an extension, like the others Clang offers early); `pre` and
`post` stay identifiers with special meaning.  Its key, `KEYCONTRACTS`, is
bit 31, so the token-key enumeration widens to `uint64_t` for the keys later
papers add above it, and `KEYMAX` becomes the keys from `KEYNOHLSL` up
or'ed together, one per line, so that each later key is a line of its own.  C spells the keyword
`_ContractAssert` (P4299).

The evaluation-semantic enumeration holds the four standard semantics and
an `End` sentinel, each value spelled out, so a later semantic is one line
above `End`.  Code that asks a question of a semantic asks it through a
named predicate defined here -- `isNonCheckingContractSemantic`,
`isObservingContractSemantic`, `isEnforcingContractSemantic`,
`isNoexceptContractSemantic` -- rather than comparing against a list, and
`allValidContractSemanticsMask`, `gatedContractSemanticsMask`,
`contractSemanticFromName` and `contractSemanticName` likewise know only
the standard four: each later semantic extends them with lines of its own
(DECISIONS.md E246).  `InvalidContractEvaluationSemantic` is what a
resolution yields when no semantic is valid.

## Compile gap
`LANGOPT(Contracts, ...)` defaults to 0, and must: the driver gates on the
language standard and passes `-fno-contracts` below C++26, but a direct
`-cc1` invocation -- which is most of the test suite -- gets no such help.
Defaulting it on enables contracts for every `-cc1` compilation whatever the
standard, and the symptom is an upstream test with no contract syntax in it
suddenly needing `-fno-contracts` on its RUN line.  What turns the option on
is the driver, or the per-paper sub-flag implication in `ParseLangArgs`.

## Contents
- clang/include/clang/Basic/ContractOptions.h : /C\+\+ Contract Options/, @FirstContractEvaluationSemantic, @LastContractEvaluationSemantic, @isContractEvaluationSemanticValue, @llvm, @clang, @DiagnosticsEngine, @SourceManager, @ContractKind:0, @NumContractKindBits, @NumContractAllowedMaskB*, @ContractAssertionKind:0, @AllContractSemanticsMa*, @gatedContractSemantics*, @contractSemanticFromNa*:0, @contractSemanticName:0, @ContractDetectionMode, @FunctionContext, @ContractOptions:0, @InvalidContractEvaluationSemantic, @ContractEvaluationSemantic:0, @ContractEvaluationSemantic:4, @allValidContractSemanticsMask:0, @allValidContractSemanticsMask:4, @AllValidContractSemanticsMask, @LangOptions, @isNonCheckingContractSemantic:0, @isNonCheckingContractSemantic:3, @isObservingContractSemantic:0, @isObservingContractSemantic:2, @isEnforcingContractSemantic:0, @isEnforcingContractSemantic:2, @contractSemanticFromNa*:4, @contractSemanticName:4, @ContractKind:2, @ContractAssertionKind:4, /^#endif \/\/ LLVM_CLANG_BASIC_CONTRACT_OPTIONS_H$/
- clang/include/clang/Basic/DiagnosticGroups.td : #0:0
- clang/include/clang/Basic/IdentifierTable.h : *
- clang/include/clang/Basic/LangOptions.h : *
- clang/include/clang/Basic/TokenKinds.def : #1:0, /^\/\/   KEYCONTRACTS \- This is a keyword in C\+\+26 and later, and in any C\+\+$/
- clang/include/clang/Basic/TokenKinds.h : *
- clang/include/clang/Basic/BuiltinTraits.td : #0:0, #1:0, #1:3
- clang/lib/Basic/CMakeLists.txt : *
- clang/lib/Basic/ContractOptions.cpp : /ContractOptions\.cpp - C\+\+ Contract Options/, @clang, @gatedContractSemanticsMask:0, @gatedContractSemanticsMask:4
- clang/lib/Basic/IdentifierTable.cpp : #1, #2, #3, #4, #5, #6, /^  case KEYCONTRACTS:$/
- clang/test/Contracts/Runnable/lit.local.cfg : *
- clang/test/Contracts/README.txt : #0, /^Tests for C\+\+26 contracts \(P2900\)\.$/, /^Layout$/, /^  Sema\/        Semantic\-analysis tests; those named for a section of the$/
- clang/test/CXX/drs/cwg3088.cpp : *
- clang/include/clang/Basic/LangOptions.def : /^LANGOPT\(Contracts         , 1, 0, NotCompatible, "C\+\+2c contracts"\)$/
- clang/test/Contracts/lit.local.cfg : /^import os$/, /^config\.substitutions = list\(config\.substitutions\)$/, /^_triple = getattr\(config, "target_triple", ""\) or "x86_64\-unknown\-linux\-gnu"$/, /^_libcxx_libdir = os\.path\.join\(config\.llvm_obj_root, "lib", _triple\)$/, /^_libcxx_moduledir = os\.path\.join\(config\.llvm_obj_root, "modules", "c\+\+", "v1"\)$/, /^import subprocess$/, /^config\.substitutions\.insert\($/, /^_libstdcxx_libdir = "\."$/, /^config\.substitutions\.insert\(0, \("%libstdcxx_libdir", _libstdcxx_libdir\)\)$/, /^import re$/, /^if lit_config\.params\.get\("contracts\-bytecode", "0"\) not in \("", "0"\):$/
