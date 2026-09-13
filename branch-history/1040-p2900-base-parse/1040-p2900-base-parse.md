---
id: 1040-p2900-base-parse
subject: '[clang][contracts] parse contract specifiers and assertions'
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
- clang/include/clang/Basic/DiagnosticParseKinds.td : #0:3
- clang/include/clang/Parse/Parser.h : *
- clang/include/clang/Sema/DeclSpec.h : *
- clang/lib/Parse/CMakeLists.txt : *
- clang/lib/Parse/ParseCXXInlineMethods.cpp : *
- clang/lib/Parse/ParseContracts.cpp : /ParseContracts.cpp - C\+\+ Contracts Parsing/, @clang, @ContractKind, @LateParseFunctionContr*, @getContractKeywordStr, @ParseContractAssertSta*, @ParseContractSpecifier*, @DiagnoseUnattachedLate*, @ParseFunctionContractS*, @ParseLexedFunctionCont*
- clang/lib/Parse/ParseDecl.cpp : #0, #1, #2, #3, #4, #5, #6, #7, #8, #9, #10, #11, #12, #13, #14, #15, #17
- clang/lib/Parse/ParseDeclCXX.cpp : #0, #3, #4, #5, #6, #7, #8, #9, #10, #11, #12
- clang/lib/Parse/ParseExprCXX.cpp : *
- clang/lib/Parse/ParseStmt.cpp : *
- clang/lib/Parse/Parser.cpp : *
- clang/test/Contracts/alternative-keywords.cpp : *
- clang/test/Contracts/contract-complete-class-late-parse.cpp : *
- clang/test/Contracts/contract-group-attr.cpp : *
- clang/test/Contracts/contract-on-non-function.cpp : *
- clang/test/Contracts/parse-contract-basics.cpp : *
- clang/test/Contracts/parse-contract-grammar.cpp : *
- clang/test/Contracts/result-name-misplaced.cpp : *
- clang/test/Parser/contract-inline-methods.cpp : *
- clang/test/Parser/cxx-contracts.cpp : *
