// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fcontract-evaluation-semantic=enforce -emit-llvm-only -verify %s

// A P3098 postcondition capture naming a function parameter pack unexpanded
// (`post [xs]`), or an init-capture that is not a pack whose initializer
// names one (`post [y = xs]`), is diagnosed in the template definition, as a
// lambda's `[xs]` and `[y = xs]` are.  The instantiation then has no capture
// and compiles.  The expanded forms are in p3098-unexpanded-pack-predicate.cpp.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p3098-unexpanded-pack-capture.C
// and p3098-unexpanded-pack-capture-inst.C.

template <class... T>
int p3(T... xs) post [xs] (true) { return 0; } // expected-error {{initializer contains unexpanded parameter pack 'xs'}}

template <class... T>
int p4(T... xs) post [y = xs] (true) { return 0; } // expected-error {{initializer contains unexpanded parameter pack 'xs'}}

// The same on a declaration, whose contracts are parsed with it.
template <class... T>
int d3(T... xs) post [xs] (true); // expected-error {{initializer contains unexpanded parameter pack 'xs'}}
template <class... T>
int d5(T... xs) post [...y = xs] (y > 0); // expected-error {{expression contains unexpanded parameter pack 'y'}}

int main() { return p3(1, 2) + p4(1, 2); }
