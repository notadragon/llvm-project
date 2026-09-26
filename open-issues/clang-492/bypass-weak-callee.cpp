// Rethrow bypass trusts the body of a weak (replaceable at link time) callee.
// The strong definition in bypass-weak-callee-2.cpp logs before rethrowing.
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe bypass-weak-callee.cpp bypass-weak-callee-2.cpp -o a && ./a
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe bypass-weak-callee.cpp bypass-weak-callee-2.cpp -Wl,-rpath,$G/lib64 -lstdc++exp -o a && ./a
// Control: add -fno-contract-bypass-rethrowing-local-handler -> logged=1
#include <contracts>
#include <cstdio>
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
  std::printf("logged=%d\n", logged);
  return logged == 1 ? 0 : 1;
}
