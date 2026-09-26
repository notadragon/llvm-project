// CLANG-507: a labelled contract after a trailing return type that ends in a
// ptr-operator (`-> int&`, `-> int*`, `-> const int&`) is rejected; the same
// label after `-> int`, and the unlabelled `-> int& pre(x > 0)`, are fine.
//
// clang++ -std=c++26 -fcontracts -fcontracts-p3400 -fsyntax-only -DCASE=N trailing-return-ptr-operator-label.cpp
//   CASE=1 (`-> int&`) and CASE=2 (`-> int*`):
//     Clang: error: expected function body after function declarator
//     GCC:   error: expected initializer
//   CASE=3 (member, `-> const int&`):
//     Clang: error: expected ';' at end of declaration list
//     GCC:   error: expected ';' at end of member declaration (and cascade)
//   CASE=4 (controls): both accept.
struct obs_t { using assertion_control_object = obs_t; };
constexpr obs_t obs{};
int g;
#if CASE == 1
auto f(int x) -> int& pre<obs>(x > 0) { return g; }
#elif CASE == 2
auto h(int x) -> int* pre<obs>(x > 0) { return &g; }
#elif CASE == 3
struct S { auto m(int x) -> const int& pre<obs>(x > 0) { return g; } };
#elif CASE == 4
auto f(int x) -> int pre<obs>(x > 0) { return g; }
auto f2(int x) -> int& pre(x > 0) { return g; }
#else
#error define CASE
#endif
