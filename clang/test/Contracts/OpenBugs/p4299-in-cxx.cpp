// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4299 -fsyntax-only -verify %s
// expected-no-diagnostics

// Mirror of an open GCC bug (GCC-99 in that fork): -fcontracts-p4299 in a
// C++ compile should be accepted and make the C contract keywords _Pre, _Post
// and _ContractAssert available, with the meaning of pre, post and
// contract_assert.  GCC warns that the option is C-only and ignores it.
// Clang accepts it, and this pins that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-p4299-in-cxx.C

int f(int x) _Pre(x > 0) _Post(r : r > 0) {
  _ContractAssert(x > 0);
  return x;
}

int main() { return f(1) - 1; }
