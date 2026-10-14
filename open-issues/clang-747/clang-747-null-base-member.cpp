#include <contracts>
#include <cstdio>
void handle_contract_violation(const std::contracts::contract_violation &) {
  std::puts("VIOL");
}
struct B0 { int z; };
struct B { int b; };
struct D : B0, B { int x; };    // B at offset 4
struct VB : virtual B { int x; };
[[gnu::noinline]] int *nonvirtual(D *p) { return &p->b; } // NOT reported
[[gnu::noinline]] int virt(VB *p) { return p->b; }        // NOT reported
int main() {
  nonvirtual(nullptr);
  return virt(nullptr); // segfaults reading the virtual base offset
}
