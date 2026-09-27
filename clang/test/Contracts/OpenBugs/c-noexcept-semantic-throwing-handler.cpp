// RUN: rm -rf %t && split-file %s %t
// RUN: %clang -std=c23 -fexceptions -fcontracts-p4299 -fcontracts-p4298 -fcontract-evaluation-semantic=noexcept_observe %libcxx_flags -c %t/f.c -o %t/f.o
// RUN: %clangxx -std=c++26 -fcontracts %libcxx_flags %t/main.cpp %t/f.o -o %t/a
// RUN: not --crash %t/a
// XFAIL: *

// OPEN BUG (CLANG-604 in this fork's open-issues/; GCC is correct): a noexcept
// semantic in C must terminate when the violation handler throws.  Clang's C
// code generation reports it through __dispatch_with_override_core, which
// has no terminate-on-throw barrier, so the exception escapes to the C++
// caller's catch.
//
// No GCC mirror: a mixed C/C++ link does not fit a DejaGnu test.

//--- f.c
int f(int x) _Pre(x > 0) { return x; }

//--- main.cpp
#include <contracts>
extern "C" int f(int);
void handle_contract_violation(const std::contracts::contract_violation &) {
  throw 1;
}
int main() {
  try {
    f(0);
  } catch (int) {
    return 0; // the exception escaped a noexcept semantic
  }
  return 0;
}
