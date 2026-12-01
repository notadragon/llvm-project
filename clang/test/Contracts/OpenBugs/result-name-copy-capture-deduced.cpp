// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// WATCH (CLANG-921 in this fork's open-issues/).  A postcondition of a
// function with a deduced return type whose predicate captures the result
// name by copy in a lambda ([=] or [r]) is valid: the predicate is rebuilt
// after return-type deduction (notadragon_wg21 DECISIONS.md E228.3), so the
// result name's type is the deduced return type when the capture is formed
// (E231: accept).  Clang crashes in Sema instead: the closure's capture
// asks for the size of the still-undeduced 'auto' type (assertion in
// ASTContext::getTypeInfoImpl).  A by-reference capture, and the same with
// a non-deduced return type, are fine.  When these are accepted, this
// XFAIL becomes an XPASS, the signal to close the bug.

auto f() post(r : [=] { return r; }()) { return 1; }
auto g() post(r : [r] { return r > 0; }()) { return 1; }

template <class T> auto h(T t) post(r : [r] { return r > 0; }()) { return t; }
int use() { return f() + g() + h(1); }

// expected-no-diagnostics
