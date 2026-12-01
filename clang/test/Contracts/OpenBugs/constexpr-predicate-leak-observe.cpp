// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -fsyntax-only -verify=expected,observe -verify-ignore-unexpected=note %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -fsyntax-only -verify=expected,enforce -verify-ignore-unexpected=note %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=quick_enforce -fsyntax-only -verify=expected,enforce -verify-ignore-unexpected=note %s
// XFAIL: *

// WATCH (CLANG-928 in this fork's open-issues/).  A predicate that is not a
// core constant expression because it leaks an allocation is a contract
// violation in constant evaluation (notadragon_wg21 DECISIONS.md E232, with
// E8/E225): under observe it is warned about, the allocation is discarded
// with the predicate's other effects and the evaluation continues, so b is
// a constant; under enforce and quick_enforce it is an error.  Instead the
// allocation is reported as not deallocated and b is not a constant
// expression, with no contract diagnostic, under every semantic.  When the
// predicate is a violation, this XFAIL becomes an XPASS, the signal to
// close the bug.

constexpr int g(int x) pre(*new int(x) == x) { // observe-warning {{contract failed}} enforce-error {{contract failed}}
  return x;
}
constexpr int b = g(1); // enforce-error {{constexpr variable 'b' must be initialized by a constant expression}}
static_assert(b == 1); // enforce-error {{static assertion expression is not an integral constant expression}}
