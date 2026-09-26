// CLANG-576: when a P3100 implicit check and the corresponding sanitizer
// check are handled at the same place (one instrumentation site, one
// reaction), the contract configuration must win (ruled in DECISIONS.md
// I11).  Clang lets the contract win for null dereference but the sanitizer
// win for signed overflow, array bounds and bool/enum loads.
//
// C=~/repos/llvm_llvm-project-install
// L="-stdlib=libc++ -L$C/lib/x86_64-unknown-linux-gnu -Wl,-rpath,$C/lib/x86_64-unknown-linux-gnu"
// $C/bin/clang++ -std=c++26 $L -fcontracts-p3100 -fcontracts-p4298 \
//   -fsanitize=null,signed-integer-overflow,array-bounds,bool,enum \
//   -fsanitize-semantic=signed-integer-overflow:noexcept_observe \
//   -fsanitize-semantic=null:noexcept_observe \
//   -fsanitize-semantic=array-bounds:noexcept_observe \
//   -fsanitize-semantic=bool:noexcept_observe \
//   -fsanitize-semantic=enum:noexcept_observe \
//   -fcontract-configuration-file=p3100-sanitizer-precedence.json \
//   p3100-sanitizer-precedence.cpp
// ./a.out ovf|null|bounds|bool|enum
//   The configuration says noexcept_enforce (semantic 7) for each group; the
//   sanitizer semantic is noexcept_observe (6).
//   -> ovf, bounds, bool, enum: "sem=6 ... sanitizer wins" (exit 1)
//      null: "sem=7 comment='null pointer dereference' -> contract wins"
//   Expected: contract wins for all five.  GCC: identical (GCC-584).
#include <contracts>
#include <cstdio>
#include <cstdlib>
#include <climits>
#include <cstring>
using std::contracts::evaluation_semantic;
void handle_contract_violation (const std::contracts::contract_violation& v)
{
  bool contract = v.semantic () == evaluation_semantic::noexcept_enforce;
  std::printf ("  handler: sem=%d comment='%s' -> %s wins\n", (int) v.semantic (), v.comment (), contract ? "contract" : "sanitizer");
  std::fflush (stdout);
  std::_Exit (contract ? 0 : 1);
}
enum E { e0, e1, e2 };
__attribute__((noinline)) int ovf (int x) { return x + 1; }
__attribute__((noinline)) int ld (int *p) { return *p; }
int g[4];
__attribute__((noinline)) int rd (int i) { return g[i]; }
__attribute__((noinline)) bool bl (bool *p) { return *p; }
__attribute__((noinline)) int el (E *p) { return *p; }
int main (int argc, char **argv)
{
  const char *m = argv[1];
  volatile int r = 0;
  unsigned char raw = 7;
  if (!strcmp (m, "ovf")) r = ovf (INT_MAX);
  else if (!strcmp (m, "null")) r = ld (nullptr);
  else if (!strcmp (m, "bounds")) r = rd (6);
  else if (!strcmp (m, "bool")) { bool b; std::memcpy (&b, &raw, 1); r = bl (&b); }
  else if (!strcmp (m, "enum")) { E e; int x = 100; std::memcpy (&e, &x, sizeof e); r = el (&e); }
  std::printf ("  %s: no handler\n", m);
  return 2;
}
