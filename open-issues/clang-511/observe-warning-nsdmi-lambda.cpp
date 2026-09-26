// CLANG-511: under observe, Clang reports a constant-evaluation contract
// violation for a lambda called in a default member initializer when an
// unused local of that class is declared.  Nothing here is manifestly
// constant-evaluated: the evaluation is the speculative one behind the
// unused-variable check (it disappears when the variable is used, -DUSED),
// and under enforce nothing is reported.
//
// clang++ -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe \
//   -fsyntax-only observe-warning-nsdmi-lambda.cpp
//   -> warning: contract failed during execution of constexpr function
//      [-Wcontract-violation]
//   With -DUSED, or without the observe flag: no warning.
// GCC: no diagnostic.
struct N { bool r = [](int x) pre(x > 5) { return true; }(1); };
int main() {
  N n;
#ifdef USED
  (void)n;
#endif
}
