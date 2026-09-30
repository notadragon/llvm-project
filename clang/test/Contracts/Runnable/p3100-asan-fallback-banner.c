// RUN: %clang -std=c23 -g -fsanitize=address -fsanitize-recover=address \
// RUN:   -fcontracts-p3100 -fcontracts-p4298 %s -o %t && not %t 2>&1 | FileCheck %s

// C with -fcontracts-p3100 but without -fcontracts-p4299 routes the address
// check (the descriptor is emitted) but links no contracts runtime, so the
// report falls back to the stock one.  That report must be whole: its first
// line, the "=====" banner, is printed only once the runtime knows no
// handler is linked.  (GCC links the contracts runtime for -fcontracts-p3100
// in C, so this fallback is not reachable there.)

#include <stdlib.h>

int main(void) {
  int *p = malloc(4 * sizeof(int));
  int v = p[4];
  free(p);
  return v;
}

// CHECK: {{^=+$}}
// CHECK-NEXT: ERROR: AddressSanitizer: heap-buffer-overflow
