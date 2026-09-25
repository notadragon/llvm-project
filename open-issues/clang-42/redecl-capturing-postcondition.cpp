// CLANG-42: a redeclaration repeating a capturing postcondition token for
// token is rejected.  Expected: accepted, returns 0.  Actual: "function
// redeclaration differs in contract specifier sequence ... contract
// previously specified with a non-equivalent condition".
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontracts-p3098 redecl-capturing-postcondition.cpp
int f(int x) post [x] (r : r == x + 1);
int f(int x) post [x] (r : r == x + 1) { return x + 1; }
int main() { return f(1) - 2; }
