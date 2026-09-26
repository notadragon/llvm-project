// CLANG-509: a variable declared inside a GNU statement expression in a
// contract predicate is declared inside the contract, so it is not const.
//
// clang++ -std=c++26 -fcontracts -fsyntax-only stmt-expr-local-constified.cpp
//   -> error: cannot assign to variable 'i' because it is considered 'const'
//      inside of a contract
// GCC: accepts.
void f() { contract_assert(__extension__({ int i = 0; ++i; }) > 0); }
