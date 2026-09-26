// CLANG-561 reproducer: a routed UBSan check (noexcept_observe) calls the
// contract-violation handler only for the first violation at a source
// location.  Expected calls=3; GCC and Clang print calls=1.  The P3100
// front-end check (same program without -fsanitize, the group configured to
// noexcept_observe) prints calls=3.
// C=~/repos/llvm_llvm-project-install
// L="-stdlib=libc++ -L$C/lib/x86_64-unknown-linux-gnu -Wl,-rpath,$C/lib/x86_64-unknown-linux-gnu"
// $C/bin/clang++ $L -std=c++26 -fcontracts -fcontracts-p3100 -fcontracts-p4298 \
//   -fsanitize=signed-integer-overflow \
//   -fsanitize-semantic=signed-integer-overflow:noexcept_observe \
//   ubsan-routed-dedup.cpp && ./a.out
#include <contracts>
#include <cstdio>
#include <climits>
static int calls = 0;
void handle_contract_violation (const std::contracts::contract_violation &)
{ ++calls; }
__attribute__((noinline)) int add (int x) { return x + 1; }
int main ()
{
  for (int i = 0; i < 3; ++i)
    add (INT_MAX);
  std::printf ("calls=%d\n", calls);
}
