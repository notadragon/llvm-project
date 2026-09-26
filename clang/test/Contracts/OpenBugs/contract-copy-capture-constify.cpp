// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s

// Mirror of an open GCC bug (GCC-575 in that fork): in a contract_assert
// inside a mutable lambda, a name referring to a by-copy capture must be
// const -- the capture is a member of the closure object and a contract
// predicate constifies it (ruled in DECISIONS.md I2, "reject").  The GCC
// branch accepts every line; Clang rejects them.  This pins that.  (The
// message's "captured by reference" is wrong for a by-copy capture; the
// match below deliberately leaves that part out.)
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-contract-copy-capture-constify.C
// in the gnu_gcc fork, which is xfail.

void a(int x) { [=]() mutable { contract_assert(++x > 0); (void)x; }(); } // expected-error {{captured as const because it is inside a contract}}
void b(int x) { [x]() mutable { contract_assert(++x > 0); }(); }          // expected-error {{captured as const because it is inside a contract}}
void c(int x) { [y = x]() mutable { contract_assert(++y > 0); }(); }      // expected-error {{captured as const because it is inside a contract}}
void d() { int x = 0; [x]() mutable { contract_assert(++x > 0); }(); }    // expected-error {{captured as const because it is inside a contract}}
template <class T>
void e(T x) { [x]() mutable { contract_assert(++x > 0); }(); }            // expected-error {{captured as const because it is inside a contract}}
// expected-note@-1 {{while substituting into a lambda expression here}}
template void e(int); // expected-note {{in instantiation of}}
