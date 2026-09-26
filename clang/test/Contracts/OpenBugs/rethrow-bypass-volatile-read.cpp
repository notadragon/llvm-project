// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe %libcxx_flags -O0 -S -emit-llvm -o - | FileCheck %s
// XFAIL: *

// OPEN BUG (CLANG-490 in this fork's open-issues/): the rethrowing-local-handler
// bypass treats a read of a volatile object as pure.  A volatile access is
// observable behaviour ([intro.abstract]), so the handler below -- `touched;
// throw;' -- must run, and the predicate's call to boom () must stay inside
// an EH region (an invoke).  The bypass emits it as a plain call.  The read
// cannot be seen from inside the program, hence an IR check.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-rethrow-bypass-volatile-read.C,
// an expected pass: GCC keeps the catch.

#include <contracts>

using std::contracts::contract_violation;
using std::contracts::detection_mode;

volatile int touched = 0;

struct rethrowing_t {
  using assertion_control_object = rethrowing_t;
  void handle_contract_violation(const contract_violation &v) const {
    if (v.detection_mode() == detection_mode::evaluation_exception) {
      touched;
      throw;
    }
  }
};
constexpr rethrowing_t rethrowing{};

bool boom() { throw 42; }
int f(int i) pre<rethrowing>(boom()) { return i; }

// CHECK-LABEL: define {{.*}}@_Z1fi(
// CHECK: invoke {{.*}}@_Z4boomv()
