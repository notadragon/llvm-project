// P3100 ub:expr.add.out.of.bounds.known: `a[N]++' / `++a[N]' (index == bound)
// is not reported.  EmitArraySubscriptExpr treats index == bound as the legal
// one-past address unless Accessed is set, and only EmitCheckedLValue sets it;
// ScalarExprEmitter's ++/-- use plain EmitLValue.  Stock -fsanitize=array-bounds
// has the same hole (stock clang-trunk: CASE 1 reported, CASE 2 silent).
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3100 -fcontract-configuration-file=p3100-oob-incdec.json -DCASE=N p3100-oob-incdec.cpp -o a && ./a
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3100 -fcontract-configuration-file=p3100-oob-incdec.json -DCASE=N p3100-oob-incdec.cpp -Wl,-rpath,$G/lib64 -lstdc++exp -o a && ./a
// Expect "reported=1 guard=0" for CASE 1-3; "reported=0" for CASE 4.
//   Clang: 1 ok; 2, 3 -> "reported=0 guard=1" (the write lands in `guard').
//   GCC:   all as expected.
#include <contracts>
#include <cstdio>
static int reported = 0;
void handle_contract_violation(const std::contracts::contract_violation &) { ++reported; }
struct S { int a[4]; int guard; };
int main(int argc, char **) {
  S s{};
  int i = argc + 3;   // 4 == bound
#if CASE == 1
  s.a[i] = 1;                    // control
#elif CASE == 2
  s.a[i]++;
#elif CASE == 3
  ++s.a[i];
#elif CASE == 4
  int *p = &s.a[i]; (void)p;     // one-past address: must not report
#endif
  std::printf("reported=%d guard=%d\n", reported, s.guard);
}
