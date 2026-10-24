// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4405 -fcontract-evaluation-semantic=prove -emit-llvm-only -verify %s

// P4405: a contract of a template is diagnosed where its check would be
// emitted, so once per instantiation; a template that is never instantiated
// is not diagnosed.  An inline function that is never emitted is not
// diagnosed either.  Each diagnostic is followed by its instantiation's
// note, as Sema's would be (CLANG-830).
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p4405-template.C (GCC
// diagnoses never-emitted inline functions; notadragon_wg21 DECISIONS.md
// E130)

template <typename T>
T f(T x)
  pre(x > 0)    // expected-error 2 {{contract assertion cannot be proven}}
{ return x; }

template <typename T>
T never(T x)
  pre(x > 0)
{ return x; }

inline int unused_inline(int x) pre(x > 0) { return x; }

int g() {
  int a = f(1);     // expected-note {{in instantiation of function template specialization 'f<int>' requested here}}
  long b = f(2L);   // expected-note {{in instantiation of function template specialization 'f<long>' requested here}}
  return a + (int)b;
}
