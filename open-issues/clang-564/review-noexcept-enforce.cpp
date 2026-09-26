// CLANG-564 reproducer: labels::review maps enforce and quick_enforce to
// observe but passes noexcept_enforce (also terminating) through unchanged,
// so a review-labelled assertion still terminates under -fcontracts-p4298.
// C=~/repos/llvm_llvm-project-install
// L="-stdlib=libc++ -L$C/lib/x86_64-unknown-linux-gnu -Wl,-rpath,$C/lib/x86_64-unknown-linux-gnu"
// $C/bin/clang++ $L -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4298 \
//   -fcontract-evaluation-semantic=noexcept_enforce review-noexcept-enforce.cpp \
//   && ./a.out ; echo exit $?
//   -> handler sem=7 terminating=1, then Aborted
// With =enforce: handler sem=2 terminating=0, continued
#include <contracts>
#include <cstdio>
using namespace std::contracts;
void handle_contract_violation (const contract_violation &v)
{
  std::printf ("handler sem=%d terminating=%d\n", (int) v.semantic (),
               v.is_terminating ());
  std::fflush (stdout);
}
int f (int x) pre<labels::review> (x > 0) { return x; }
int main ()
{
  f (0);
  std::printf ("continued after review-labelled violation\n");
}
