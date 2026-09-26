// CLANG-501: inside a requires-expression in a contract predicate of a
// template, a parameter is not constified, so `requires { ++x; }` is true.
//
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontract-evaluation-semantic=observe \
//   constify-requires-expr.cpp && ./a.out
//   Clang: violations reported for free_pre, body_assert and mem_pre;
//          mem_this (constified `this`) is right.
//   GCC:   no violations (correct).
//
// Inside a requires-expression in a contract predicate, a variable declared
// outside the contract is still const ([expr.prim.id.unqual]), so
// `requires { ++x; }` is false and every assertion below holds.
#include <cstdio>
template <class T> void free_pre(T x) pre(!requires { ++x; }) {}
template <class T> void body_assert(T x) { contract_assert(!requires { ++x; }); }
template <class T> struct S {
  void mem_pre(T x) pre(!requires { ++x; }) {}
  T m;
  void mem_this() pre(!requires { ++m; }) {}
};
int main() {
  free_pre(1);    std::puts("free_pre");
  body_assert(1); std::puts("body_assert");
  S<int> s{};
  s.mem_pre(1);   std::puts("mem_pre");
  s.mem_this();   std::puts("mem_this");
}
