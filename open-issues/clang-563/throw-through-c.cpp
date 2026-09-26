// CLANG-563 reproducer: libcontracts is pure C built without -fexceptions /
// -funwind-tables, so a throwing handler unwinds through
// __contract_dispatch_core only where the target emits unwind tables for C
// by default (x86_64 does; for example ARM EHABI does not -> std::terminate).
// Simulated on x86_64 by building the libcontracts sources without unwind
// tables and linking them ahead of the installed library:
// C=~/repos/llvm_llvm-project-install; S=~/repos/llvm_llvm-project/libcontracts
// L="-stdlib=libc++ -L$C/lib/x86_64-unknown-linux-gnu -Wl,-rpath,$C/lib/x86_64-unknown-linux-gnu"
// $C/bin/clang -O2 -c -I$S -fno-asynchronous-unwind-tables -fno-unwind-tables \
//   $S/dispatch.c $S/accessors.c $S/c_api.c
// ar rc libnouw.a dispatch.o accessors.o c_api.o
// $C/bin/clang++ -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe \
//   throw-through-c.cpp -L. -lnouw $L && ./a.out
//     -> terminate (libc++abi: terminating due to uncaught exception)
// Control, same without -L. -lnouw -> caught 42
#include <contracts>
#include <cstdio>
void handle_contract_violation(const std::contracts::contract_violation &) {
  throw 42;
}
int f(int x) pre(x > 0) { return x; }
int main() {
  try {
    f(0);
  } catch (int i) {
    std::printf("caught %d\n", i);
  }
}
