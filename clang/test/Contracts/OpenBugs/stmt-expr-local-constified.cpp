// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-509 in this fork's open-issues/): a variable declared inside
// a GNU statement expression in a contract predicate is declared inside the
// contract, so it is not const ([expr.prim.id.unqual]).
// Sema::getContractConstification's DeclContext proxy sees the enclosing
// function as its context (a statement expression opens no DeclContext) and
// constifies it.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-stmt-expr-local-constified.C,
// an expected pass.

void f() { contract_assert(__extension__({ int i = 0; ++i; }) > 0); }
