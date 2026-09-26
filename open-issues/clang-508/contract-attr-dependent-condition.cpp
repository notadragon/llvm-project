// CLANG-508: the optional condition of [[clang::contract_semantic]] and
// [[clang::contract_message]] is evaluated when the attribute is parsed, even
// when it is value-dependent, so a template parameter cannot be used there.
//
// clang++ -std=c++26 -fcontracts -fsyntax-only contract-attr-dependent-condition.cpp
//   -> error: 'clang::contract_semantic' attribute requires an integer constant
//      error: 'clang::contract_message' attribute requires an integer constant
// GCC has no such attributes.
template <bool B> void f(int x) pre [[clang::contract_semantic("observe", B)]] (x > 0) {}
template <bool B> void g(int x) { contract_assert [[clang::contract_message("m", B)]] (x > 0); }
int main() { f<true>(1); g<true>(1); }
