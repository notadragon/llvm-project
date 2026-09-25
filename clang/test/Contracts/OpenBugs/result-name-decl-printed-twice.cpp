// RUN: %clang_cc1 -std=c++26 -fcontracts -ast-print -ast-dump-filter result %s | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-50 in this fork's open-issues/): DeclPrinter::VisitResultNameDecl
// passes the name to printDeclType, which already prints it, and then streams
// getDeclName() again, so the result-name declaration prints as
// `int resultresult'.  -ast-print of the whole function does not show it
// (StmtPrinter prints the result name itself); -ast-dump-filter, which hands
// each matching NamedDecl to Decl::print, does.
//
// No GCC mirror: DeclPrinter has no GCC counterpart.

int f(int x) post(result : result > 0) { return x; }

// CHECK: Printing result:
// CHECK-NEXT: {{^}}int result{{$}}
