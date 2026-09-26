// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-allow-assume -fcontract-evaluation-semantic=assume -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-570 in this fork's open-issues/; GCC is correct): under
// the assume semantic, constant evaluation evaluates the predicate, and a
// non-constant predicate makes the evaluation non-constant -- a silent
// substitution failure in the concept below.  Ruled in DECISIONS.md I5: the
// assertion is a violation if false, or ignored, never merely non-constant;
// a non-constant predicate cannot be a violation, so it is ignored.  The
// false-predicate shape is ce-assume-false-predicate.cpp.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-ce-assume-semantic.C
// (expected pass).

int g(int x) { return x; }
constexpr int h(int x) pre(g(x) > 0) { return x; }

constexpr int b = h(1);

template <int N> struct K {};
template <int V> concept CH = requires { typename K<h(V)>; };
static_assert(CH<1>);
