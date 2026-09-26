// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3400 -fsyntax-only -verify %s
// expected-no-diagnostics

// Mirror of an open GCC bug (GCC-580 in that fork): inside an
// assertion-control scope, qualified lookup considers a `using
// contract_control namespace' directive (ruled in DECISIONS.md I7), so
// pre<lib::l> finds lab::l.  GCC rejects these ("'l' is not a member of
// 'lib'").  Clang accepts them; this pins that, so that the fix for
// CLANG-505 (the directive must not count outside such scopes:
// contract-control-qualified-lookup.cpp, XFAIL) does not over-correct.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-contract-control-using-qualified.C
// in the gnu_gcc fork, which is xfail.

namespace lab { struct L { using assertion_control_object = L; }; constexpr L l{}; }
namespace lib { using contract_control namespace lab; }

void f1(int x) pre<lib::l>(x > 0);
auto v = [](int x) pre<lib::l>(x > 0) { return x; };
void f2(int x) { contract_assert<lib::l>(x > 0); }
