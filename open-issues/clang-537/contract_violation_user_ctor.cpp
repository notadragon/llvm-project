// [support.contract.violation]: contract_violation has "no user-accessible
// constructor".  Both libraries expose a public explicit constructor taking
// the ABI chain pointer, so user code can fabricate violations.
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts contract_violation_user_ctor.cpp && ./a.out
// GCC:   $G/bin/g++ -std=c++26 -fcontracts contract_violation_user_ctor.cpp -Wl,-rpath,$G/lib64 -lstdc++exp && ./a.out
// Expected: error (no accessible constructor).
#include <contracts>
int main() {
  std::contracts::contract_violation v(nullptr);   // should be ill-formed
  std::contracts::invoke_default_contract_violation_handler(v);
}
