// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3400 -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-507 in this fork's open-issues/; GCC has it too): a
// labelled contract after a trailing return type that ends in a ptr-operator
// is rejected.  Parser::ParseTypeName skips the abstract declarator only when
// the contract keyword follows the type-specifiers directly; after `&' or `*'
// the declarator takes `pre<obs>' for a template-id.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-trailing-return-ptr-operator-label.C

struct obs_t { using assertion_control_object = obs_t; };
constexpr obs_t obs{};
int g;

auto f(int x) -> int& pre<obs>(x > 0) { return g; }
auto h(int x) -> int* pre<obs>(x > 0) { return &g; }
struct S {
  auto m(int x) -> const int& pre<obs>(x > 0) { return g; }
};

// Controls, already accepted.
auto c1(int x) -> int pre<obs>(x > 0) { return g; }
auto c2(int x) -> int& pre(x > 0) { return g; }
