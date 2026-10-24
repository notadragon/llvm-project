// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3400 \
// RUN:   -fcontract-configuration-file=%S/p3595-dynamic-weak-default-compute.json \
// RUN:   %libcxx_flags -o %t && %t
// REQUIRES: contracts-libcxx, native
// XFAIL: *

// OPEN BUG (CLANG-837 in this fork's open-issues/): the weak default of a
// P3595 dynamic selector returns the semantic after the label's
// compute_semantic was applied, and the dynamic dispatch applies
// compute_semantic to the selector's value again, so a compute_semantic
// that is not idempotent is applied twice and the weak default does not
// reproduce the configured semantic's behaviour.  D3595R1: the weak
// version "returns the semantic specified for the output"; the returned
// semantic is then adjusted to the allowed set and passed through
// compute_semantic.
//
// The configuration selects enforce, with a selector this program does not
// define.  compute_semantic maps enforce to observe and observe to ignore.
// Statically the contract is evaluated with observe (the handler is called
// once and the program continues); with the weak default it must be too,
// but the weak default returns observe, which the dispatch takes to
// ignore, and the handler is never called.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p3595-dynamic-weak-default-compute.C
// in the gnu_gcc fork (GCC-906, fixed there).
#include <contracts>

using std::contracts::evaluation_semantic;

struct chain_t {
  using assertion_control_object = chain_t;
  constexpr evaluation_semantic compute_semantic(evaluation_semantic s) const {
    return s == evaluation_semantic::enforce   ? evaluation_semantic::observe
           : s == evaluation_semantic::observe ? evaluation_semantic::ignore
                                               : s;
  }
};
constexpr chain_t chain{};

static int handled;
static evaluation_semantic seen;

void handle_contract_violation(const std::contracts::contract_violation &v) {
  ++handled;
  seen = v.semantic();
}

void f(int x) pre<chain>(x > 0) {}

int main() {
  f(-1);
  if (handled != 1 || seen != evaluation_semantic::observe)
    __builtin_abort();
}
