// RUN: %clangxx -std=c++26 -fcontracts %libcxx_flags -fsyntax-only -Xclang -verify %s
// expected-no-diagnostics

// Mirror of an open GCC bug (GCC-525 in that fork): a non-const by-value
// parameter that is named but not odr-used in a postcondition -- a discarded
// `(void) x' operand, or a typeid operand of non-polymorphic type -- is fine.
// GCC rejects both in a function template.  Clang accepts them, in templates
// and not, and this pins that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-post-odr-use-template-shapes.C

#include <typeinfo>

bool f1(int x) post(((void)x, true)) { return true; }
bool f2(int x) post(typeid(x) == typeid(int)) { return true; }

template <class T> bool t1(T x) post(((void)x, true)) { return true; }
template <class T> bool t2(T x) post(typeid(x) == typeid(int)) { return true; }

bool u1 = t1(1);
bool u2 = t2(1);
