// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4405 -fcontract-evaluation-semantic=observe %libcxx_flags -O2 -S -emit-llvm -o %t.ll -Xclang -verify %s
// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4405 -fcontract-evaluation-semantic=ignore %libcxx_flags -O2 -S -emit-llvm -o %t.ll -Xclang -verify %s
// REQUIRES: contracts-libcxx
// XFAIL: *

// OPEN BUG (CLANG-911 in this fork's open-issues/; notadragon_wg21
// DECISIONS.md E196 item 2, E199).  An observe or ignore evaluation is a
// premise that makes a later proof conditional, and a conditional proof is
// not diagnosed (D4405R0 Section 4.5).  Clang's proof shadow takes such a
// premise only from the assertions it emits itself
// (CodeGenFunction::emitContractShadowAssumption, in a shadow only); a
// callee it inlines is the real function, whose code holds nothing for an
// observe or ignore evaluation, so h1 and h3 are diagnosed, while h2,
// whose premise is in its own body, is proven (conditionally).  Reduced
// from D4405R0-implexample-bindels-expected (the call of value() in its
// else branch).  When h1 and h3 are proven under both semantics, this
// XFAIL becomes an XPASS, the signal to close the bug.
// (GCC mirror: g++.dg/contracts/cpp26/open-bug-p4405-shadow-inlined-premise.C)

#include <contracts>
using namespace std::contracts::labels;

int idx(int x) post(r : r == 0) { return x; }
void h1(int x) {
  int i = idx(x);
  contract_assert<prove>(i == 0); // OK, conditional
}

void h2(int x) {
  contract_assert(x == 0);
  contract_assert<prove>(x == 0); // OK, conditional
}

inline int idx2(int x) {
  contract_assert(x == 0);
  return x;
}
void h3(int x) {
  int i = idx2(x);
  contract_assert<prove>(i == 0); // OK, conditional
}

// expected-no-diagnostics
