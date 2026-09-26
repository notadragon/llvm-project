// The locus of a function's name is immediately after the complete declarator
// ([basic.scope.pdecl]); the function-contract-specifier-seq follows the
// declarator ([dcl.decl] init-declarator), so the function can be named in its
// own contracts.  Clang: "use of undeclared identifier 'rec'".
// clang++ -std=c++26 -fcontracts -fsyntax-only self-name-in-contract.cpp
// g++ -std=c++26 -fcontracts -fsyntax-only self-name-in-contract.cpp   (accepts)
int rec (int x) pre (x == 0 || rec (x - 1) >= 0);
int rec2 (int x) pre (x == 0 || rec2 (x - 1) >= 0) { return x; }
constexpr int rec3 (const int x) post (r : x == 0 || rec3 (x - 1) == r - 1) { return x; }
static_assert (rec3 (3) == 3);
