// RUN: %clangxx %s -fsanitize=integer-divide-by-zero -ffile-prefix-map=/src=/mapped %libcxx_flags -o %t
// RUN: %t 2>&1 | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-881 in this fork's bug-reports/).  Stock Clang 18 to
// trunk.
//
// -ffile-prefix-map remaps __FILE__ but not the filename in a UBSan
// report, which keeps the unmapped path.  The #line directive gives the
// file a fixed name to map.  When the report is remapped, this XFAIL
// becomes an XPASS, the signal to close the bug.
// (GCC mirror: c-c++-common/ubsan/file-prefix-map-1.c.)

#include <cstdio>

#line 1 "/src/repro.cpp"
int main() {
  volatile int a = 1, b = 0;
  std::fprintf(stderr, "__FILE__ is %s\n", __FILE__);
  (void)(a / b);
  return 0;
}

// CHECK: __FILE__ is /mapped/repro.cpp
// CHECK: /mapped/repro.cpp:{{[0-9]+}}:{{[0-9]+}}: runtime error: division by zero
