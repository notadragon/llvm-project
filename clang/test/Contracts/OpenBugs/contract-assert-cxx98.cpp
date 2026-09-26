// RUN: %clang_cc1 -std=c++98 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-503 in this fork's open-issues/): with -std=c++98
// -fcontracts, a contract_assert statement fails the parser's
// "Not a contract keyword?" assertion: Parser::getContractKeyword returns
// nullopt for anything below C++11 before it looks for kw_contract_assert.
// Whether the fix accepts the statement or diagnoses it, it must not crash;
// this test ignores the diagnostics and checks only that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-contract-assert-cxx98.C,
// an expected pass (GCC treats contract_assert as an identifier there).

void f(int x) { contract_assert(x > 0); }
