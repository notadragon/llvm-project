// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-543 in this fork's open-issues/): a non-reference parameter
// odr-used in a postcondition must be const on every declaration of the
// function ([dcl.contract.func]), but an out-of-line definition of a
// class-template member function taking `T x' is accepted.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-redecl-post-param-const.C

template <class T> struct S { void m(const T x) post(x > 0); };
template <class T> void S<T>::m(T x) {}
void u() { S<int>{}.m(1); }

// The diagnostic may reasonably point at the redeclaration or at the use in
// the postcondition, and comes with a note, so neither is pinned to a line.
// expected-error@* {{must be declared const}}
// expected-note-re@* 0+ {{{{.*}}}}
