// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4405 -triple x86_64-unknown-linux-gnu -O2 -fmerge-functions -fno-contracts-prove-assume -fcontract-evaluation-semantic=diagnose -Wno-contract-unproven -emit-llvm -o %t.shadow.ll %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4405 -triple x86_64-unknown-linux-gnu -O2 -fmerge-functions -fcontract-evaluation-semantic=ignore -emit-llvm -o %t.ignore.ll %s
// RUN: diff %t.shadow.ll %t.ignore.ll
// REQUIRES: x86-registered-target
// XFAIL: *

// WATCH (CLANG-912 in this fork's open-issues/).  P4405 proof shadow under
// -fmerge-functions: check, which only the predicate of f's assertion calls
// (so only f's shadow), has the body of r.  Compiling with the shadow crashes
// in the proof-shadow decision (an assertion in GlobalValue::isDeclaration
// reached from decideShadows); with -fno-contracts-prove-shadow or ignore it
// compiles.  The IR should be what it is with every evaluation ignore.  When
// the crash is fixed, this XFAIL becomes an XPASS.  The control without
// -fmerge-functions is p4405-shadow-same-code-icf.cpp.

extern int sink(int);

__attribute__((noinline)) static int check(int x) {
  return sink(x) + sink(x * 2) + sink(x * 3);
}

__attribute__((noinline)) int r(int x) {
  return sink(x) + sink(x * 2) + sink(x * 3);
}

int f(int n) {
  contract_assert(check(n) > 0);
  return r(n);
}
