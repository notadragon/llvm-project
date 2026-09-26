// CLANG-566: [expr.prim.id.general] turns an id-expression naming a
// non-static member in a constructor precondition or destructor
// postcondition into this->m, which is ill-formed there -- but its own
// example marks `C(int) pre(sizeof(b) > 0);` "OK, b is not potentially
// evaluated" (ruled in DECISIONS.md I1: the restriction applies only when
// the id-expression is potentially evaluated).
//
// clang++ -std=c++26 -fcontracts -fsyntax-only ctor-pre-unevaluated-member.cpp
//   -> "cannot access non-static member 'b' in the precondition of a
//      constructor because no object is within its lifetime there" for
//      u1..u5.  Expected: clean.  (The potentially evaluated qualified form,
//      pre(C::b), is correctly rejected.)
//   GCC rejects u1..u3 and u5, accepts u4, and wrongly accepts pre(C::b).
struct C {
  bool b;
  int f() const;
  C(int) pre(sizeof(b) > 0);          // u1: OK, the standard's example
  C(float) pre(sizeof(f()) > 0);      // u2: OK, unevaluated
  C(double) pre(noexcept(f()));       // u3: OK, unevaluated
  C(unsigned) pre(requires { b; });   // u4: OK, unevaluated
  C(long) pre(&this->b);              // OK, accepted
};
struct D {
  bool b;
  ~D() post(sizeof(b) > 0);           // u5: OK, unevaluated
};
