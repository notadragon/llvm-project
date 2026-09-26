// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3400 -fcontracts-p3100 -fcontract-evaluation-semantic=observe -fcontract-configuration-file=%S/rethrow-bypass-p3100-assume.json %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-491 in this fork's open-issues/): the rethrowing-local-handler
// bypass looks through any AttributedStmt to its sub-statement.  Under
// -fcontracts-p3100 an `[[assume]]' is a checked implicit assertion; here it
// is false and configured to observe, so running the handler reports a
// violation before the rethrow.  The bypass judges the handler a pure
// rethrow, drops the EH region, and the violation is never reported.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-rethrow-bypass-p3100-assume.C,
// an expected pass: GCC keeps the handler.

#include <contracts>

using std::contracts::contract_violation;

static int reported = 0;
void handle_contract_violation(const contract_violation &) { ++reported; }

struct rethrowing_t {
  using assertion_control_object = rethrowing_t;
  void handle_contract_violation(const contract_violation &) const {
    int k = 0;
    [[assume(k == 1)]];
    throw;
  }
};
constexpr rethrowing_t rethrowing{};

bool boom() { throw 42; }
int f(int i) pre<rethrowing>(boom()) { return i; }

int main() {
  try { f(1); } catch (int) {}
  if (reported != 1)
    __builtin_abort();
}
