// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p4405 -fcontract-evaluation-semantic=diagnose %libcxx_flags -o %t -Xclang -verify
// RUN: %t

// P4405 stage 2: folding never evaluates the predicate at run time and
// never proves one whose side effects it would have to drop: a predicate
// that is true whatever its operand's side effects is still not proven,
// and none of them run.  A proven predicate emits nothing either.  diagnose
// is used so that the program links and runs.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p4405-fold-not-evaluated.C
// (GCC folds x == x, Clang does not; Clang proves x > 0 || true instead,
// which has no side effects)

#include <contracts>

static int evaluated, violations;
bool touch() { ++evaluated; return false; }

void handle_contract_violation(const std::contracts::contract_violation &) {
  ++violations;
}

int f(int x)
  pre(touch() || true)          // expected-warning {{contract assertion cannot be proven}}
  pre(x == x)                   // expected-warning {{contract assertion cannot be proven}} \
                                // expected-warning {{self-comparison always evaluates to true}}
  pre(x > 0 || true)            // proven
  post(r: (touch(), true))      // expected-warning {{contract assertion cannot be proven}}
{
  contract_assert(touch() && false); // expected-warning {{contract assertion cannot be proven}}
  contract_assert(false);       // expected-warning {{contract predicate is always false}}
  contract_assert(true);        // proven
  return x;
}

int main() {
  f(1);
  if (evaluated != 0 || violations != 0)
    __builtin_abort();
}
