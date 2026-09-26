// A postcondition naming the result of a reference-returning constexpr function,
// evaluated during constant evaluation.
// clang++ -std=c++26 -fcontracts -fsyntax-only ce-post-reference-result.cpp
// g++ -std=c++26 -fcontracts -fsyntax-only ce-post-reference-result.cpp
// Clang (assertions build): Assertion `RND->getType().isTriviallyCopyableType(...)'
// failed in EvaluatePostContracts.  GCC: accepts.
constexpr const int &pick (const int &a) post (r : r > 0) { return a; }
constexpr int g = 5;
constexpr int v = pick (g);                // expected: OK
static_assert (v == 5);
constexpr int z = 0;
constexpr int bad = pick (z);              // expected: error (r > 0 is false)
