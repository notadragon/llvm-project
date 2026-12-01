// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// WATCH (CLANG-946 in this fork's open-issues/).  A generic lambda that
// copy-captures the result name, inside the postcondition of a lambda with
// a deduced return type, crashes when the generic lambda's call operator is
// instantiated (LocalInstantiationScope::findInstantiationOf: "declaration
// not instantiated in this scope").  The program is valid.  When it is
// accepted, this XFAIL becomes an XPASS, the signal to close the bug.

auto lam = [](const int v) post(r : [r](auto q) { return r == q; }(v)) {
  return v;
};
int use() { return lam(1); }

// expected-no-diagnostics
