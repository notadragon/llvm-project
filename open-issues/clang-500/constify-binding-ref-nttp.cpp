// CLANG-500: structured bindings and reference template parameters are not
// constified in a contract predicate.
//
// clang++ -std=c++26 -fcontracts -fsyntax-only constify-binding-ref-nttp.cpp
//   Clang: only the control c1 is diagnosed; b1, b2, b3, t1, t2 are accepted.
//   GCC:   all six are diagnosed ("increment of read-only location").
//
// [expr.prim.id.unqual]: in a contract predicate, a structured binding whose
// variable is declared outside the contract, and a template parameter of
// reference type, name const lvalues.  Each modification below is ill-formed.
struct P { int x, y; };
void b1() { auto [a, b] = P{}; contract_assert(++a > 0); }         // error
void b2() { int arr[1] = {0}; auto& [a] = arr; contract_assert(++a > 0); } // error
void b3(P p) { auto& [a, b] = p; contract_assert((b = 1) > 0); }  // error
template <int& R> void t1() pre(++R > 0) {}                       // error
template <int& R> void t2() { contract_assert(++R > 0); }         // error
int g;
void use() { t1<g>(); t2<g>(); }
// Control, diagnosed by both compilers:
void c1(int x) { int& r = x; contract_assert(++r > 0); }          // error
