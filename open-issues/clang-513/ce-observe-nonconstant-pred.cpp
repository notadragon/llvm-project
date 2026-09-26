// [basic.contract.eval]: a predicate that is not a core constant expression in a
// manifestly constant-evaluated context is a contract violation; under observe
// that is a diagnostic and evaluation continues, so y is a constant.
// clang++ -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -fsyntax-only ce-observe-nonconstant-pred.cpp
// g++ -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -fsyntax-only ce-observe-nonconstant-pred.cpp
int g (int x) { return x; }                       // not constexpr
constexpr int f (int x) pre (g (x) > 0) { return x; }
constexpr int y = f (1);                          // expected: warning only
static_assert (y == 1);
constexpr int h (int x) { contract_assert (g (x) > 0); return x; }
constexpr int z = h (1);                          // expected: warning only
// Same root through the constant-initialization recheck (SemaDecl
// CheckCompleteVariableDeclaration -> recheckForConstantInitialization):
// Clang: "initialization of constant-initialized variable failed".
int g2 = f (1);                                   // expected: warning only
