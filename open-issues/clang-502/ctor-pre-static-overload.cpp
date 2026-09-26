// CLANG-502: an unqualified call in a constructor precondition (or destructor
// postcondition) is ill-formed only "if overload resolution selects a
// non-static member function" ([over.call.func]/3).  A call whose overload set
// mixes static and non-static members, and which selects the static one, is
// well-formed, but Clang rejects it before overload resolution.
//
// clang++ -std=c++26 -fcontracts -fsyntax-only ctor-pre-static-overload.cpp
//   -> error: cannot access non-static member 'mixed' in the precondition of
//      a constructor because no object is within its lifetime there (line 17),
//      and the same "postcondition of a destructor" error (line 18).
//   GCC rejects both too.
struct S {
  bool mixed(int) const;
  static bool mixed(double);
  static bool sf(int);
  S(short) pre(sf(1));           // OK, accepted (control)
  S(char) pre(mixed(1.0));       // OK: selects the static overload
  ~S() post(mixed(1.0));         // OK: selects the static overload
};
