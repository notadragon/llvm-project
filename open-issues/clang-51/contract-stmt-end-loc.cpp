// clang -cc1 -std=c++26 -fcontracts -ast-dump contract-stmt-end-loc.cpp | grep ContractStmt
//   -> <col:15, col:23> and <line:4:3, col:23>; the ')' is at col 27
void f(int x) pre(x > 0   ) {
  contract_assert(x > 0   );
}
