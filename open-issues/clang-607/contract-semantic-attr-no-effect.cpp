// clang++ -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe; exits 1 (the handler ran), 0 once fixed.

// CLANG-607: [[clang::contract_semantic]]
// is parsed and stored but nothing reads it, so it has no effect: here its
// `ignore' should override the default observe, and the violation still
// reaches the handler.
//
// No GCC mirror: GCC has no counterpart attribute.

#include <contracts>

static int handled = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++handled;
}

int f(int x) pre [[clang::contract_semantic("ignore")]] (x > 0) { return x; }

int main() {
  f(-1);
  return handled == 0 ? 0 : 1;
}
