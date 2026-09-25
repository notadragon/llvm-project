// CLANG-36: a contract on a deleted function, or on a function defaulted on
// its first declaration, is accepted.  Expected: an error on each of the first
// two declarations ([dcl.contract.func]).  Actual: no diagnostic.
// clang++ -std=c++26 -fcontracts -fsyntax-only contract-on-deleted-or-defaulted.cpp
void del(int x) pre(x > 0) = delete;

struct S {
  S() pre(true) = default;
};

// Control (valid): defaulted on a later declaration.
struct T {
  T() pre(true);
};
T::T() = default;
