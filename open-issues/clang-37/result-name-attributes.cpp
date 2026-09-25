// CLANG-37: a result-name-introducer with an attribute-specifier-seq is
// rejected.  Expected: accepted, exit 0.  Actual: "use of undeclared
// identifier 'r'", "an attribute list cannot appear here", "expected ')'".
// clang++ -std=c++26 -fcontracts result-name-attributes.cpp
int f(int x) post(r [[maybe_unused]] : r > 0) { return x; }
int main() { return f(1) - 1; }
