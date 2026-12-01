// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected=note %s
// XFAIL: *

// WATCH (CLANG-939 in this fork's open-issues/).  A deduction guide is not a
// function declaration, so it cannot carry a function contract specifier
// ([temp.deduct.guide] has no place for one).  It is accepted.  When it is
// rejected, this XFAIL becomes an XPASS, the signal to close the bug.

template <class T> struct A { A(T); };
A(int) -> A<int> pre(true); // expected-error {{}}
template <class T> A(T *) -> A<T> post(true); // expected-error {{}}
