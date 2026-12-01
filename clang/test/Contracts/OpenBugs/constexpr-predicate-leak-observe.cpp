// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -fsyntax-only -verify -verify-ignore-unexpected=note %s
// XFAIL: *

// WATCH (CLANG-928 in this fork's open-issues/).  A predicate that is not a
// core constant expression because it leaks an allocation is a contract
// violation in constant evaluation: under observe it is warned about and the
// evaluation continues, so b is a constant (DECISIONS.md E8/E225's model).
// Instead the allocation is reported as not deallocated and b is not a
// constant expression, with no contract warning.  When b is a constant and
// the predicate warned about, this XFAIL becomes an XPASS, the signal to
// close the bug.

constexpr int g(int x) pre(*new int(x) == x) { // expected-warning {{contract failed}}
  return x;
}
constexpr int b = g(1);
static_assert(b == 1);
