// RUN: %clang_cc1 -fcontracts -std=c++26 -Wvla -fsyntax-only -verify -DEXPECTED=2 %s
// RUN: %clang_cc1 -fcontracts -std=c++26 -Wvla -fsyntax-only -verify -DEXPECTED=2 -fcontract-evaluation-semantic=observe %s
// RUN: %clang_cc1 -fcontracts -std=c++26 -Wvla -fsyntax-only -verify -DEXPECTED=2 -fcontract-evaluation-semantic=quick_enforce %s
// RUN: %clang_cc1 -fcontracts -std=c++26 -Wvla -fsyntax-only -verify -DEXPECTED=1 -fcontract-evaluation-semantic=ignore %s
// expected-no-diagnostics

// [basic.contract.eval] - Example #1: the array bound depends on the
// evaluation semantic of the contract_assert.  An evaluated assertion
// increments i (enforce, observe, quick_enforce: 2); an ignored one does not
// (ignore: 1).  Either way the bound is a constant expression, so -Wvla stays
// quiet.
// (GCC mirror: g++.dg/contracts/cpp26/basic-contract-eval-example-enforce.C
// and basic-contract-eval-example-ignore.C)
constexpr int f(int i) {
  contract_assert((++const_cast<int &>(i), true));
  return i;
}
inline void g() {
  int a[f(1)]; // size dependent on the evaluation semantic of contract_assert above
  static_assert(sizeof(a) == EXPECTED * sizeof(int));
}
static_assert(f(1) == EXPECTED);
