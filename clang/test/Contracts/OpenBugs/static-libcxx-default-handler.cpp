// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=observe \
// RUN:   %libcxx_flags -static-libstdc++ -o %t && %t 2>&1 | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-532 in this fork's open-issues/): libcontracts reaches the
// libc++ default handler through a weak reference, which never extracts
// contracts.o from libc++.a.  With libc++ linked statically the default
// handler silently becomes libcontracts' minimal fallback printer.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-static-libcxx-default-handler.C
// (expected pass: libstdc++exp is static and its default handler is used).

int f(int x) pre(x > 0) { return x; }

int main() { f(-1); }

// CHECK: pre(x > 0) failed
