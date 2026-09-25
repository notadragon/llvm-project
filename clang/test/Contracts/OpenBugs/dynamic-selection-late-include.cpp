// RUN: %clangxx -std=c++26 -fcontracts -fcontract-configuration-file=%S/dynamic-selection-late-include.json %libcxx_flags -c %s -o %t.o

// Mirror of an open GCC bug (GCC-61 in that fork): under P3595 dynamic
// selection GCC injects a hidden std::contracts::evaluation_semantic when a
// contract is completed before <contracts> is included, and the header is
// then rejected.  Clang compiles it, and this pins that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-dynamic-selection-late-include.C

int f(int x) pre(x > 0) { return x; }
int g(int x) { return f(x); }

#include <contracts>

int h() { return g(1); }
