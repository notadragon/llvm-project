// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4405 -triple x86_64-unknown-linux-gnu -fcontract-evaluation-semantic=diagnose -O0 -emit-llvm-only -verify %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4405 -triple x86_64-unknown-linux-gnu -fcontract-evaluation-semantic=diagnose -O2 -emit-llvm-only -verify %s
// REQUIRES: x86-registered-target
// XFAIL: *

// OPEN BUG (CLANG-830 in this fork's open-issues/): a P4405 diagnostic of
// an evaluation in a template instantiation names no instantiation.  Every
// P4405 diagnostic is issued by code generation -- at once at -O0, after
// the proof module at -O2 -- where Sema's instantiation stack is gone, so
// neither path prints the "in instantiation of ... requested here" notes a
// Sema diagnostic in f<6> would; the reader cannot tell which N the
// warning is about.  gnu_gcc prints the full backtrace on both paths
// (B1-GCC).  The notes expected here are Clang's usual ones; the file
// starts passing when they are emitted.
//
// GCC: gcc/testsuite/g++.dg/contracts/cpp26/p4405-shadow-template-context.C

int sink (int);

template <int N>
int f (int x)
{
  contract_assert (x > N);  // expected-warning {{contract assertion cannot be proven}}
  return sink (x);
}

template <int N>
int g (int x) { return f<N> (x); }  // expected-note {{in instantiation of function template specialization 'f<6>' requested here}}

int h (int x) { return g<6> (x); }  // expected-note {{in instantiation of function template specialization 'g<6>' requested here}}
