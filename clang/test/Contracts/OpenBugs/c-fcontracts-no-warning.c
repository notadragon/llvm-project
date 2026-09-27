// RUN: %clang -### --target=x86_64-unknown-linux-gnu -std=c23 -fcontracts %s 2>&1 | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-524 in this fork's open-issues/): -fcontracts on a C
// input is accepted silently: tools::wantsCxxContracts ignores the input
// language, so cc1 gets -fcontracts and the link line gets -lcontracts, with
// no diagnostic.  GCC warns that the option is valid for C++ only.  The
// related clang-cl /std:c++latest case is clang-cl-std-latest.cpp.
//
// Mirror: gcc/testsuite/gcc.dg/contracts/open-bug-c-fcontracts-warning.c
// (expected pass).

// CHECK: warning: {{.*}}-fcontracts
// CHECK-NOT: "-lcontracts"

int f(int x) { return x; }
