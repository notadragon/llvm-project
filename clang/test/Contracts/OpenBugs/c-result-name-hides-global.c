// RUN: %clang -fcontracts-p4299 -fcontract-evaluation-semantic=observe %libcxx_flags %s -o %t && %t

// Mirror of an open GCC bug (GCC-559 in that fork): GCC's C front end pushes
// the _Post result name into the function's outermost scope, so in the body
// it hides a file-scope variable of the same name and f returns the
// uninitialised result object.  Clang returns the global; this pins that.
//
// Mirror: gcc/testsuite/gcc.dg/contracts/open-bug-c-result-name-hides-global.c

#include <contracts.h>

static int handled = 0;
void handle_contract_violation(const contract_violation_t *cv) { ++handled; }

int r = 5;

int f(void) _Post(r: r > 0) { return r; }

int main(void) { return f() == 5 && handled == 0 ? 0 : 1; }
