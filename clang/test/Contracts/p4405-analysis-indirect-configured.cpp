// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p4405 -O2 -fcontract-analysis-semantic=prove %libcxx_flags -S -emit-llvm -o /dev/null -Xclang -verify %s
// REQUIRES: contracts-libcxx

// D4405 ("Taking the address of a function whose preconditions must be
// proven", DECISIONS.md E144 (a)): under -fcontract-analysis-semantic=prove
// every precondition is analyzed with prove, but one without a label allows
// runtime semantics, so taking its address -- including binding it to the
// forwarding reference of std::invoke or std::function -- is only a
// -Wcontract-unanalyzed warning, and its calls through the pointer are still
// checked by the callee.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p4405-analysis-indirect-configured.C

#include <functional>

void fn(int x) pre(x > 0);  // expected-note 3 {{precondition here}}
void fq(int x);

void
use()
{
  std::invoke(fn, 1);  // expected-warning {{calls through the address of 'fn' do not analyze its preconditions}}
  std::function<void(int)> g = fn;  // expected-warning {{do not analyze}}
  void(*p) (int) = fn;  // expected-warning {{do not analyze}}
  std::invoke(fq, 1);
  fn(1);
  g(1);
  p(1);
}
