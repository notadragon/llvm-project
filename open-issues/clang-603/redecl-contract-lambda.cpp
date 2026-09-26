// CLANG-603: a redeclaration repeating a contract that contains a lambda is
// rejected, template or not.
//
// clang++ -std=c++26 -fcontracts -stdlib=libc++ -fsyntax-only redecl-contract-lambda.cpp
//   -> "method out-of-line definition differs in contract specifier
//      sequence" on line 12 (and on 14; "function redeclaration differs" on
//      16), note "contract previously specified with a non-equivalent
//      condition".  Expected: clean.
//   GCC accepts line 12 only (GCC-611).
bool g();
struct D { void h(int x) pre([] { return true; }()); };
void D::h(int x) pre([] { return true; }()) {}
struct C { void h() pre([] { return g(); }()); };
void C::h() pre([] { return g(); }()) {}
template <class T> T fa(T t) pre([&] { return t > 0; }());
template <class T> T fa(T t) pre([&] { return t > 0; }()) { return t; }
