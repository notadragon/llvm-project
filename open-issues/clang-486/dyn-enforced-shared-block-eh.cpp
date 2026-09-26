// P3595: a selector value with no arm (here 9) is an enforced violation,
// routed to the function's shared enforce block (SharedEnforceBlock::Create,
// CGContracts.cpp).  The block is built lazily, at the first contract that
// needs it, so its call/invoke carries the *first* site's EH scope; every later
// site in the function jumps into it.  Here the second contract_assert, outside
// the try, unwinds into the first one's landing pad: its exception is caught
// by the wrong handler and ~D runs for a D that was never constructed.
// (Ordinary enforce checks only use the shared block under -fno-exceptions.)
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontract-configuration-file=dyn-enforced-shared-block-eh.json dyn-enforced-shared-block-eh.cpp -o a && ./a
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontract-configuration-file=dyn-enforced-shared-block-eh.json dyn-enforced-shared-block-eh.cpp -Wl,-rpath,$G/lib64 -lstdc++exp -o a && ./a
// Expect: "inner=1 dtor=1 outer=1" (GCC).  Clang: "looping: inner=3 dtor=3",
// rc 2 -- control re-enters the inner catch and runs ~D for no D.
#include <contracts>
#include <cstdio>
#include <cstdlib>
extern "C" std::contracts::evaluation_semantic my_sel() {
  return static_cast<std::contracts::evaluation_semantic>(9);
}
static int dtor = 0, inner = 0, calls = 0;
void handle_contract_violation(const std::contracts::contract_violation &) {
  if (++calls > 3) {   // Clang loops: the outer throw lands in the inner catch
    std::printf("looping: inner=%d dtor=%d\n", inner, dtor);
    std::exit(2);
  }
  throw 1;
}
struct D { ~D() { ++dtor; } };
void g(bool first) {
  if (first) {
    try {
      D d;
      contract_assert(false);
    } catch (int) {
      ++inner;
    }
  }
  contract_assert(false);
}
int main() {
  int outer = 0;
  try { g(true); } catch (int) { outer = 1; }
  std::printf("inner=%d dtor=%d outer=%d\n", inner, dtor, outer);
  return !(inner == 1 && dtor == 1 && outer == 1);
}
