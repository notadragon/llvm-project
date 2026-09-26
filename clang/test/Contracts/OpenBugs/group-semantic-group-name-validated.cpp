// RUN: not %clang_cc1 -std=c++26 -fcontracts -fcontract-group-evaluation-semantic=a..b:observe -fcontract-group-evaluation-semantic=.a:observe -fsyntax-only %s 2>&1 | FileCheck %s

// Mirror of an open GCC bug (GCC-509 in that fork): GCC does not validate the
// group name in -fcontract-group-evaluation-semantic=group:semantic, so
// "a..b" and ".a" are accepted silently.  Clang rejects both; this pins that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-group-semantic-group-name.C
// in the gnu_gcc fork, which is xfail.

// CHECK: error: contract group name "a..b" cannot contain empty subgroup ".."
// CHECK: error: contract group name ".a" cannot start with '.'

int f(int x) pre(x > 0) { return x; }
