// REQUIRES: contracts-libcxx
// RUN: %clangxx -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe %libcxx_flags -fsyntax-only -Xclang -verify %s
// XFAIL: *

// OPEN BUG (CLANG-877 in this fork's open-issues/).
//
// A constexpr or consteval ::handle_contract_violation is implicitly inline
// ([dcl.constexpr]), so it cannot replace the violation handler
// ([dcl.fct.def.replace]) and must be diagnosed like the explicit inline.
// Clang accepts both, so the expected errors are missing.  When it is
// fixed the XFAIL becomes an XPASS, which lit reports.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/pr128202.C and
// violation-handler-constexpr.C

#include <contracts>

using std::contracts::contract_violation;

consteval void handle_contract_violation(const contract_violation &) {} // expected-error {{'::handle_contract_violation' must not be declared 'inline'}}

namespace N {
constexpr void handle_contract_violation(const contract_violation &) {} // OK, not the global handler
}

int main() { contract_assert(false); }
