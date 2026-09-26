// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontracts-p4298 \
// RUN:   -fsanitize=memory -fsanitize-semantic=memory:noexcept_observe \
// RUN:   %libcxx_flags -o %t && %t 2>&1 | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-531 in this fork's open-issues/): an uninitialized-memory
// use detected by an MSan interceptor (here write) prints the stock
// "Uninitialized bytes in ..." line before the routed handler runs; on the
// routed path the handler owns all output.
//
// No GCC mirror: GCC has no MSan.

#include <contracts>
#include <cstdio>
#include <fcntl.h>
#include <unistd.h>

void handle_contract_violation(const std::contracts::contract_violation &) {
  std::fprintf(stderr, "handler\n");
}

int main() {
  int fd = open("/dev/null", O_WRONLY);
  char buf[4];
  (void)!write(fd, buf, sizeof buf); // interceptor-detected UMR
  std::fprintf(stderr, "survived\n");
  return 0;
}

// CHECK-NOT: Uninitialized bytes
// CHECK: handler
// CHECK: survived
