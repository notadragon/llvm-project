// RUN: rm -rf %t
// RUN: mkdir -p %t
// RUN: split-file %s %t
// RUN: %clang_cc1 -std=c++26 -fcontracts -emit-pch -o %t/def.ast %t/def.cpp
// RUN: %clang_cc1 -std=c++26 -fcontracts -emit-obj -o /dev/null -ast-merge %t/def.ast %t/empty.cpp
// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -ast-merge %t/def.ast %t/redecl.cpp
// XFAIL: *

// OPEN BUG (CLANG-46 in this fork's open-issues/): ASTImporter::VisitFunctionDecl
// hands the source context's ContractSpecifierDecl pointer straight to the
// destination FunctionDecl -- there is no importer for ContractSpecifierDecl,
// ContractStmt or ResultNameDecl.  The merged function's contracts then carry
// source-context SourceLocations and Decls.  Code generation of the imported
// function asserts in the SourceManager (building the violation object's
// source text), and redeclaring the imported function with the same
// contract is rejected as "previously declared without contracts".
//
// No GCC mirror: ASTImporter has no GCC counterpart.

//--- def.cpp
int f(int x) pre(x > 0) { return x; }

//--- empty.cpp
int g();

//--- redecl.cpp
// expected-no-diagnostics
int f(int x) pre(x > 0);
