// CLANG-755.
// An indirection through a null pointer to function that is called or bound
// to a reference is not checked for ub:expr.unary.dereference.nullptr.
// Flags: -std=c++26 -fcontracts -fcontracts-p3100
//   -fcontract-group-evaluation-semantic=ub:expr.unary.dereference.nullptr:observe
#include <cstdio>
using F = int();
[[gnu::noinline]] int bind(F *fp) { F &r = *fp; (void)r; return 0; }   // NOT reported
[[gnu::noinline]] int call(F *fp) { return (*fp)(); }                   // NOT reported
int main() {
  F *volatile fp = nullptr;
  bind(fp);
  std::fputs("bound\n", stderr);
  return call(fp); // faults
}
