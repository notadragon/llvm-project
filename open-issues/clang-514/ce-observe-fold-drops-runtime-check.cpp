// Under observe, a violated contract in a call that is NOT manifestly
// constant-evaluated must be checked at run time.  Clang's EvaluateContract
// returns true (with a warning) for observe in every evaluation mode, so
// speculative folding succeeds: Sema issues compile-time -Wcontract-violation
// warnings for run-time-only calls, and CodeGen emits the folded aggregate
// initializers as constants, so the handler never runs for p and arr.
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontract-evaluation-semantic=observe ce-observe-fold-drops-runtime-check.cpp && ./a.out
//   -> 6 x "warning: contract failed during execution of constexpr function"
//   -> violations=1 (expect 3)            (same at -O0 and -O2)
// g++ -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe ce-observe-fold-drops-runtime-check.cpp -lstdc++exp && ./a.out
//   -> violations=3 (expect 3)
#include <cstdio>
#include <contracts>
static int n = 0;
void handle_contract_violation (const std::contracts::contract_violation &) { ++n; }
constexpr int f (int x) pre (x > 0) { return x; }
struct P { int v, w; };
int main () {
  P p = {f (-1), 2};                      // run time: must call the handler
  int arr[2] = {f (-2), 3};               // run time: must call the handler
  static int s = f (-3) * 0 + (n = n);    // not a constant (reads n)
  std::printf ("violations=%d (expect 3) %d %d %d\n", n, p.v, arr[0], s);
}
