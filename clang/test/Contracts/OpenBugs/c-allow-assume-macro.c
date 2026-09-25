// RUN: %clang -fcontracts-p4299 -fcontracts-allow-assume -fsyntax-only %s 2>&1 | FileCheck %s

// Mirror of an open GCC bug (GCC-75 in that fork): GCC accepts
// -fcontracts-allow-assume for C but neither defines its vendor macro nor lets
// the C contract queries resolve to assume, so the flag is silently inert.
// Clang does not take the flag in C at all and says so, and this pins that
// (and that no __clang_contracts_allow_assume leaks into C).
//
// Mirror: gcc/testsuite/gcc.dg/contracts/open-bug-c-allow-assume-macro.c

// CHECK: argument unused during compilation: '-fcontracts-allow-assume'
// CHECK-NOT: error

#include <contracts.h>

#ifdef __clang_contracts_allow_assume
#error "__clang_contracts_allow_assume defined for C"
#endif

int f(int x) _Pre(x > 0) { return x; }
