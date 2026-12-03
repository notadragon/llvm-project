// RUN: %clang -std=c23 -fcontracts-p4299 -fcontract-evaluation-semantic=observe %libcxx_flags %s -o %t.c.exe
// RUN: %t.c.exe > %t.c.txt
// RUN: %clang -std=c23 -fcontracts-p4299 -fcontract-evaluation-semantic=observe -c %s -o %t.o
// RUN: %clangxx %libcxx_flags %t.o -o %t.cxx.exe
// RUN: %t.cxx.exe > %t.cxx.txt
// RUN: diff %t.c.txt %t.cxx.txt
// RUN: FileCheck %s --input-file=%t.cxx.txt

// The contract-violation runtime is implemented twice: libcontracts, which a
// C program links, and libc++abi, which libc++ links and which hosts the C
// interface too for programs mixing C and C++.  The same C object reports the
// same violations through each -- linked as C, it gets libcontracts; linked
// by clang++ with libc++, libc++abi -- and its handler must see the same
// thing, field by field.
//
// No GCC mirror: GCC has one runtime.

#include <contracts.h>
#include <stdio.h>

void handle_contract_violation(const contract_violation_t *cv) {
  printf("%s|%s|%u|%d|%d|%d|%d\n", stdc_contract_violation_comment(cv),
         stdc_contract_violation_function(cv), stdc_contract_violation_line(cv),
         stdc_contract_violation_kind(cv), stdc_contract_violation_semantic(cv),
         stdc_contract_violation_detection_mode(cv),
         stdc_contract_violation_is_terminating(cv));
}

int f(int x) _Pre(x > 0) { return x; }

int main(void) {
  stdc_handle_observed_contract_violation_explicit("manual", "file.c", "fn", 7);
  __c_contract_check_observe("check", "file.c", "fn", 8, STDC_CONTRACT_ASSERT);
  f(0);
  return 0;
}

// CHECK: manual|fn|7|4|2|0|0
// CHECK-NEXT: check|fn|8|3|2|1|0
// CHECK-NEXT: x > 0|int f(int)|29|1|2|1|0

// REQUIRES: contracts-libcontracts
