// CLANG-38: the postcondition parameter rule tests isFunctionPointerType().
// Expected: f2 "must be declared const", f4 "cannot have a function type",
// f5 accepted.  Actual: f2 "cannot have a function type", f4 "must be
// declared const", f5 "cannot have a function type".
// clang++ -std=c++26 -fcontracts -fsyntax-only postcondition-function-param.cpp
void f2(int (*g)()) post(g != nullptr) {}
void f4(int g()) post(g != nullptr) {}
void f5(int (*const g)()) post(g != nullptr) {}
