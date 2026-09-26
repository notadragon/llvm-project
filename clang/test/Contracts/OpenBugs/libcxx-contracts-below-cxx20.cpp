// RUN: %clangxx -std=c++17 %libcxx_flags -fsyntax-only -Xclang -verify %s
// RUN: %clangxx -std=c++17 -fcontracts %libcxx_flags -fsyntax-only -Xclang -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-538 in this fork's open-issues/): libc++'s <contracts> has
// no dialect guard, so including it below C++20 is a hard error
// (std::source_location, concepts), with or without -fcontracts.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-libcxx-contracts-below-cxx20.C
// (expected pass: libstdc++'s header is empty below C++20).

#include <contracts>

#ifdef __cpp_contracts
int f(int x) pre(x > 0) { return x; }
#endif
