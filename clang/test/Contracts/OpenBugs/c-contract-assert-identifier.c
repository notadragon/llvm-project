// RUN: %clang -std=c23 -fcontracts-p4299 -fsyntax-only -Xclang -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-503 in this fork's open-issues/): in C, `contract_assert'
// is an ordinary identifier -- D4299 spells the keyword _ContractAssert, and
// <stdcontracts.h> maps the lowercase name to it with a macro.  Clang makes
// it a keyword under -fcontracts-p4299, so the declaration is rejected and
// the call reaches ParseContractAssertStatement and fails the
// "Not a contract keyword?" assertion.
//
// Mirror: gcc/testsuite/gcc.dg/contracts/open-bug-c-contract-assert-identifier.c,
// an expected pass.

int contract_assert(int);

void f(int x) { contract_assert(x > 0); }
