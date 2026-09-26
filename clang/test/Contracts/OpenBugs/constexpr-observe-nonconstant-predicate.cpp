// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-513 in this fork's open-issues/; GCC is correct): a
// predicate that is not a core constant expression in a manifestly
// constant-evaluated context is a contract violation ([basic.contract.eval]);
// under observe that is a diagnostic and evaluation continues.
// EvaluateContract instead fails the whole evaluation for every semantic, so
// each initializer below is a hard error ("must be initialized by a constant
// expression", "initialization of constant-initialized variable failed").
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-constexpr-observe-nonconstant-predicate.C
// (expected pass).

// expected-warning@* 1+ {{}}

int g(int x) { return x; } // not constexpr
constexpr int f(int x) pre(g(x) > 0) { return x; }
constexpr int y = f(1);
static_assert(y == 1);
constexpr int h(int x) { contract_assert(g(x) > 0); return x; }
constexpr int z = h(1);
int g2 = f(1); // constant-initialization recheck
