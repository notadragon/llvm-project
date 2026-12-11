// RUN: %clang_cc1 -std=c++26 -fcontracts -triple x86_64-unknown-linux-gnu -emit-llvm -o /dev/null -verify -DFUNCTION %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -triple x86_64-unknown-linux-gnu -emit-llvm -o /dev/null -verify -DASSERTION %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -triple x86_64-unknown-linux-gnu -emit-llvm -o /dev/null -verify -DTEMPLATE %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -triple x86_64-unknown-linux-gnu -emit-llvm -o /dev/null -verify -DMEMBER %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -triple x86_64-unknown-linux-gnu -emit-llvm -o /dev/null -verify -DDECLARATION %s
// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify=syntax -DFUNCTION -DASSERTION -DTEMPLATE -DMEMBER -DDECLARATION %s

// Code generation for contract assertions is not yet implemented, so a
// contract assertion that reaches code generation is an error rather than
// being dropped.  Nothing is diagnosed without code generation.
// syntax-no-diagnostics

#ifdef FUNCTION
int f(int x)
  pre(x > 0)      // expected-error {{cannot compile this contract assertion yet}}
  post(r : r > 0) // expected-error {{cannot compile this contract assertion yet}}
{
  return x;
}
#endif

#ifdef ASSERTION
int g(int x) {
  contract_assert(x > 0); // expected-error {{cannot compile this contract assertion yet}}
  return x;
}
#endif

#ifdef TEMPLATE
template <class T>
T t(T x) pre(x > 0) { // expected-error {{cannot compile this contract assertion yet}}
  return x;
}
int use_t() { return t(1); }
#endif

#ifdef MEMBER
struct S {
  int m(int x) pre(x > 0); // expected-error {{cannot compile this contract assertion yet}}
};
int S::m(int x) { return x; }
#endif

#ifdef DECLARATION
// Only a function's definition evaluates its contract assertions, so a call to
// one declared here generates none.
// expected-no-diagnostics
int d(int x) pre(x > 0);
int use_d() { return d(1); }
#endif
