// RUN: %clang_cc1 -fcontracts-p4299 -fsyntax-only -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-35 in this fork's open-issues/; GCC has it too):
// <contracts.h> names evaluation semantics 1-4 only, but
// stdc_contract_violation_semantic() can return 5 (assume), 6
// (noexcept_observe) and 7 (noexcept_enforce) -- a handler shared with C++
// receives them.  The macro names are provisional (D4299 does not fix them)
// and follow the existing STDC_CONTRACT_* pattern.
//
// Mirror: gcc/testsuite/gcc.dg/contracts/open-bug-contracts-h-semantic-constants.c

#include <contracts.h>

_Static_assert(STDC_CONTRACT_ASSUME == 5, "assume");
_Static_assert(STDC_CONTRACT_NOEXCEPT_OBSERVE == 6, "noexcept_observe");
_Static_assert(STDC_CONTRACT_NOEXCEPT_ENFORCE == 7, "noexcept_enforce");
