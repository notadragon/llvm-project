// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -fsyntax-only -verify %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -fsyntax-only -verify %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -fsyntax-only -verify -fexperimental-new-constant-interpreter %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -fsyntax-only -verify -fexperimental-new-constant-interpreter %s

// The condition of a diagnose_if or enable_if attribute is evaluated
// speculatively, with the call's arguments: a contract violation met there is
// not reported, and the condition keeps its value, so the semantic does not
// decide whether the attribute applies (CLANG-929, E226).  Both constant
// evaluators.

constexpr int f(int x) pre(x > 0) { return x; }
void d(int x) __attribute__((diagnose_if(f(x), "", "warning")));
void g() { d(0); }

// f(0) is 0 under every semantic: the attribute does not fire.  With 5 it
// does.
void d2(int x) __attribute__((diagnose_if(f(x) == 5, "five", "warning"))); // expected-note {{from 'diagnose_if' attribute on 'd2'}}
void g2() { d2(5); } // expected-warning {{five}}

// The enable_if candidate is viable under every semantic.
constexpr int e(int x) __attribute__((enable_if(f(x) == 0, ""))) { return 1; }
constexpr int e(long) { return 2; }
static_assert(e(0) == 1);
