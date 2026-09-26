// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-allow-assume -fcontract-evaluation-semantic=assume -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-570 in this fork's open-issues/; GCC is correct): under
// the assume semantic, constant evaluation evaluates the predicate, and a
// false predicate makes the evaluation non-constant -- a silent substitution
// failure in the concept below.  Ruled in DECISIONS.md I5: the assertion is
// a violation if false, or ignored, never merely non-constant.  This file is
// written to the ignore reading (GCC's behaviour, and P3100's "potentially
// evaluated, but not evaluated"); if the fix instead diagnoses a false
// assumption as a violation, change the expectations to that diagnostic
// (and no silent concept failure).
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-ce-assume-semantic.C
// (expected pass).

constexpr int f(int x) pre(x > 0) { return x; }

constexpr int a = f(-1);

template <int N> struct K {};
template <int V> concept CF = requires { typename K<f(V)>; };
static_assert(CF<-1>);
