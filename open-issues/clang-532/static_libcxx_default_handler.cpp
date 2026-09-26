// With libc++ linked statically, the default contract-violation handler
// silently changes.  libcontracts reaches libc++'s default handler through a
// WEAK reference to __contract_invoke_default_handler (libcxx/src/contracts.cpp);
// a weak undefined symbol never pulls an archive member, and nothing else in a
// plain contracts program references contracts.o, so libcontracts falls back
// to its minimal libc-only printer.  (The same holds for the weak
// __contract_dispatch_core_noexcept in contracts_abi.o when the only contract
// source is sanitizer routing: the terminate-on-throw barrier disappears.)
// Clang dynamic: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontract-evaluation-semantic=observe static_libcxx_default_handler.cpp && ./a.out
//   -> "static_libcxx_default_handler.cpp:NN: pre(x > 0) failed"   (libc++ default)
// Clang static:  add -static-libstdc++
//   -> "contract violation in function int f(int) at ...: x > 0"   (libcontracts fallback)
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe static_libcxx_default_handler.cpp -Wl,-rpath,$G/lib64 -lstdc++exp && ./a.out
//   -> libstdc++ default (libstdc++exp is always static; unaffected)
#include <contracts>
int f(int x) pre(x > 0) { return x; }
int main() { f(-1); }
