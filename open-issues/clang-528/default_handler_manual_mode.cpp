// The default handler's output for a P3290 manual violation, whose
// detection_mode is unspecified (nothing was evaluated, nothing threw).
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3290 default_handler_manual_mode.cpp && ./a.out
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3290 default_handler_manual_mode.cpp -Wl,-rpath,$G/lib64 -lstdc++exp && ./a.out
#include <contracts>
int main() {
  std::contracts::handle_observed_contract_violation("manual check");
  return 0;
}
