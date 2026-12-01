// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected=note %s
// XFAIL: *

// WATCH (CLANG-936 in this fork's open-issues/).  The likelihood attributes
// may be applied only to labels and statements ([dcl.attr.likelihood]); the
// attribute-specifier-seq of a function contract specifier appertains to
// the contract assertion, so [[likely]] there is ill-formed.  It is
// accepted silently ([[maybe_unused]] in the same place is rejected).  When
// both are rejected, this XFAIL becomes an XPASS, the signal to close the
// bug.

void f(int x) pre [[likely]] (x > 0);       // expected-error {{}}
void g(const int x) post [[unlikely]] (x > 0); // expected-error {{}}
