// [except.ctor]/2: when a postcondition's violation handler throws, the
// already-initialized returned object must be destroyed.  StartFunction/
// EmitPostContractsWithRetvalCleanup arrange this for the plain epilogue path,
// but two other postcondition paths call EmitPostContracts directly:
//   CASE 1  plain postcondition                           (control, handled)
//   CASE 2  postcondition with a P3098 capture: evaluated from the
//           EmitPendingPostContracts cleanup
//   CASE 3  P3097 virtual-call wrapper (CurFuncIsThunk, no live flag)
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3098 -fcontracts-p3097 -fcontract-evaluation-semantic=observe -DCASE=N retval-leak-throwing-post.cpp -o a && ./a
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3098 -fcontracts-p3097 -fcontract-evaluation-semantic=observe -DCASE=N retval-leak-throwing-post.cpp -Wl,-rpath,$G/lib64 -lstdc++exp -o a && ./a
// Expect: "ctor=1 dtor=1".
#include <contracts>
#include <cstdio>
static int ctor = 0, dtor = 0;
struct R {
  R() { ++ctor; }
  R(const R &) { ++ctor; }
  ~R() { ++dtor; }
};
void handle_contract_violation(const std::contracts::contract_violation &) {
  throw 7;
}
#if CASE == 1
R f(const int x) post(x < 0) { return R(); }
int call(int x) { R r = f(x); return 0; }
#elif CASE == 2
R f(int x) post [c = x] (c < 0) { return R(); }
int call(int x) { R r = f(x); return 0; }
#elif CASE == 3
// Only the interface (Base) postcondition fails; the overrider's own passes,
// so the violation is raised in the caller-side wrapper.
struct Base { virtual R f(const int x) post(x < 0); };
R Base::f(const int) { return R(); }
struct Der : Base { R f(const int x) override post(x > 0); };
R Der::f(const int) { return R(); }
Der d;
Base &rb = d;
int call(int x) { R r = rb.f(x); return 0; }
#endif
int main() {
  try { call(1); } catch (int) {}
  std::printf("ctor=%d dtor=%d\n", ctor, dtor);
  return ctor != dtor;
}
