// g-e: ASan routing under noexcept_observe returns from ScopedInErrorReport
// even for FATAL reports (fatal=true), so ASan paths that assume the report
// never returns continue: calloc overflow proceeds to allocate the wrapped
// size, and a deadly signal (SEGV) returns into the faulting instruction.
// G=~/repos/gnu_gcc-install
// $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3100 -fcontracts-p4298 \
//   -fsanitize=address -fsanitize-recover=address \
//   -fsanitize-semantic=address:noexcept_observe asan-fatal-observe.C \
//   -Wl,-rpath,$G/lib64 -lstdc++exp && ./a.out calloc ; ./a.out segv
// Clang: same with $C/bin/clang++ $L
#include <contracts>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdint>
static int calls = 0;
void handle_contract_violation (const std::contracts::contract_violation& v)
{
  std::printf ("handler #%d: %s\n", ++calls, v.comment ()); std::fflush (stdout);
  if (calls > 3) { std::printf ("handler re-entered repeatedly; exiting\n"); std::_Exit (3); }
}
int main (int argc, char **argv)
{
  if (argc > 1 && !std::strcmp (argv[1], "calloc"))
    {
      volatile std::size_t n = (std::size_t) 1 << 33, s = (std::size_t) 1 << 31;
      void *p = std::calloc (n, s);   // C: must return nullptr (n*s overflows)
      std::printf ("calloc returned %p (expect nil or termination)\n", p);
    }
  else
    {
      int *volatile q = (int *) 16;
      std::printf ("read %d\n", *q);
    }
}
