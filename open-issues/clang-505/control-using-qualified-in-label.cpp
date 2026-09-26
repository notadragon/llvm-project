// CLANG-505 (review round #12 g-c-15): a `using contract_control namespace'
// directive and qualified lookup.  Ruled in DECISIONS.md I7: qualified lookup
// considers such a directive only when the lookup occurs within an
// assertion-control scope.
//
// clang++ -std=c++26 -fcontracts -fcontracts-p3400 -fsyntax-only control-using-qualified.cpp
//   -> clean.  A, B and D are right; C must be an error.
// GCC rejects all four: C rightly, A, B and D wrongly (GCC-580 there).
namespace lab { struct L { using assertion_control_object = L; }; constexpr L l{}; }
namespace lib { using contract_control namespace lab; }
void f1 (int x) pre<lib::l> (x > 0);                   // A: OK, in a label
auto v = [] (int x) pre<lib::l> (x > 0) { return x; }; // B: OK, in a label
void f2 (int x) { contract_assert<lib::l> (x > 0); }   // D: OK, in a label
auto z = lib::l;                                       // C: error, ordinary code
