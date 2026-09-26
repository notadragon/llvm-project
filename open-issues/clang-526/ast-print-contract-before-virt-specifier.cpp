// -ast-print places the contract specifiers before override/final, which does
// not parse back ("'override' must appear before the function contract
// specifiers").  Also: a contract_assert is printed with no indent and no
// newline ("contract_assert(x != 0);    return x;").
// clang++ -std=c++26 -fcontracts-p3097 -Xclang -ast-print -fsyntax-only ast-print-contract-before-virt-specifier.cpp > out.cpp
// clang++ -std=c++26 -fcontracts-p3097 -fsyntax-only out.cpp     -> 2 errors
struct B { virtual int f (int x) const pre (x > 0) = 0; virtual int g (int x) pre (x > 0); };
struct D : B {
  int f (int x) const override final pre (x > 0);
  int g (int x) override pre (x > 0) { contract_assert (x != 0); return x; }
};
