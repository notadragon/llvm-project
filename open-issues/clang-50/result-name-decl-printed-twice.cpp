// clang -cc1 -std=c++26 -fcontracts -ast-print -ast-dump-filter result result-name-decl-printed-twice.cpp
//   -> int resultresult
int f(int x) post(result : result > 0) { return x; }
