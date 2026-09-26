// RUN: %clang -### --target=x86_64-unknown-linux-gnu -std=c++26 -fcontracts-p3850 -fno-contracts-p3400 -c %s 2>&1 | FileCheck %s
// RUN: %clang --target=x86_64-unknown-linux-gnu -std=c++26 -fcontracts-p3850 -fno-contracts-p3400 -fsyntax-only -Xclang -verify %s
// XFAIL: *

// OPEN BUG (CLANG-521 in this fork's open-issues/; GCC is correct): the
// driver renders the per-paper sub-flags with addOptInFlag, which forwards
// only the positive form, so -fcontracts-p3850 -fno-contracts-p3400 reaches
// cc1 as -fcontracts-p3850 alone and P3400 is on.  (SanitizerArgs does honour
// -fno-contracts-p3100 against the umbrella, so for P3100 the driver and cc1
// disagree about whether routing is on.)  The cc1 half is
// umbrella-fno-subflag.cpp.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-umbrella-fno-subflag.C
// (expected pass).

// CHECK: "-fno-contracts-p3400"

struct L { using assertion_control_object = L; };
constexpr L lbl{};
int f(int x) pre<lbl>(x > 0) { return x; } // expected-error {{assertion-control labels require '-fcontracts-p3400'}}
