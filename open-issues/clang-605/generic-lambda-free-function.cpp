// CLANG-605: a generic lambda in a free function's contract does not capture
// the parameter or result name it names.
//
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontract-evaluation-semantic=observe \
//   generic-lambda-free-function.cpp && ./a.out
//   Clang, h alone: CodeGen assertion `isa<BlockDecl>(CurCodeDecl)' (crash).
//   Clang, f alone: "reference to local variable 'r' declared in enclosing
//                   context".
//   GCC:   compiles, prints 0.
#include <contracts>
#include <cstdio>
int bad = 0;
void handle_contract_violation(const std::contracts::contract_violation &) { ++bad; }
int h(int x) pre([&](auto k) { return x + k; }(1) == 6) { return x; }
int f() post(r: [&](auto k) { return r + k; }(1) == 6) { return 5; }
int main() { h(5); f(); std::printf("%d\n", bad); }
