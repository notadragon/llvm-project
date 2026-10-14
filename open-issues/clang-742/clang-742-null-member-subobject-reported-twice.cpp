#include <contracts>
#include <cstdio>
void handle_contract_violation(const std::contracts::contract_violation &) {
  std::puts("VIOL");
}
struct I { int m; [[gnu::noinline]] int f() { return 7; } };
struct T { I s; int n; };
[[gnu::noinline]] int &ref_m(T *p) { return p->s.m; }   // reported twice
[[gnu::noinline]] int call_s(T *p) { return p->s.f(); } // reported twice
int main() {
  (void)&ref_m(nullptr);
  call_s(nullptr);
}
