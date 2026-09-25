// clang -cc1 -std=c++26 -fcontracts -fcontracts-p3098 -fcontracts-p3099 -ast-list ast-traversal-skips-contract-parts.cpp
//   -> f x r y   (no c)
// clang -cc1 ... -ast-dump -> no capture decl, no "msg"
int f(int x) post [c = x] (r : r == c, "msg") { return [y = x] { return y; }(); }
