// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 %libcxx_flags -fsyntax-only -Xclang -verify %s

// Mirror of an open GCC bug (GCC-73 in that fork): GCC reports a
// compute_semantic facet that is not usable in a constant expression at
// input_location -- for a contract_assert, the closing brace of the enclosing
// function -- rather than at the contract.  Clang reports it at the contract,
// and this pins that.  (The GCC test also covers a function-template
// precondition; Clang diagnoses that one eagerly at the declaration as well
// as on instantiation, so it is left out here.)
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-facet-constant-location.C

#include <contracts>

using std::contracts::evaluation_semantic;

struct L {
  using assertion_control_object = L;
  evaluation_semantic compute_semantic(evaluation_semantic s) const {
    return s;
  }
};
constexpr L l{};

void g() {
  // expected-error@+1 {{must be usable in a constant expression}}
  contract_assert<l>(true);
}
