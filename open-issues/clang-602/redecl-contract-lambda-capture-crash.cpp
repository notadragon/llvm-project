// CLANG-602: a lambda capturing a parameter, in the contract of an
// out-of-line declarator with a qualified name, crashes Clang.
//
// clang++ -std=c++26 -fcontracts -stdlib=libc++ -fsyntax-only redecl-contract-lambda-capture-crash.cpp
//   -> Assertion `idx < size()' failed (SmallVector<FunctionScopeInfo *>)
//      in Sema::tryCaptureVariable, parsing line 10's contract.  Each of the
//      four definitions crashes alone.  Expected: clean.
//   GCC rejects all four ("mismatched contract condition"), as it may.
template <class T> struct S { int f(int x) pre([&] { return x > 0; }()); };
template <class T> int S<T>::f(int x) pre([&] { return x > 0; }()) { return x; }
struct A { template <class T> T g(T x) pre([&] { return x > 0; }()); };
template <class T> T A::g(T x) pre([&] { return x > 0; }()) { return x; }
struct B { void h(int x) pre([&] { return x > 0; }()); };
void B::h(int x) pre([&] { return x > 0; }()) {}
namespace N { void h(int x) pre([&] { return x > 0; }()); }
void N::h(int x) pre([&] { return x > 0; }()) {}
