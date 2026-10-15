// CLANG-757 reproducer.  Build with
//   clang++ -std=c++26 -fcontracts -fcontracts-p3100 -stdlib=libc++ \
//     -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:observe
// Expected: "reported" before each 0.  Measured: three 0s, no report.
#include <contracts>
#include <cstdio>
void handle_contract_violation(const std::contracts::contract_violation &) {
  std::puts("reported");
}
using F = int();
using G = long();
[[gnu::noinline]] bool cond(F *fp, F *gp, bool b) { F &r = b ? *fp : *gp; return &r; }
[[gnu::noinline]] bool comma(F *fp) { F &r = ((void)0, *fp); return &r; }
[[gnu::noinline]] bool rcast(G *gp) { F &r = reinterpret_cast<F &>(*gp); return &r; }
int fn() { return 7; }
int main() {
  F *volatile vfp = nullptr;
  std::printf("%d\n", cond(fn, vfp, false));
  std::printf("%d\n", comma(vfp));
  std::printf("%d\n", rcast(reinterpret_cast<G *>(static_cast<F *>(vfp))));
}
