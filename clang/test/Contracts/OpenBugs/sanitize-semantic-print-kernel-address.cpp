// RUN: %clang --target=x86_64-linux-gnu -c -fcontracts -fcontracts-p3100 \
// RUN:   -fsanitize=kernel-address -Xclang -fsanitize-semantic-print \
// RUN:   -o /dev/null %s 2>&1 | FileCheck --allow-empty %s

// Mirror of an open GCC bug (GCC-80 in that fork): GCC's
// -fsanitize-semantic-print gates the "address" line on SANITIZE_ADDRESS, a
// bit kernel-address shares, so a kernel-address compile prints an
// "address:" line for the user-space check, which is off.  Clang prints only
// a kernel-address line, and this pins that no "address:" line appears.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-sanitize-semantic-print-kernel-address.C

// CHECK-NOT: {{^}}address:

int main() { return 0; }
