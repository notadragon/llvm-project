// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fsyntax-only -verify %s

// Mirror of an open GCC bug (GCC-211 in that fork): a postcondition capture
// must be copy-initializable from the parameter, and a capture that is not
// must be diagnosed on any declaration.  GCC diagnoses it only when the
// function is defined.  Clang rejects it on a non-defining declaration too,
// and this pins that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-noncopyable-capture-on-declaration.C

struct NC { NC(int) {} NC(const NC &) = delete; }; // expected-note 2 {{explicitly marked deleted here}}

int f(NC p) post [p] (true);     // expected-error {{call to deleted constructor of 'NC'}}
int g(NC p) post [q = p] (true); // expected-error {{call to deleted constructor of 'NC'}}
