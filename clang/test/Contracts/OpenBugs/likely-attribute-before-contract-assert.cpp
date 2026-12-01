// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// WATCH (CLANG-938 in this fork's open-issues/).  An assertion statement is
// a statement, so an attribute-specifier-seq may precede it ([stmt.pre]);
// [[likely]] applies to it like to any statement.  It is rejected ("an
// attribute list cannot appear here").  When it is accepted, this XFAIL
// becomes an XPASS, the signal to close the bug.

void f(int x) {
  [[likely]] contract_assert(x > 0);
}
void g(int x) {
  if (x)
    [[unlikely]] contract_assert(x > 1);
}

// expected-no-diagnostics
