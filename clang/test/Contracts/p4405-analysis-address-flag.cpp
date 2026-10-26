// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4405 -fcontract-analysis-semantic=prove -fsyntax-only -verify %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4405 -fcontract-analysis-semantic=prove -fsyntax-only -Werror=contract-unanalyzed -verify=werror %s

// D4405 ("Taking the address of a function whose preconditions must be
// proven"): with -fcontract-analysis-semantic=prove and no label, every
// precondition allows a runtime semantic, which the callee evaluates as
// configured, so taking the address of the function is only a
// -Wcontract-unanalyzed warning -- an error only under -Werror, and
// nothing with -Wno-contract-unanalyzed (p4405-analysis-address-wno.cpp).
// A call through the pointer is not analyzed.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p4405-analysis-address-flag.C

int f(int x) pre(x > 0); // expected-note {{precondition here}} werror-note {{precondition here}}
int g(int x);

int use(int y) {
  int (*p)(int) = f; // expected-warning {{calls through the address of 'f' do not analyze its preconditions}} \
                     // werror-error {{calls through the address of 'f' do not analyze its preconditions}}
  int (*q)(int) = g;
  return p(y) + q(y);
}
