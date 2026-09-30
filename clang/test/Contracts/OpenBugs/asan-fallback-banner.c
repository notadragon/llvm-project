// RUN: %clang -std=c23 -g -fsanitize=address -fsanitize-recover=address \
// RUN:   -fcontracts-p3100 -fcontracts-p4298 %s -o %t && not %t 2>&1 | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-142).  Not reachable on GCC, whose driver links the
// contracts runtime for -fcontracts-p3100 in C.
//
// C with -fcontracts-p3100 but without -fcontracts-p4299 routes the address
// check (the descriptor is emitted) but links no contracts runtime, so the
// report falls back to the stock one -- which has lost its first line, the
// "=====" banner, because the routed path suppresses it before learning that
// no handler is linked.

#include <stdlib.h>

int main(void) {
  int *p = malloc(4 * sizeof(int));
  int v = p[4];
  free(p);
  return v;
}

// CHECK: {{^=+$}}
// CHECK-NEXT: ERROR: AddressSanitizer: heap-buffer-overflow
