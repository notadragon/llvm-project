// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3097 -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-515 in this fork's open-issues/; GCC is correct): under
// P3097 a virtual call checks the contracts of the statically named function
// (the interface) as well as the final overrider's.  At run time Clang does;
// in constant evaluation HandleFunctionCall evaluates only the devirtualized
// callee's contracts, so B::f's violated precondition is skipped.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-constexpr-virtual-interface-pre.C
// (expected pass).

struct B { constexpr virtual int f(int x) pre(x > 0) { return x; } }; // expected-error {{contract failed during execution of constexpr function}}
struct D : B { constexpr int f(int x) override { return x; } };
constexpr int t() { D d; B &b = d; return b.f(-1); } // expected-note 0+ {{}}
constexpr int v = t(); // expected-error {{constexpr variable 'v' must be initialized by a constant expression}} expected-note 0+ {{}}
