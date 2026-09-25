// CLANG-44: after a malformed postcondition capture, the predicate is parsed
// outside the parameter scope.  Expected: only "expected identifier" on k.
// Actual: also "use of undeclared identifier 'x'".  (f, g and h show the
// default-capture paths, which recover without a cascade.)
// clang++ -std=c++26 -fcontracts -fcontracts-p3098 -fsyntax-only postcondition-capture-error-recovery.cpp
int f(int x) post[=](x > 0);
int g(int x) post[&](x > 0);
int h(int x) post[=](r > 0);
int k(int x) post[1](x > 0);
