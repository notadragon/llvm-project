// CLANG-565 reproducer: P3100 null-dereference shapes; each shape runs in a child process.
// "caught" = handler ran; "SIGSEGV" = raw fault, no contract check.
// G=~/repos/gnu_gcc-install
// $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3100 -fcontracts-p4298 \
//   -fcontract-configuration-file=p3100-null-shapes.json p3100-null-shapes.cpp \
//   -Wl,-rpath,$G/lib64 -lstdc++exp && ./a.out
// C=~/repos/llvm_llvm-project-install; L="-stdlib=libc++ -L$C/lib/x86_64-unknown-linux-gnu
//   -Wl,-rpath,$C/lib/x86_64-unknown-linux-gnu"; same flags with $C/bin/clang++ $L
#include <contracts>
#include <cstdio>
#include <unistd.h>
#include <sys/wait.h>
void handle_contract_violation (const std::contracts::contract_violation& v)
{ std::printf ("caught\n"); std::fflush (stdout); _exit (0); }
struct S { int a; int b; int arr[4]; void f () {} virtual void v () {} int g () { return b; } };
struct B { int x; virtual ~B () {} };
struct D : B { int y; };
S *volatile np = nullptr;
int S::*volatile pm = &S::b;
__attribute__((noinline)) int deref_int () { int *volatile p = nullptr; return *p; }
__attribute__((noinline)) int member () { return np->b; }
__attribute__((noinline)) int arrmem () { volatile int i = 2; return np->arr[i]; }
__attribute__((noinline)) int ptm () { return np->*pm; }
__attribute__((noinline)) int refbind () { S &r = *np; return &r != nullptr; }
__attribute__((noinline)) int mcall () { np->f (); return 0; }
__attribute__((noinline)) int vcall () { np->v (); return 0; }
__attribute__((noinline)) int mcall_reads () { return np->g (); }
__attribute__((noinline)) int downcast_ref () { B *volatile bp = nullptr; D &d = static_cast<D &> (*bp); return &d != nullptr; }
__attribute__((noinline)) int store () { int *volatile p = nullptr; *p = 1; return 0; }
__attribute__((noinline)) int subscript () { int *volatile p = nullptr; return p[3]; }
__attribute__((noinline)) int lambda () { return [] { int *volatile p = nullptr; return *p; } (); }
__attribute__((noinline)) int aggregate_copy () { S s = *np; return s.a; }
__attribute__((noinline)) int arrow_addr () { return &np->b != nullptr; }
static void run (const char *name, int (*fn) ())
{
  std::printf ("%-14s ", name); std::fflush (stdout);
  pid_t p = fork ();
  if (p == 0) { fn (); std::printf ("no check, returned\n"); std::fflush (stdout); _exit (0); }
  int st; waitpid (p, &st, 0);
  if (WIFSIGNALED (st)) std::printf ("signal %d (no check)\n", WTERMSIG (st));
}
int main ()
{
  run ("deref_int", deref_int); run ("member", member); run ("arrmem", arrmem);
  run ("ptm", ptm); run ("refbind", refbind); run ("mcall", mcall);
  run ("vcall", vcall); run ("mcall_reads", mcall_reads);
  run ("downcast_ref", downcast_ref); run ("store", store);
  run ("subscript", subscript); run ("lambda", lambda);
  run ("aggregate_copy", aggregate_copy); run ("arrow_addr", arrow_addr);
}
