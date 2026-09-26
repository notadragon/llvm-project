// Contracts on constexpr constructors/destructors in constant evaluation.
// clang++ -std=c++26 -fcontracts -fsyntax-only ce-ctor-dtor.cpp
// g++ -std=c++26 -fcontracts -fsyntax-only ce-ctor-dtor.cpp
struct S {
  int v;
  constexpr S (int x) pre (x > 0) : v (x) {}
};
constexpr S s (-1);        // expected: error (pre violated in CE)

struct T {
  int v;
  constexpr T (int x) post (v == 99) : v (x) {}
};
constexpr T t (1);         // expected: error (post violated in CE)

struct U {
  int v = 1;
  constexpr ~U () pre (v == 99) {}
};
constexpr bool fu () { U u; return true; }
static_assert (fu ());     // expected: error (pre on dtor violated in CE)
