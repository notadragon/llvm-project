// CLANG-41: in a free function's precondition, a by-reference lambda can
// modify a parameter.  Expected: an error on f (the parameter is const in the
// predicate).  Actual: f accepted; f2 and S::m rejected as expected ("cannot
// assign to a variable captured by reference which was captured as const
// because it is inside a contract").
// clang++ -std=c++26 -fcontracts -fsyntax-only lambda-modifies-param-in-pre.cpp
void f(int i) pre([&] { return ++i > 0; }()) {}
void f2(int i) { contract_assert([&] { return ++i > 0; }()); }
struct S { void m(int i) pre([&] { return ++i > 0; }()); };
