// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// WATCH (CLANG-965 in this fork's open-issues/).  A lambda in the
// postcondition of a function template with a deduced return type may
// capture the result name by copy (notadragon_wg21 DECISIONS.md E231): the
// postcondition is rebuilt once the specialization's return type is
// deduced.  The non-template case is result-name-copy-capture-deduced.cpp
// (CLANG-921).  Instantiating the specialization's contracts before its
// return type is deduced forms the copy capture with the undeduced type and
// asserts (ASTContext::getTypeInfoImpl, from CheckArgAlignment of the
// lambda's call).  By reference it works.  When it is accepted, this XFAIL
// becomes an XPASS, the signal to close the bug.

template <class T> auto h(T t) post(r : [r] { return r > 0; }()) { return t; }
template <class T> auto k(T t) post(r : [=] { return r > 0; }()) { return t; }
int use() { return h(1) + k(2); }

// expected-no-diagnostics
