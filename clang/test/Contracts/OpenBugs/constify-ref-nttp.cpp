// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-500 in this fork's open-issues/): a template parameter of
// reference type names a const lvalue in a contract predicate
// ([expr.prim.id.unqual]), but Sema::getContractConstification never
// considers a NonTypeTemplateParmDecl (nor the SubstNonTypeTemplateParmExpr
// that replaces it on instantiation), so ++R is accepted in a precondition
// and in a body contract_assert, before and after instantiation.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-constify-binding-ref-nttp.C,
// an expected pass.

template <int &R> void t1() pre(++R > 0) {}   // expected-error-re 1+ {{{{cannot assign to|read-only}}}}
template <int &R> void t2() {
  contract_assert(++R > 0);                   // expected-error-re 1+ {{{{cannot assign to|read-only}}}}
}

int g;
void use() {
  t1<g>();
  t2<g>();
}
