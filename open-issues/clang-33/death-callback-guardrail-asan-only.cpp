// CLANG-33: the death-callback guardrail reads only the ASan routing state.
// clang++ -std=c++26 -fcontracts -fcontracts-p3100 -fcontracts-p4298 -fsanitize=undefined
//     -fsanitize-semantic=undefined:noexcept_enforce -stdlib=libc++
//     death-callback-guardrail-asan-only.cpp
// Expected: the setter refuses ("stock death callbacks are disabled under
// contract routing"), as it does with -fsanitize=address.
// Actual: the callback is installed, and runs on the enforce terminate path
// after the contract-violation handler.
#include <contracts>
#include <climits>
#include <cstdio>

extern "C" void __sanitizer_set_death_callback (void (*) (void));
static void cb () { std::puts ("death callback ran"); std::fflush (stdout); }

int main (int argc, char **)
{
  __sanitizer_set_death_callback (cb);
  std::puts ("callback installed");
  int x = INT_MAX;
  x += argc;			// routed signed-integer-overflow, noexcept_enforce
  return x == 0;
}
