// libc++ <contracts> has no dialect guard: including it below C++20 is a hard
// error (source_location, concepts), with or without -fcontracts.  libstdc++'s
// header is empty there (cxxmin = 20).  Cause noted as style in CLANG-419.
// Clang: $C/bin/clang++ -std=c++17 -stdlib=libc++ -fcontracts -fsyntax-only libcxx_contracts_cxx17.cpp
// GCC:   $G/bin/g++ -std=c++17 -fcontracts -fsyntax-only libcxx_contracts_cxx17.cpp
#include <contracts>
int f(int x) pre(x > 0) { return x; }
int main() {}
