// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p4405 -fcontract-evaluation-semantic=prove -triple x86_64-unknown-linux-gnu -emit-llvm-only -verify %s

// P4405 stage 2: folding happens per template instantiation, after
// substitution, so one instantiation can be proven and another always false
// or unproven.  An uninstantiated template is not diagnosed.  Each
// instantiation's diagnostics are followed by its note, once (CLANG-830).
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p4405-fold-template.C (GCC
// folds x == x for an integer, so there only g(1.0) leaves it unproven;
// Clang folds it for neither)

template <int N>
void f() {
  contract_assert(N > 0);       // expected-error {{contract predicate is always false}}
}

template <class T>
T g(T x)
  pre(sizeof(T) >= 4)           // expected-error {{contract predicate is always false}}
  pre(x == x)                   // expected-error 3 {{contract assertion cannot be proven}}
{
  return x;
}

template <class T>
void never_used(T) {
  contract_assert(false);
}

void use() {
  f<1>();                       // proven
  f<0>();                       // the "always false" above; expected-note {{in instantiation of function template specialization 'f<0>' requested here}}
  g(1);                         // sizeof (int) >= 4 proven; x == x not; expected-note {{in instantiation of function template specialization 'g<int>' requested here}}
  g('c');                       // sizeof (char) is 1: the "always false" above; expected-note {{in instantiation of function template specialization 'g<char>' requested here}}
  g(1.0);                       // a double may be a NaN: x == x unproven; expected-note {{in instantiation of function template specialization 'g<double>' requested here}}
}
