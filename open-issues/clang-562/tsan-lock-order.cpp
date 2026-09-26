// CLANG-562 reproducer: TSan routing sends every TSan report kind to the
// contract-violation handler as "data-race", including a lock-order
// inversion, which is not undefined behaviour.  Under noexcept_enforce a
// correct program is terminated.
// C=~/repos/llvm_llvm-project-install
// L="-stdlib=libc++ -L$C/lib/x86_64-unknown-linux-gnu -Wl,-rpath,$C/lib/x86_64-unknown-linux-gnu"
// $C/bin/clang++ $L -std=c++26 -fcontracts -fcontracts-p3100 \
//   -fcontracts-p4298 -fcontracts-p4301 -fsanitize=thread \
//   -fsanitize-semantic=thread:noexcept_enforce tsan-lock-order.cpp && ./a.out
// Routed:  handler: comment=data-race report=ThreadSanitizer: data race
//          (then terminate; exit 66)
// Stock (no -fcontracts-p3100): WARNING: ThreadSanitizer:
//          lock-order-inversion (potential deadlock) ... completed normally
#include <contracts>
#include <cstdio>
#include <mutex>
void handle_contract_violation (const std::contracts::contract_violation &v)
{
  std::printf ("handler: comment=%s report=%s\n", v.comment (), v.report ());
  std::fflush (stdout);
}
std::mutex a, b;
int main ()
{
  { std::lock_guard<std::mutex> la (a); std::lock_guard<std::mutex> lb (b); }
  // Inverted order, single thread: TSan reports a potential deadlock, but
  // nothing here is undefined and nothing can deadlock.
  { std::lock_guard<std::mutex> lb (b); std::lock_guard<std::mutex> la (a); }
  std::printf ("completed normally\n");
}
