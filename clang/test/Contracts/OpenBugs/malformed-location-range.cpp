// RUN: not %clang_cc1 -std=c++26 -fcontracts \
// RUN:   -fcontract-configuration-file=%S/malformed-location-range.json \
// RUN:   -fsyntax-only %s 2>&1 | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-60 in this fork's open-issues/): a malformed line range in
// a P3595 "location" match criterion must be diagnosed and its entry skipped,
// as GCC does.  Clang's parseLocationString silently coerces it instead:
// "10x" becomes line 0, "1-2z" the empty range 1-0, and "5-" line 5, and the
// entry is kept.  The expected-pass test that pins today's silence,
// Contracts/p3595-config-location-error.cpp, needs its expectation flipped
// when this is fixed.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-malformed-location-range.C

// CHECK: error: {{.*}}malformed line range 'err.cpp:10x'
// CHECK: error: {{.*}}malformed line range 'err.cpp:1-2z'
// CHECK: error: {{.*}}malformed line range 'err.cpp:5-'

int f(int x) { return x; }
