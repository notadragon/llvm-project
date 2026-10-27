// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4405 %libcxx_flags -fsyntax-only -Xclang -verify %s
// REQUIRES: contracts-libcxx

// D4405R0 section 2.1 ("Taking the address of a function whose
// preconditions must be proven"; DECISIONS.md E146 (a)): the definition of
// an object of static or thread storage duration is treated as taking the
// address of its destructor, which the implementation calls at exit or when
// the thread ends, with no caller in the program to analyze the call.  So
// it is an error when a precondition of the destructor allows no runtime
// semantic and is analyzed with prove (always_prove), and otherwise a
// -Wcontract-unanalyzed warning when one is analyzed with prove or diagnose
// (always_diagnose): at namespace scope, a static local, a static data
// member's definition (out of line, or inline), thread_local objects, and
// arrays of such a class.  Not diagnosed: a declaration that is not a
// definition, an automatic object (its destructor call is analyzed where
// it is made), a destructor whose precondition is not analyzed, an object
// never destroyed ([[clang::no_destroy]]) or with constant destruction,
// and a template's definition -- its instantiations are, each once.
// (CLANG-861: no such definition was diagnosed.)
//
// Constant destruction (DECISIONS.md E149 (a), the Divergences row
// CLANG-865): Clang does not destroy a non-constexpr object whose
// destruction is a constant expression, so `DC c2;' is not diagnosed;
// gnu_gcc evaluates constant destruction only for a constexpr variable, so
// it registers c2's destructor and diagnoses it.  A destructor precondition
// that is not a core constant expression makes the destruction non-constant
// (CLANG-862), so `DG g1;' is destroyed through the address and diagnosed.
// Temporaries of static storage duration are
// p4405-analysis-address-static-temp.cpp; the code generation of arrays,
// p4405-analysis-static-array-dtor.cpp.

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

int g;

struct DP {
  ~DP() pre<always_prove>(g > 0); // expected-note 10 {{precondition here}}
};
struct DD {
  ~DD() pre<always_diagnose>(g > 0); // expected-note 2 {{precondition here}}
};
struct DI {
  ~DI() pre(g > 0);
};
struct DC {
  constexpr ~DC() pre<always_prove>(true) {}
};
struct DG {
  constexpr ~DG() pre<always_prove>(g > 0) {} // expected-note {{precondition here}}
};

DP p1;  // expected-error {{taking the address of '~DP', whose precondition must be proven at each call}} expected-note {{'p1', of static storage duration, is destroyed by a call through the address of its destructor}}
DD d1;  // expected-warning {{calls through the address of '~DD' do not analyze its preconditions}} expected-note {{'d1', of static storage duration, is destroyed by a call through the address of its destructor}}
DI i1;
DP pa[2]; // expected-error {{taking the address of '~DP', whose precondition must be proven at each call}} expected-note {{'pa', of static storage duration, is destroyed by a call through the address of its destructor}}
thread_local DP t1; // expected-error {{taking the address of '~DP', whose precondition must be proven at each call}} expected-note {{'t1', of thread storage duration, is destroyed by a call through the address of its destructor}}
thread_local DD t2; // expected-warning {{calls through the address of '~DD' do not analyze its preconditions}} expected-note {{'t2', of thread storage duration, is destroyed by a call through the address of its destructor}}
extern DP e1;
[[clang::no_destroy]] DP nd;
constexpr DC c1;
DC c2;
DG g1; // expected-error {{taking the address of '~DG', whose precondition must be proven at each call}} expected-note {{'g1', of static storage duration, is destroyed by a call through the address of its destructor}}

struct S {
  static DP s1;
  static inline DP s2; // expected-error {{taking the address of '~DP', whose precondition must be proven at each call}} expected-note {{'s2', of static storage duration, is destroyed by a call through the address of its destructor}}
};
DP S::s1; // expected-error {{taking the address of '~DP', whose precondition must be proven at each call}} expected-note {{'s1', of static storage duration, is destroyed by a call through the address of its destructor}}

void f() {
  static DP sl; // expected-error {{taking the address of '~DP', whose precondition must be proven at each call}} expected-note {{'sl', of static storage duration, is destroyed by a call through the address of its destructor}}
  thread_local DP tl; // expected-error {{taking the address of '~DP', whose precondition must be proven at each call}} expected-note {{'tl', of thread storage duration, is destroyed by a call through the address of its destructor}}
  DP a;
  DI ai;
}

template <class T> void tf() {
  static DP st; // expected-error {{taking the address of '~DP', whose precondition must be proven at each call}} expected-note {{'st', of static storage duration, is destroyed by a call through the address of its destructor}}
}
template <class T> void never() { static DP sn; }

template <class T> struct TS {
  static inline DP si; // expected-error {{taking the address of '~DP', whose precondition must be proven at each call}} expected-note {{'si', of static storage duration, is destroyed by a call through the address of its destructor}}
};

template <class T> DP vt; // expected-error {{taking the address of '~DP', whose precondition must be proven at each call}} expected-note {{'vt<int>', of static storage duration, is destroyed by a call through the address of its destructor}}

void use() {
  tf<int>(); // expected-note-re {{in instantiation of {{.*}} requested here}}
  tf<int>();
  (void)&TS<int>::si; // expected-note-re {{in instantiation of {{.*}} requested here}}
  (void)&vt<int>; // expected-note-re {{in instantiation of {{.*}} requested here}}
}
