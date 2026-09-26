// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-512 in this fork's open-issues/; GCC is correct): the
// constant evaluator checks a function's contracts only in
// HandleFunctionCall, so a violated precondition of a constexpr destructor,
// run when a local goes out of scope during constant evaluation, is skipped
// and the static_assert passes.  The constructor shapes are
// constexpr-ctor-contracts.cpp.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-constexpr-cdtor-contracts.C
// (expected pass).

struct U {
  int v = 1;
  constexpr ~U() pre(v == 99) {} // expected-error {{contract failed during execution of constexpr function}}
};
constexpr bool fu() { U u; return true; } // expected-note 0+ {{}}
static_assert(fu()); // expected-error {{static assertion expression is not an integral constant expression}} expected-note 0+ {{}}
