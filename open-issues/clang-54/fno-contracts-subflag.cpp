// clang++ -std=c++23 -fcontracts-p3400 -fno-contracts-p3400 -fsyntax-only fno-contracts-subflag.cpp
//   -> accepted (should be a syntax error, as with no flags)
// clang++ -std=c++23 -fcontracts-p3400 -fno-contracts-p3400 -### fno-contracts-subflag.cpp
//   -> "-fcontracts" to cc1, "-lcontracts" to the linker
int f(int x) pre(x > 0) { return x; }
int main() { return f(1) - 1; }
