// RUN: %clang -### --target=x86_64-unknown-linux-gnu -std=c23 -fcontracts-p4299 -fno-contracts-p4299 %s 2>&1 | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-54 in this fork's open-issues/; the C++ shape is
// fno-contracts-subflag-driver.cpp): the Gnu toolchain's link step asks
// hasArg(OPT_fcontracts_p4299), so -fcontracts-p4299 -fno-contracts-p4299
// still links -lcontracts although C contracts are off (cc1 correctly gets
// no -fcontracts-p4299).
//
// No GCC mirror: GCC's C driver gets this right (no -lcontracts), and the
// link line is the only observable, which a DejaGnu test cannot inspect.

// CHECK-NOT: "-lcontracts"

int main(void) { return 0; }
