// RUN: rm -rf %t
// RUN: split-file %s %t
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=ignore -x c++-header -emit-pch -o %t/h.pch %t/h.h
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -include-pch %t/h.pch -fsyntax-only -verify %t/m.cpp

// Mirror of an open GCC bug (GCC-510 in that fork): a precompiled header's
// contract evaluation semantic silently overrides the translation unit's --
// GCC resolves the semantic when it parses the header and the PCH validity
// check does not cover the contract flags.  Clang uses the TU's flag, here
// enforce, so the violated precondition is diagnosed in constant evaluation.
// This pins that.
//
// Mirror: gcc/testsuite/g++.dg/pch/open-bug-contract-semantic-mismatch.C in the
// gnu_gcc fork, which is xfail.

//--- h.h
constexpr int f(int x) pre(x > 0) { return x; }

//--- m.cpp
// expected-error@*:* {{contract failed during execution of constexpr function}}
constexpr int v = f(-1); // expected-error {{constexpr variable 'v' must be initialized by a constant expression}} expected-note {{in call to}}
