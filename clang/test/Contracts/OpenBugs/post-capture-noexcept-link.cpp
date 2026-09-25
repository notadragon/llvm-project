// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3850 -fcontract-evaluation-semantic=noexcept_observe %libcxx_flags -o %t && %t

// Mirror of an open GCC bug (GCC-86 in that fork): GCC declares the entry
// point for a throwing postcondition capture initializer without its noexcept
// suffix under noexcept_observe/noexcept_enforce, so the program fails to
// link.  Clang links it, and this pins the behaviour too: the handler runs
// once with detection_mode::evaluation_exception and, under noexcept_observe,
// f returns.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-post-capture-noexcept-link.C

#include <contracts>

using std::contracts::contract_violation;
using std::contracts::detection_mode;

static int handled = 0;
static bool exception_mode = false;

int g(int x) { if (x) throw 1; return x; }
int f(int x) post [c = g(x)] (c == 0) { return x; }

void handle_contract_violation(const contract_violation &v) {
  ++handled;
  exception_mode = v.detection_mode() == detection_mode::evaluation_exception;
}

int main() {
  int r = f(1);
  return r == 1 && handled == 1 && exception_mode ? 0 : 1;
}
