// Rethrow bypass follows a *virtual* call's static callee; the dynamic
// overrider (which logs) is never considered.
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe bypass-virtual-callee.cpp -o a && ./a
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe bypass-virtual-callee.cpp -Wl,-rpath,$G/lib64 -lstdc++exp -o a && ./a
// Control: add -fno-contract-bypass-rethrowing-local-handler -> logged=1
#include <contracts>
#include <cstdio>
using std::contracts::contract_violation;
using std::contracts::detection_mode;
static int logged = 0;
struct Base { [[noreturn]] virtual void rethrow() const { throw; } };
struct Logger : Base { [[noreturn]] void rethrow() const override { ++logged; throw; } };
const Logger the_logger;
const Base &g_base = the_logger;
struct rethrowing_t {
  using assertion_control_object = rethrowing_t;
  void handle_contract_violation(const contract_violation &v) const {
    if (v.detection_mode() == detection_mode::evaluation_exception)
      g_base.rethrow();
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
