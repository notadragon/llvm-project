// A result binding is a local entity ([basic.pre]) and so can be captured.
// (1) Constant evaluation of a lambda that uses r implicitly fails on Clang:
//     VisitResultNameDecl builds the lvalue against Info.CurrentCall, which is
//     the lambda's frame, not the function's (run time is fine).
// (2) Clang rejects an explicit capture: "'r' in capture list does not name a
//     variable".
// clang++ -std=c++26 -fcontracts -fsyntax-only ce-result-name-in-lambda.cpp
// g++ -std=c++26 -fcontracts -fsyntax-only ce-result-name-in-lambda.cpp   (accepts)
constexpr int fl (const int x) post (r : [&] { return r == x; } ()) { return x; }
static_assert (fl (4) == 4);                                  // expected: OK
constexpr int fc (const int x) post (r : [r] { return r > 0; } ()) { return x; }
static_assert (fc (4) == 4);                                  // expected: OK
