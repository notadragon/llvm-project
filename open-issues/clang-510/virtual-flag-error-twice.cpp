// CLANG-510: in a class template whose member is known to be virtual at its
// definition, "contracts on virtual functions require '-fcontracts-p3097'" is
// issued at the definition and again at the member's instantiation.
//
// clang++ -std=c++26 -fcontracts -fsyntax-only virtual-flag-error-twice.cpp
//   -> two errors at line 12, the second "in instantiation of member function
//      'S<int>::f' requested here".
// GCC: one error ("contracts cannot be added to virtual functions").
struct B { virtual void f(int) = 0; };
template <class T> struct S : B {
  T m = 0;
  void f(int x) override pre(x > m) {}
};
int main() { S<int> s; s.f(1); }
