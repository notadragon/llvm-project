// Rethrow bypass walks a followed callee's body but ignores the callee's own
// precondition, whose evaluation is observable (here: the predicate logs).
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe bypass-callee-contract.cpp -o a && ./a
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe bypass-callee-contract.cpp -Wl,-rpath,$G/lib64 -lstdc++exp -o a && ./a
// Control: add -fno-contract-bypass-rethrowing-local-handler -> logged=1
#include <contracts>
#include <cstdio>
using std::contracts::contract_violation;
using std::contracts::detection_mode;
static int logged = 0;
bool log_it() { ++logged; return true; }
[[noreturn]] void rethrow_helper() pre(log_it()) { throw; }
struct rethrowing_t {
  using assertion_control_object = rethrowing_t;
  void handle_contract_violation(const contract_violation &v) const {
    if (v.detection_mode() == detection_mode::evaluation_exception)
      rethrow_helper();
  }
};
constexpr rethrowing_t rethrowing{};
bool boom() { throw 42; }
int f(int i) pre<rethrowing>(boom()) { return i; }
int main() {
  try { f(1); } catch (int) {}
  std::printf("logged=%d\n", logged);
  return logged == 1 ? 0 : 1;
}
