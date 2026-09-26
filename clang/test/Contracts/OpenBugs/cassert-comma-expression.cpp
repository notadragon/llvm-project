// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3290 -Wno-unused-value %libcxx_flags -fsyntax-only -Xclang -verify %s
// XFAIL: *

// OPEN BUG (CLANG-535 in this fork's open-issues/; GCC has it too): with the
// contract-integrated assert, assert(a, b) is accepted as a comma expression.
// [assertions.assert] p3 makes a non-assignment-expression argument
// ill-formed.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-cassert-comma-expression.C

#define __STDC_WANT_ASSERT_USES_CONTRACTS__ 1
#include <cassert>

void f(int a, int b) {
  assert(a, b); // expected-error-re {{{{.+}}}}
}
