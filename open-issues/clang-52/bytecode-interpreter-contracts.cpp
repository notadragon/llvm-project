// clang -cc1 -std=c++26 -fcontracts -fexperimental-new-constant-interpreter -fsyntax-only bytecode-interpreter-contracts.cpp
//   -> c rejected; d and e accepted.  Without the flag: c accepted, d and e diagnosed.
constexpr int f(int x) { contract_assert(x > 1); return x; }
constexpr int c = f(5);

constexpr int g(int x) pre(x > 10) { return x; }
constexpr int d = g(5);

constexpr int h(int x) post(r : r > 10) { return x; }
constexpr int e = h(5);
