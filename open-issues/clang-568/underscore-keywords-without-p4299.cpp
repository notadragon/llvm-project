// CLANG-568: _Pre / _Post / _ContractAssert are the C spellings (D4299) and
// must be keywords only with -fcontracts-p4299 (in C or C++); ruled in
// DECISIONS.md I3.  Clang makes them keywords in every C++ compile with
// contracts on.
//
// clang++ -std=c++26 -fcontracts -fsyntax-only underscore-keywords-without-p4299.cpp
//   -> error: expected unqualified-id (line 13), expected expression (line 14).
//      Expected: clean (they are ordinary, if reserved, identifiers).
// clang++ -std=c++26 -fcontracts -DUSE underscore-keywords-without-p4299.cpp && ./a.out
//   -> "pre(x > 0) failed", abort: parsed as a precondition.
// GCC: clean / "expected initializer before '_Pre'".
#ifndef USE
int _Pre = 1, _Post = 2, _ContractAssert = 3;
int g() { return _Pre + _Post + _ContractAssert; }
#else
void f(int x) _Pre(x > 0) {}
int main() { f(-1); }
#endif
