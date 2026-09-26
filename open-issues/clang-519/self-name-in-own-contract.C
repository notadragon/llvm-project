// A function names itself in its own contract.  The locus of the declaration
// is immediately after the complete declarator ([basic.scope.pdecl]); the
// function-contract-specifier-seq follows the declarator, so the name is in
// scope.
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fsyntax-only self-name-in-own-contract.C  -> ok
// Clang: $C/bin/clang++ -std=c++26 -fcontracts -fsyntax-only self-name-in-own-contract.C
//   -> error: use of undeclared identifier 'f' (and 'g')
constexpr int f (const int n) post (r : (n == 0 || f (n - 1) == n - 1) && r == n)
{ return n; }
static_assert (f (3) == 3);
int g (int n) pre (n == 0 || g (n - 1) >= 0);
