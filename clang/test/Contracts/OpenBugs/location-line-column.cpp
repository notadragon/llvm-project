// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-configuration-file=%S/location-line-column.json %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-557 in this fork's open-issues/; GCC has it too): P3595
// admits "location": "filename: line: column".  Clang splits the string at
// the last ':', so "location-line-column.cpp:27:15" is read as file
// "location-line-column.cpp:27", line 15, which never matches, and nothing is
// diagnosed.  Once fixed, the entry matches f's precondition (line 27,
// column 15, the column both compilers report for it) and turns it off.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-location-line-column.C,
// where it fails the same way.

#include <contracts>
#include <cstdlib>

void handle_contract_violation(const std::contracts::contract_violation &) {
  std::abort(); // the entry did not match
}

//
//
//
//
// Keep f on line 27, with "pre" at column 15; the .json names both.

int f(int x)  pre(x > 0) { return x; }

int main() { return f(-1) == -1 ? 0 : 1; }
