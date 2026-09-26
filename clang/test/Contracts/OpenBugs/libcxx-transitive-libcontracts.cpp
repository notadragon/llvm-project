// RUN: %clangxx -std=c++17 %s %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-539 in this fork's open-issues/): libc++.so.1 has a
// DT_NEEDED on libcontracts.so.1 and no RUNPATH, the libc++.so linker script
// does not name libcontracts, and the driver adds -lcontracts only for a
// contracts compile.  The executable's DT_RUNPATH does not cover a
// dependency of a dependency, so a plain program without contracts fails to
// load.  (This also masks OpenBugs/retval-throwing-cleanup.cpp.)
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-libcxx-transitive-libcontracts.C
// (expected pass: libstdc++ has no libcontracts dependency).

#include <cstdio>

int main() { std::puts("hello"); }
