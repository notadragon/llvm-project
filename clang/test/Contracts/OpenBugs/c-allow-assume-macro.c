// RUN: %clang -fcontracts-p4299 -fcontracts-allow-assume -Werror=unused-command-line-argument -fsyntax-only %s
// XFAIL: *

// OPEN BUG (CLANG-481 in this fork's open-issues/; GCC has it too):
// -fcontracts-allow-assume is to be honoured in C (user ruling 2026-09-25),
// but Clang reports it as unused in a C compile and defines no
// __clang_contracts_allow_assume.
//
// Mirror: gcc/testsuite/gcc.dg/contracts/open-bug-c-allow-assume-macro.c

#include <contracts.h>

#ifndef __clang_contracts_allow_assume
#error "__clang_contracts_allow_assume not defined for C"
#endif

int f(int x) _Pre(x > 0) { return x; }
