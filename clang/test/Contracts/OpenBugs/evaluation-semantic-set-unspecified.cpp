// RUN: %clangxx -std=c++26 -fcontracts %libcxx_flags -fsyntax-only -Xclang -verify %s
// expected-no-diagnostics

// Mirror of an open GCC bug (GCC-84 in that fork): libstdc++'s
// evaluation_semantic_set maps a semantic to bit (s - 1), so
// evaluation_semantic::unspecified (0) shifts by 0xFFFFFFFF and is a hard
// error in constant evaluation.  libc++ maps s to bit s, so Clang accepts
// this, and this pins that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-evaluation-semantic-set-unspecified.C

#include <contracts>

using std::contracts::evaluation_semantic;
using std::contracts::evaluation_semantic_set;

constexpr evaluation_semantic_set s(evaluation_semantic::unspecified);
static_assert(
    !evaluation_semantic_set::all().contains(evaluation_semantic::unspecified));
