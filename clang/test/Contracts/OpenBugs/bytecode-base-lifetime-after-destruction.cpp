// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify -verify-ignore-unexpected=note %s -fexperimental-new-constant-interpreter
// XFAIL: *

// OPEN BUG (CLANG-970 in this fork's bug-reports/; reproduces on stock).
//
// The bytecode interpreter does not end the lifetime of a base subobject
// when the object is destroyed, so a read of a base member afterwards is
// accepted: after an explicit destructor call, and in a destructor's
// postcondition, which runs after the bases are destroyed.  The default
// evaluator rejects both (this file passes without the interpreter flag).
// Notes are not checked: only that the errors are reported.
// When this is fixed the XFAIL becomes an XPASS.

struct B { int b = 1; };
struct D : B {
  int m = 2;
  constexpr ~D() {}
};
union U {
  D d;
  char c;
  constexpr U() : d() {}
  constexpr ~U() {}
};
constexpr int base_read() { U u; u.d.~D(); return u.d.b; }
constexpr int x = base_read(); // expected-error {{constexpr variable 'x' must be initialized by a constant expression}}

struct LateBase { int b = 1; };
struct LateDerived : LateBase {
  constexpr ~LateDerived() post(this->b == 1) {} // expected-error {{contract failed during execution of constexpr function}}
};
constexpr int gb() {
  LateDerived d;
  return 0;
}
constexpr int late_base = gb(); // expected-error {{constexpr variable 'late_base' must be initialized by a constant expression}}
