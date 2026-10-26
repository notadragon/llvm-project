// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4405 %libcxx_flags -fsyntax-only -Xclang -verify %s
// REQUIRES: contracts-libcxx

// D4405 ("Taking the address of a function whose preconditions must be
// proven"): converting a closure to a pointer to function takes the address
// of its function call operator -- a call through the pointer, or through
// the static invoker it may point to, has no analysis evaluation.  So it is
// an error when a precondition of the operator allows no runtime semantic
// and is analyzed with prove, and a -Wcontract-unanalyzed warning when one
// is otherwise analyzed with prove or diagnose: for a lambda, a C++23
// static lambda (whose conversion returns the operator itself) and a
// generic lambda (the specialization converted to).  The conversion
// functions themselves and the invoker's call of the operator, whose
// arguments are unknown, are not analyzed.  Neither is an unevaluated
// conversion.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p4405-analysis-lambda-address.C

#include <contracts>

using std::contracts::evaluation_semantic;
using std::contracts::evaluation_semantic_set;

struct always_prove_t {
  using assertion_control_object = always_prove_t;
  static constexpr evaluation_semantic_set
    allowed_semantics{evaluation_semantic::prove};
};
constexpr always_prove_t always_prove{};

struct always_diagnose_t {
  using assertion_control_object = always_diagnose_t;
  static constexpr evaluation_semantic_set
    allowed_semantics{evaluation_semantic::diagnose};
};
constexpr always_diagnose_t always_diagnose{};

auto unused = [](int x) pre<always_prove>(x > 0) { return x; };
auto unused_static = [](int x) static pre<always_prove>(x > 0) { return x; };

int use(int y) {
  auto l1 = [](int x) pre<always_prove>(x > 0) { return x; };   // expected-note {{precondition here}}
  int (*p1)(int) = l1; // expected-error {{taking the address of 'operator()', whose precondition must be proven at each call}}
  auto l2 = [](int x) static pre<always_prove>(x > 0) { return x; }; // expected-note {{precondition here}}
  int (*p2)(int) = l2; // expected-error {{taking the address}}
  auto l3 = [](auto x) pre<always_prove>(x > 0) { return x; };  // expected-note {{precondition here}}
  int (*p3)(int) = l3; // expected-error {{taking the address}}
  auto l4 = [](int x) pre<always_diagnose>(x > 0) { return x; }; // expected-note 2 {{precondition here}}
  int (*p4)(int) = +l4; // expected-warning {{calls through the address of 'operator()' do not analyze its preconditions}}
  auto p5 = static_cast<int (*)(int)>(l4); // expected-warning {{do not analyze}}
  auto l6 = [](auto x) static pre<always_diagnose>(x > 0) { return x; }; // expected-note {{precondition here}}
  long (*p6)(long) = l6; // expected-warning {{do not analyze}}
  auto l7 = [](int x) pre(x > 0) { return x; };
  int (*p7)(int) = l7;
  decltype(+l1) q = nullptr;
  (void)sizeof(+l2);
  int r = l1(1) + l2(2) + l3(3) + l4(4) + l6(6);
  return r + p1(y) + p2(y) + p3(y) + p4(y) + p5(y) + p6(y) + p7(y) +
         (q ? 1 : 0);
}

// In a template, at instantiation.
template <typename T> T in_template(T y) {
  auto l = [](T x) pre<always_prove>(x > 0) { return x; }; // expected-note {{precondition here}}
  T (*p)(T) = l; // expected-error {{taking the address}}
  return p(y);
}

template int in_template<int>(int); // expected-note {{in instantiation of function template specialization 'in_template<int>' requested here}}
