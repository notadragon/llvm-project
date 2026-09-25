// RUN: %clang -fcontracts-p4299 -fcontract-configuration-file=%S/c-dynamic-selection.json %libcxx_flags %s -o %t && %t

// Mirror of an open GCC bug (GCC-76 in that fork): GCC's C front end reads
// only the static semantic of a P3595 configuration entry and never calls its
// output.dynamic selector, and with no static semantic the contract silently
// becomes observe.  Clang calls the selector, and this pins that: the
// selector answers ignore, so it runs once and the handler never.
//
// Mirror: gcc/testsuite/gcc.dg/contracts/open-bug-c-dynamic-selection.c

#include <contracts.h>

static int calls = 0, handled = 0;
int open_bug_c_sel(void) { ++calls; return STDC_CONTRACT_IGNORE; }
void handle_contract_violation(const contract_violation_t *cv) { ++handled; }

int f(int x) _Pre(x > 0) { return x; }

int main(void) {
  f(-1);
  return calls == 1 && handled == 0 ? 0 : 1;
}
