// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4405 -fcontract-evaluation-semantic=prove -fcontract-analysis-semantic=diagnose -emit-llvm-only -verify %s

// D4405, step 2: a configured runtime prove beats a configured analysis
// diagnose -- the analysis evaluation takes the stronger, prove.
//
// The analysis evaluation of a precondition is not yet placed at each call
// (CLANG-846): until it is, an analysis prove or diagnose is diagnosed where
// the precondition's check would be, in the function, as in gnu_gcc's
// version of this test at 15deb8acc13.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p4405-analysis-flag-stronger-2.C

int f(int x)
  pre(x > 0)                    // expected-error {{contract assertion cannot be proven}}
  post(r: r > 0)                // expected-error {{contract assertion cannot be proven}}
{
  contract_assert(x != 3);      // expected-error {{contract assertion cannot be proven}}
  return x;
}

int use(int y) {
  return f(y);
}
