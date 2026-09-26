// g-b: P3595 dynamic selection returns `ignore' at run time for a
// postcondition with a P3098 capture.  An execution with the ignore semantic
// "consists of a single evaluation that has no effect" (D3098R3
// [basic.contract.eval]), so the capture initializer must not run.
// Expected: inits=0 dtors=0.
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3098 -fcontract-configuration-file=dyn-ignore.json dyn-ignore-capture.cpp -Wl,-rpath,$G/lib64 -lstdc++exp
//        (also -fcontract-checks-outlined)
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3098 -fcontract-configuration-file=dyn-ignore.json dyn-ignore-capture.cpp
#include <contracts>
#include <cstdio>
using std::contracts::evaluation_semantic;
static int inits = 0, dtors = 0;
struct G { G () { ++inits; } G (const G&) { ++inits; } ~G () { ++dtors; } };
evaluation_semantic sel () { return evaluation_semantic::ignore; }
int f (int i) post [g = G ()] (false) { return i; }
int main ()
{
  f (1);
  std::printf ("inits=%d dtors=%d\n", inits, dtors);
  return inits == 0 ? 0 : 1;
}
