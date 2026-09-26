// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-519 in this fork's open-issues/; GCC is correct): the locus
// of a function's name is immediately after its complete declarator
// ([basic.scope.pdecl]), and the function-contract-specifier-seq follows the
// declarator, so a function can be named in its own contracts.  Clang
// parses the contracts (ParseDeclGroup) before the declaration is pushed on
// the scope chain: "use of undeclared identifier".  Member functions are
// fine (late-parsed).
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-self-name-in-own-contract.C
// (expected pass).

int rec(int x) pre(x == 0 || rec(x - 1) >= 0);
int rec2(int x) pre(x == 0 || rec2(x - 1) >= 0) { return x; }
constexpr int rec3(const int x) post(r : x == 0 || rec3(x - 1) == r - 1) { return x; }
static_assert(rec3(3) == 3);
