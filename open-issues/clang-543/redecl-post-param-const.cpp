// CLANG-543: a non-reference parameter odr-used in a postcondition must be
// const on every declaration of the function ([dcl.contract.func]; the note
// says this applies even to declarations without the postcondition).
//
//   clang++ -std=c++26 -fcontracts -fsyntax-only -DTC=1 redecl-post-param-const.cpp
//   clang++ -std=c++26 -fcontracts -fsyntax-only -DTC=2 redecl-post-param-const.cpp
//
// Expected: an error on the marked line of each case (GCC gives "value
// parameter 'x' used in a postcondition must be const").  Clang accepts both.
#if TC == 1
void f (const int x) post (x > 0);
void f (int x);                                // error expected
void f (const int x) {}
#elif TC == 2
template <class T> struct S { void m (const T x) post (x > 0); };
template <class T> void S<T>::m (T x) {}       // error expected
void u () { S<int>{}.m (1); }
#else
#error define TC
#endif
