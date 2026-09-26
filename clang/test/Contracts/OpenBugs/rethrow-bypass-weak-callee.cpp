// RUN: %clangxx -std=c++26 %s -DSECOND_TU -c -o %t.2.o
// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe %libcxx_flags %t.2.o -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-492 in this fork's open-issues/; GCC has it too): the
// rethrowing-local-handler bypass trusts the body of a weak callee, which the
// linker may replace.  Here the weak rethrow_helper is `throw;', but the
// strong definition from the second TU (this file with -DSECOND_TU) logs
// first.  The bypass judges the handler a pure rethrow from the weak body,
// drops the EH region, and the handler -- with the strong definition's
// side effect -- never runs.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-rethrow-bypass-weak-callee.C,
// where it fails the same way.

#ifdef SECOND_TU

extern int logged;
[[noreturn]] void rethrow_helper() { ++logged; throw; }

#else

#include <contracts>

using std::contracts::contract_violation;

int logged = 0;
[[gnu::weak, noreturn]] void rethrow_helper() { throw; }

struct rethrowing_t {
  using assertion_control_object = rethrowing_t;
  void handle_contract_violation(const contract_violation &) const {
    rethrow_helper();
  }
};
constexpr rethrowing_t rethrowing{};

bool boom() { throw 42; }
int f(int i) pre<rethrowing>(boom()) { return i; }

int main() {
  try { f(1); } catch (int) {}
  if (logged != 1)
    __builtin_abort();
}

#endif
