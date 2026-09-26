// Rethrow bypass ignores the local handler's *own* precondition: the handler
// body is `throw;', but calling it evaluates pre(log_it()), which is skipped.
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe bypass-handler-own-pre.cpp -o a && ./a
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe bypass-handler-own-pre.cpp -Wl,-rpath,$G/lib64 -lstdc++exp -o a && ./a
// Control: add -fno-contract-bypass-rethrowing-local-handler -> logged=1
#include <contracts>
#include <cstdio>
using std::contracts::contract_violation;
static int logged = 0;
bool log_it() { ++logged; return true; }
struct rethrowing_t {
  using assertion_control_object = rethrowing_t;
  void handle_contract_violation(const contract_violation &) const
      pre(log_it()) { throw; }
};
constexpr rethrowing_t rethrowing{};
bool boom() { throw 42; }
int f(int i) pre<rethrowing>(boom()) { return i; }
int main() {
  try { f(1); } catch (int) {}
  std::printf("logged=%d\n", logged);
  return logged == 1 ? 0 : 1;
}
