// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected %s
// XFAIL: *

// WATCH (CLANG-921 in this fork's open-issues/).  A postcondition of a
// function with a deduced return type whose predicate captures the result
// name by copy in a lambda ([=] or [r]) crashes Sema: the closure's capture
// asks for the size of the still-undeduced 'auto' type (assertion in
// ASTContext::getTypeInfoImpl).  A by-reference capture, and the same with a
// non-deduced return type, are fine.  Whether the case is accepted or
// diagnosed is open; this file only asks that it not crash
// (-verify-ignore-unexpected lets either outcome pass).  When it stops
// crashing, this XFAIL becomes an XPASS, the signal to close the bug.

auto f() post(r : [=] { return r; }()) { return 1; }
auto g() post(r : [r] { return r > 0; }()) { return 1; }

template <class T> auto h(T t) post(r : [r] { return r > 0; }()) { return t; }
int use() { return h(1); }

// expected-no-diagnostics
