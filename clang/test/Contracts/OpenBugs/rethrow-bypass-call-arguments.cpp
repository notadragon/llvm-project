// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-23 in this fork's open-issues/; GCC has it too): the
// rethrowing-local-handler bypass follows a call into its callee but never
// looks at the call's arguments, so a rethrow reached through
// `rethrow_helper (log_it ())' is judged side-effect free, the EH region is
// dropped and the handler -- with log_it () -- never runs.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-rethrow-bypass-call-arguments.C

#include <contracts>

using std::contracts::contract_violation;
using std::contracts::detection_mode;

static int logged = 0;
int log_it() { ++logged; return 0; }
[[noreturn]] void rethrow_helper(int) { throw; }

struct rethrowing_t {
  using assertion_control_object = rethrowing_t;
  void handle_contract_violation(const contract_violation &v) const {
    if (v.detection_mode() == detection_mode::evaluation_exception)
      rethrow_helper(log_it());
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
