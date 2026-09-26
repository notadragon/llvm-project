// RUN: not %clang_cc1 -std=c++26 -fcontracts -fcontract-configuration-file=%S/config-empty-namespace.json -fsyntax-only %s 2>&1 | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-575 in this fork's open-issues/; GCC has it too):
// "namespace": "" in a P3595 configuration entry must be an error (ruled in
// DECISIONS.md I10), in "match" and in "match"/"caller" alike.  Clang takes
// "" as an absent criterion, so the first entry silently matches every
// contract.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-config-empty-namespace.C
// in the gnu_gcc fork (xfail).

// CHECK: error: {{.*}}namespace
// CHECK: error: {{.*}}namespace

int f(int x) pre(x > 0) { return x; }
