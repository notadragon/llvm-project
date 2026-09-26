// CLANG-541: a postcondition result name that conflicts with an init-capture
// of the enclosing lambda is ill-formed ([basic.scope.scope]) but accepted.
//
//   clang++ -std=c++26 -fcontracts -fsyntax-only result-name-shadows-lambda-capture.cpp
//
// Expected: an error on the lambda.  Seen: no diagnostic.  The parameter form
// (g) is diagnosed.
auto l = [x = 1] (int y) post (x: x > 0) { return y; };   // accepted
int g (int r) post (r: r > 0);                            // error (correct)
