// c-t-8: the fork's libc++.so.1 has DT_NEEDED libcontracts.so.1 and no
// RUNPATH, and the driver adds -lcontracts only under -fcontracts.  So a
// plain (non-contracts) program linked the usual way, with -Wl,-rpath to the
// libc++ directory, fails to load: DT_RUNPATH does not apply to transitive
// dependencies.  Stock libc++ has no such dependency and the same command works.
//
// This is also why OpenBugs/retval-throwing-cleanup.cpp (RUN: -std=c++17, no
// -fcontracts, XFAIL: *) can never pass: it fails at load time, not on CLANG-5.
//
// C=~/repos/llvm_llvm-project-install
// $C/bin/clang++ -std=c++17 libcxx-transitive-libcontracts.cpp -stdlib=libc++ \
//   -L$C/lib/x86_64-unknown-linux-gnu -Wl,-rpath,$C/lib/x86_64-unknown-linux-gnu -o /tmp/h && /tmp/h
//   -> error while loading shared libraries: libcontracts.so.1: cannot open
//      shared object file (rc 127)
// Same with -fcontracts added: prints "hello" (driver adds -lcontracts, a
// direct DT_NEEDED the RUNPATH covers).
// Stock: ~/repos/compilers/clang-trunk, same flags with its own lib dir: "hello".
// readelf -d $C/lib/x86_64-unknown-linux-gnu/libc++.so.1 | grep contracts
//   -> (NEEDED) Shared library: [libcontracts.so.1]
#include <cstdio>
int main() { std::puts("hello"); }
