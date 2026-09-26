// RUN: %clang -fcontracts-p4299 -fsyntax-only -Xclang -verify %s
// expected-no-diagnostics

// Mirror of an open GCC bug (GCC-558 in that fork): GCC's C front end rejects
// a prototype with a contract specifier followed, in the same declaration,
// by a variable declarator ("a function-contract-specifier cannot appear on
// a declaration of non-function type", pointing at g's _Pre).  Clang accepts
// it; this pins that.
//
// Mirror: gcc/testsuite/gcc.dg/contracts/open-bug-c-multi-declarator.c

int g(int a) _Pre(a > 0), x;
int g(int a) { return a; }
