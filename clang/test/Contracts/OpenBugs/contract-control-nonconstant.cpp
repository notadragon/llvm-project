// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3400 -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-573 in this fork's open-issues/; GCC is correct): the
// operand of an assertion-control-expression is a constant-expression
// ([expr.contract.control], D3400R5; ruled in DECISIONS.md I8: follow the
// wording).  Clang accepts non-constant operands.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-contract-control-nonconstant.C
// (expected pass).

struct L { using assertion_control_object = L; int v; };

int g(int x) {
  L l{x};
  auto a = contract_control(l);      // expected-error {{constant expression}}
  auto b = contract_control(x + 1);  // expected-error {{constant expression}}
  return a.v + b;
}
