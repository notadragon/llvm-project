// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// WATCH (CLANG-945 in this fork's open-issues/).  The result name is an
// lvalue of type const int here ([dcl.contract.res]), so a lambda capturing
// it by copy has a member of type const int, and decltype((r)) in the
// lambda's body is const int&.  It is int&.  When it is const int&, this
// XFAIL becomes an XPASS, the signal to close the bug.

int f() post(r : [r] {
  static_assert(__is_same(decltype((r)), const int &));
  return true;
}()) {
  return 1;
}

// expected-no-diagnostics
