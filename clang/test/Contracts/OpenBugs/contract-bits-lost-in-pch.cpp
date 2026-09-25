// RUN: rm -rf %t
// RUN: mkdir -p %t
// RUN: split-file %s %t
// RUN: %clang_cc1 -std=c++26 -fcontracts -x c++-header %t/h.h -emit-pch -o %t/h.pch
// RUN: %clang_cc1 -std=c++26 -fcontracts -include-pch %t/h.pch -fsyntax-only -verify %t/use.cpp
// RUN: %clang_cc1 -std=c++26 -fcontracts -include-pch %t/h.pch -fsyntax-only -ast-dump -ast-dump-filter f %t/dump.cpp | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-45 in this fork's open-issues/): the contract state Sema
// stores on existing nodes -- DeclRefExpr IsConstified and IsInContractContext,
// FieldDecl IsConstifiedCapture, LambdaCapture CapturedAcrossContract and
// ContractLoc -- is never written by ASTWriter or read by ASTReader, so it is
// lost across a PCH or module.  A template instantiated from a PCH copies the
// cleared IsConstified bit and loses the contract-specific diagnostic, and a
// by-reference capture in a predicate loses its in-contract mark.
//
// No GCC mirror: the bits are Clang AST state with no GCC counterpart.

//--- h.h
template <class T> int h(T x) pre(++x > 0) { return x; }
inline int f(int x) pre([&] { return x > 0; }()) { return x; }

//--- use.cpp
// expected-error@h.h:1 {{cannot assign to variable 'x' because it is considered 'const' inside of a contract}}
int use() { return h(1); } // expected-note {{in instantiation of function template specialization}}

//--- dump.cpp
int g() { return f(1); }

// CHECK: FunctionDecl {{.*}} f 'int (int)'
// CHECK: DeclRefExpr {{.*}} 'const int' lvalue ParmVar {{.*}} 'x' 'int' in-contract
