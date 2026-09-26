// Rethrow bypass skips a statement attribute with run-time effect: under
// P3100 an [[assume]] with a pure predicate configured to observe is a
// checked implicit assertion, which here fails and reports a violation.
// The walk looks through AttributedStmt without looking at the attribute.
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3400 -fcontracts-p3100 -fcontract-evaluation-semantic=observe -fcontract-configuration-file=bypass-assume-p3100.json bypass-assume-p3100.cpp -o a && ./a
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p3100 -fcontract-evaluation-semantic=observe -fcontract-configuration-file=bypass-assume-p3100.json bypass-assume-p3100.cpp -Wl,-rpath,$G/lib64 -lstdc++exp -o a && ./a
// Control: add -fno-contract-bypass-rethrowing-local-handler -> reported=1
#include <contracts>
#include <cstdio>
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
  std::printf("reported=%d\n", reported);
  return reported == 1 ? 0 : 1;
}
