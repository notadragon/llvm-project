// RUN: not %clang_cc1 -std=c++26 -fcontracts -fsyntax-only %s 2>&1 | FileCheck %s

// A contract specifier between a class's name and its body is not part of
// any function declaration, and that includes one written with a P3400 label:
// it is diagnosed as such, with no special lookahead for it in the class head
// (CLANG-291).  The forms without a label are contract-on-class-head.cpp.
//
// No GCC mirror: the recovery is Clang's.

// CHECK: :[[@LINE+1]]:17: error: 'pre' can only appear on a function declaration
struct S3 final pre<0>(true) { };
