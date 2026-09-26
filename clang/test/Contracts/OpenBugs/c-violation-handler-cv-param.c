// RUN: %clang_cc1 -fcontracts-p4299 -emit-obj -verify %s -o %t.o
// XFAIL: *

// OPEN BUG (CLANG-558 in this fork's open-issues/; GCC has it too): the
// replacement handler must be void(const contract_violation_t *) (D4299),
// but the check tests only that the pointee is const, so a
// "const volatile contract_violation_t *" parameter is accepted and the
// function is installed as the handler.
//
// Mirror: gcc/testsuite/gcc.dg/contracts/open-bug-c-violation-handler-cv-param.c,
// where it fails the same way.

#include <contracts.h>

void handle_contract_violation(const volatile contract_violation_t *cv) { // expected-error {{must have signature}}
  (void)cv;
}
