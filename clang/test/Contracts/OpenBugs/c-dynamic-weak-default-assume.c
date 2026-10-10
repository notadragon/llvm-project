// RUN: %clang -fcontracts-p4299 -fcontracts-allow-assume -fcontract-configuration-file=%S/dynamic-weak-default-assume.json %libcxx_flags %s -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-673 in this fork's open-issues/): the C form of
// dynamic-weak-default-assume.cpp, whose configuration file it shares.  With
// -fcontracts-allow-assume, a weak default selector for an assume default
// returns assume, which no selector may return, so the check reports an
// invalid selection as an enforced violation and the program terminates.
//
// Mirror: gcc/testsuite/gcc.dg/contracts/open-bug-c-dynamic-weak-default-assume.c
// (GCC-690), also xfailed.

#include <contracts.h>

static int violations;

void handle_contract_violation(const contract_violation_t *cv) {
  (void)cv;
  ++violations;
}

int f(int x) _Pre(x > 0) { return x; }

int main(void) {
  f(-1);
  return violations;
}

// REQUIRES: contracts-libcxx, native
