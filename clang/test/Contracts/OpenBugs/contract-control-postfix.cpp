// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3400 -fsyntax-only -verify %s
// expected-no-diagnostics

// Expected pass accompanying an open bug (CLANG-573 in this fork's
// open-issues/): in the D3400R5 wording an assertion-control-expression is a
// postfix-expression alternative ([expr.post.general]), so member access may
// follow it directly (ruled in DECISIONS.md I8: follow the wording).  Clang
// and GCC both accept this; the test pins it so that the CLANG-573 fix
// (making the expression an lvalue of a materialized constexpr object) keeps
// the postfix placement.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-contract-control-postfix.C
// in the gnu_gcc fork (expected pass).

struct L { using assertion_control_object = L; int v; };
constexpr L make() { return L{3}; }

constexpr int q = contract_control(make()).v; // OK, a postfix-expression
static_assert(q == 3);
