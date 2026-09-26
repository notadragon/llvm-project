// RUN: %clangxx -std=c++26 -fcontracts %libcxx_flags -fsyntax-only -Xclang -verify %s
// XFAIL: *

// Watch test for an open bug, CLANG-29 in this repository's open-issues/: a
// deleted ::handle_contract_violation must be rejected (treated as if
// [dcl.fct.def.replace] said the handler shall not be deleted), with an error
// naming the handler.  Today Clang errors for the wrong reason: libc++'s
// <contracts> declares the handler first, so the definition gets "deleted
// definition must be first declaration" (CLANG-30).  Once CLANG-30 is fixed
// that error goes away and the declaration is accepted silently, so this
// stays XFAIL until CLANG-29 itself is fixed.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/deleted-violation-handler.C
// (GCC: "'::handle_contract_violation' cannot be deleted").

#include <contracts>

void handle_contract_violation(const std::contracts::contract_violation &) = delete;
// expected-error@-1 {{handle_contract_violation}}

int main() {}
