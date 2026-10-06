// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -fsyntax-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-629).  In a contract predicate, a by-copy capture made by
// a mutable lambda that is itself inside a lambda in the predicate names the
// inner closure's member, whose type is the captured entity's (int), so it
// can be modified ([expr.prim.id.unqual]: the capture rule applies before
// constification; notadragon_wg21 DECISIONS.md E32).  Clang rejects it
// ("cannot assign to a variable captured by reference which was captured as
// const"), and ../lambda-capture-scope-diagnostics.cpp (namespace
// ConstificationContext, the third contract_assert) enshrines that error --
// the fix flips it to `// ok`.  A namespace-scope variable is not captured,
// so it stays const and stays an error.  When this passes, the XFAIL
// becomes an XPASS.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-nested-copy-capture-in-predicate.C,
// which GCC fails too (GCC-636 there).

int f(int p)
  pre([&] { return [=]() mutable { return ++p; }(); }() > 0) { // ok
  int q = 1;
  contract_assert([&] { return [=]() mutable { return ++q; }(); }() > 0); // ok
  return 0;
}

int g;
void h() {
  contract_assert([&] { return [=]() mutable { return ++g; }(); }() > 0); // expected-error {{cannot assign to variable 'g' because it is considered 'const' inside of a contract}}
}
