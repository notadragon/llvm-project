// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-512 in this fork's open-issues/; GCC is correct): the
// constant evaluator checks a function's contracts only in
// HandleFunctionCall, so a violated precondition or postcondition of a
// constexpr constructor is skipped during constant evaluation and the
// initializer is accepted.  The destructor shape is
// constexpr-dtor-contracts.cpp.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-constexpr-cdtor-contracts.C
// (expected pass).

struct S {
  int v;
  constexpr S(int x) pre(x > 0) : v(x) {} // expected-error {{contract failed during execution of constexpr function}}
};
constexpr S s(-1); // expected-error {{constexpr variable 's' must be initialized by a constant expression}} expected-note {{in call to}}

struct T {
  int v;
  constexpr T(int x) post(v == 99) : v(x) {} // expected-error {{contract failed during execution of constexpr function}}
};
constexpr T t(1); // expected-error {{constexpr variable 't' must be initialized by a constant expression}} expected-note {{in call to}}

constexpr S ok(1); // OK
