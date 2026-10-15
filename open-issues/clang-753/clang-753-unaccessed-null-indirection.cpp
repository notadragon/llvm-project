// CLANG-753 reproducer.  Build with
//   clang++ -std=c++26 -fcontracts -fcontracts-p3100 -stdlib=libc++ -w \
//     -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:noexcept_observe
// Expected: every line prints 1.  Measured: every line prints 0.
#include <contracts>
#include <cstdio>
static int reports;
void handle_contract_violation(const std::contracts::contract_violation &) {
  ++reports;
}
struct S { static int k; static constexpr int sf() { return 3; } };
int S::k = 4;
[[gnu::noinline]] int *addr(int *p) { return &*p; }
[[gnu::noinline]] void disc(int *p) { *p; }
[[gnu::noinline]] int sfc(S *sp) { return sp->sf(); }
[[gnu::noinline]] int sk(S *sp) { return sp->k; }
constexpr int folded(S *sp) { return sp->sf(); }
int main() {
  int *volatile vp = nullptr;
  S *volatile vsp = nullptr;
  int before = reports; addr(vp); std::printf("addr %d\n", reports - before);
  before = reports; disc(vp); std::printf("disc %d\n", reports - before);
  before = reports; sfc(vsp); std::printf("sfc %d\n", reports - before);
  before = reports; sk(vsp); std::printf("sk %d\n", reports - before);
  before = reports;
  if (folded(nullptr) == 3)
    std::printf("folded %d\n", reports - before);
}
