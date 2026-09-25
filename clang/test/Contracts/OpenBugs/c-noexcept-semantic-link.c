// RUN: %clang -std=c23 -fcontracts-p4299 -fcontracts-p4298 -fcontract-evaluation-semantic=noexcept_observe %libcxx_flags %s -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-477 in this fork's open-issues/): a noexcept_* semantic in C
// makes codegen call __cxa_contract_violation_pre_noexcept_observe_pf_noexcept,
// which no library defines, so the link fails.
//
// Mirror: gcc/testsuite/gcc.dg/contracts/open-bug-c-noexcept-semantic-link.c
// (passes: GCC ignores -fcontracts-p4298 in C).

int f(int x) _Pre(x > 0) { return x; }

int main(void) { return f(1) - 1; }
