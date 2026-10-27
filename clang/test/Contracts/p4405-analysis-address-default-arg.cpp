// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4405 %libcxx_flags -fsyntax-only -Xclang -verify %s
// REQUIRES: contracts-libcxx

// D4405 ("Taking the address of a function whose preconditions must be
// proven"): a default argument that takes the address of a function takes
// it at each call that uses the default argument, and its semantic
// constraints are checked where it is written ([dcl.fct.default]), so that
// is where it is diagnosed -- an error for always_prove, a
// -Wcontract-unanalyzed warning for always_diagnose -- once, whether or not
// a call uses it, and not again at the calls.  A default argument of a
// template is diagnosed where it is instantiated (for a call that uses it),
// as everything in a template is; one never instantiated is not.  A
// default argument in an unevaluated operand takes no address.
// (CLANG-855: a default argument was diagnosed nowhere.)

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

void fp(int x) pre<always_prove>(x > 0);   // expected-note 7 {{precondition here}}
void fd(int x) pre<always_diagnose>(x > 0); // expected-note 2 {{precondition here}}

void a(void (*p)(int) = &fp);  // expected-error {{taking the address of 'fp', whose precondition must be proven at each call}}
void b(void (*p)(int) = fp);   // expected-error {{taking the address of 'fp', whose precondition must be proven at each call}}
void c(void (*p)(int) = fd);   // expected-warning {{calls through the address of 'fd' do not analyze its preconditions}}
void d(void (&r)(int) = fp);   // expected-error {{taking the address of 'fp', whose precondition must be proven at each call}}
void unused(void (*p)(int) = &fd); // expected-warning {{calls through the address of 'fd' do not analyze its preconditions}}
void e(unsigned long n = sizeof(&fp));

struct S {
  void m(void (*p)(int) = &fp); // expected-error {{taking the address of 'fp', whose precondition must be proven at each call}}
};

template <class T> void t(void (*p)(int) = &fp); // expected-error {{taking the address of 'fp', whose precondition must be proven at each call}}
template <class T> void never(void (*p)(int) = &fp);

template <class T> struct U {
  void m(void (*p)(int) = &fp); // expected-error {{taking the address of 'fp', whose precondition must be proven at each call}}
};

void use(S &s, U<int> &u) {
  a();
  a();
  b();
  c();
  d();
  e();
  s.m();
  t<int>(); // expected-note {{in instantiation of default function argument expression for 't<int>' required here}}
  u.m(); // expected-note {{in instantiation of default function argument expression for 'm<int>' required here}}
  auto l = [](void (*p)(int) = &fp) {}; // expected-error {{taking the address of 'fp', whose precondition must be proven at each call}}
  l();
}
