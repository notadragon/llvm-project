#include <contracts>
#include <cstdio>
extern "C" int f(int);
void handle_contract_violation(const std::contracts::contract_violation &) { throw 1; }
int main() {
  try { f(0); } catch (int) { std::puts("caught: exception escaped a noexcept semantic"); return 0; }
  std::puts("returned");
  return 0;
}
