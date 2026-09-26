// P3097: a call through B& checks B::f's (interface) precondition as well as the
// final overrider's.  In constant evaluation the interface contract is skipped.
// clang++ -std=c++26 -fcontracts-p3097 -fsyntax-only ce-virtual-interface-pre.cpp
// g++ -std=c++26 -fcontracts -fcontracts-p3097 -fsyntax-only ce-virtual-interface-pre.cpp
struct B { constexpr virtual int f (int x) pre (x > 0) { return x; } };
struct D : B { constexpr int f (int x) override { return x; } };
constexpr int t () { D d; B &b = d; return b.f (-1); }
constexpr int v = t ();    // expected: error (B::f's pre is violated)
int rt () { D d; B &b = d; return b.f (-1); }  // run time: checked (control)
