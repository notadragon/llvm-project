// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4405 %libcxx_flags -O2 -S -emit-llvm -o %t.ll -Xclang -verify %s
// REQUIRES: contracts-libcxx
// XFAIL: *

// OPEN BUG (CLANG-909 in this fork's open-issues/; notadragon_wg21
// DECISIONS.md E195).  An analysis evaluation that is never reached is
// proven -- reaching no point is a proof -- but folding answers "always
// false" at once, before the proof shadow, which would find it never
// reached, is asked.  When both are proven, this XFAIL becomes an XPASS.
// (GCC mirror: g++.dg/contracts/cpp26/p4405-unreachable-O2.C, S5 and S6)

#include <contracts>
using namespace std::contracts::labels;

void g(int x) pre<always_prove>(x != 0);

void f2(int *p) {
  if (!p)
    return;
  if (p != nullptr)
    g(1);
  else
    g(0); // OK, never reached
}

void f4(int x) {
  if (x > 5)
    return;
  if (x > 10)
    contract_assert<always_prove>(false); // OK, never reached
}

// expected-no-diagnostics
