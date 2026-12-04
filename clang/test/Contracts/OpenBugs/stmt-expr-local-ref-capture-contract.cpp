// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// WATCH (CLANG-935 in this fork's open-issues/).  A variable declared in a
// GNU statement expression inside a contract predicate is a local of the
// statement expression, not an entity from outside the predicate, so it is
// not const-ified, and a lambda capturing it by reference may modify it.
// It is rejected ("cannot assign to a variable captured by copy in a
// non-mutable lambda").  When it is accepted, this XFAIL becomes an XPASS,
// the signal to close the bug.

void f() {
  contract_assert(({
    int z = 0;
    [&] { ++z; return true; }();
  }));
}

// expected-no-diagnostics
