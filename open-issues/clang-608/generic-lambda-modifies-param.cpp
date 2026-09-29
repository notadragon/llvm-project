// clang++ -std=c++26 -fcontracts -fsyntax-only: accepted; both lines must be
// rejected (GCC: "increment of read-only reference").
void f(int i) pre([&](auto k) { return ++i > k; }(0)) {}
void use() { f(1); }
int g() post(r: [&](auto k) { return ++r > k; }(0)) { return 1; }
