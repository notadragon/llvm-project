// clang -cc1 -std=c++26 -fcontracts -emit-pch -o def.ast astimporter-contracts-unimported.cpp
// echo 'int g();' > empty.cpp
// clang -cc1 -std=c++26 -fcontracts -emit-obj -o /dev/null -ast-merge def.ast empty.cpp
//   -> SourceManager assertion in ContractStmt::getSourceText
int f(int x) pre(x > 0) { return x; }
