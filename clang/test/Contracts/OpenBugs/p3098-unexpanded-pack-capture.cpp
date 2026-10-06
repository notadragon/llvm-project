// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fcontract-evaluation-semantic=enforce -emit-llvm-only -verify %s
// XFAIL: *

// OPEN BUG (CLANG-630).  A P3098 postcondition capture naming a function
// parameter pack unexpanded (`post [xs]`) is not diagnosed in the template
// definition, as a lambda's `[xs]` is, and crashes when the template is
// instantiated (an assertion in ASTContext::getTypeInfoImpl, "should not see
// dependent types here").  When it is diagnosed, the XFAIL becomes an XPASS.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-p3098-unexpanded-pack-capture.C
// and open-bug-p3098-unexpanded-pack-capture-ice.C, which GCC fails too
// (GCC-638 there: undiagnosed, then an ICE).

template <class... T>
int p3(T... xs) post [xs] (true) { return 0; } // expected-error {{unexpanded parameter pack 'xs'}}

int main() { return p3(1, 2); }
