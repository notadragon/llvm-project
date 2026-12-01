// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// WATCH (CLANG-932 in this fork's open-issues/).  A definition that omits
// the contracts of the first declaration, whose predicate passes a lambda to
// a function template, is rejected with "no viable conversion from
// '(lambda)' to '(lambda)'": the copy of the contracts made for the
// definition rebuilds the lambda as a new closure type, which the
// specialization deduced from the original cannot accept.  The program is
// valid.  When it is accepted, this XFAIL becomes an XPASS, the signal to
// close the bug.

template <class F> bool call(F f, int v) { return f(v); }
int n(int x) pre(call([](int v) { return v > 0; }, x));
int n(int y) { return y; }

// expected-no-diagnostics
