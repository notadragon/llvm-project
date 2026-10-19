// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4405 -fcontract-evaluation-semantic=diagnose -emit-llvm-only -verify %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4405 -fcontract-evaluation-semantic=diagnose -emit-llvm-only -fexperimental-new-constant-interpreter -verify %s

// P4405: with diagnose for both constant evaluation and run time, the
// constant evaluation of a false predicate still does not fail; the only
// diagnostics are the warnings where the function's checks are emitted.
// Both constant evaluators.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p4405-constexpr-diagnose.C
// (a constexpr function is inline, and Clang emits -- and so diagnoses --
// one that is never emitted only when something calls it at run time: use()
// here; notadragon_wg21 DECISIONS.md E130)

constexpr int f(int x)
  pre(x > 0)                    // expected-warning {{contract assertion cannot be proven}}
{
  contract_assert(x > 0);       // expected-warning {{contract assertion cannot be proven}}
  return x;
}

static_assert(f(-1) == -1);

int use(int x) { return f(x); }
