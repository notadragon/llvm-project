// RUN: %clang -### --target=x86_64-unknown-linux-gnu -fsanitize=address -fsanitize-semantic=address:quick_enforce -fcontracts-p3100 -c %s 2>&1 | FileCheck %s

// Mirror of an open GCC bug (GCC-565 in that fork): in C, GCC warns that
// -fsanitize-semantic= "has no effect without -fcontracts-p3100", and then
// rejects -fcontracts-p3100 for C.  Clang gives the same warning without
// -fcontracts-p3100, but accepts -fcontracts-p3100 in C and routes the
// sanitizer there, so the remedy is real; this pins that.
//
// Mirror: gcc/testsuite/gcc.dg/contracts/open-bug-sanitize-semantic-c-warning.c

// CHECK-NOT: warning:
// CHECK: "-cc1"{{.*}} "-fcontracts-p3100"{{.*}} "-fsanitize-semantic=address:quick_enforce"
// CHECK-NOT: warning:

int main(void) { return 0; }
