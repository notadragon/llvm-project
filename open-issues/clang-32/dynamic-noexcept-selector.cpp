// CLANG-32: a P3595 dynamic selector returning noexcept_observe.
// Expected: "sem=6", then "violations=1", exit 0.  Actual: "sem=3" (enforce),
// then abort (rc 134).  Same with noexcept_enforce: "sem=3" instead of "sem=7".
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontracts-p4298 -fcontract-configuration-file=dynamic-noexcept-selector.json
#include <contracts>
#include <cstdio>
using std::contracts::evaluation_semantic;
extern "C" evaluation_semantic my_sel () { return evaluation_semantic::noexcept_observe; }
static int violations = 0;
void handle_contract_violation (const std::contracts::contract_violation& v)
{ ++violations; std::fprintf (stderr, "sem=%d\n", (int) v.semantic ()); }
void f (int x) pre (x > 0) {}
int main () { f (-1); std::printf ("violations=%d\n", violations); }
