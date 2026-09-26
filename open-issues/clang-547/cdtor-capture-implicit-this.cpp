// g-b: implicit `this` in a postcondition capture initializer of a
// constructor / destructor.  D3098R3 wording ([expr.prim.id.general], branch
// d3098r3-wording) makes the implicit (*this) transformation ill-formed in
// "the initializer of a postcondition capture ... of a constructor", and in
// "the predicate of a postcondition assertion of a destructor" -- not in a
// destructor's capture initializer, which runs at entry while the object is
// alive.
//   A1: ctor capture `[c = v]'   -> ill-formed
//   A2: dtor capture `[c = v]'   -> OK
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3098 -fsyntax-only cdtor-capture-implicit-this.C
//        (with -fcontract-checks-outlined GCC also prints "confused by earlier errors, bailing out")
// Clang: $C/bin/clang++ -std=c++26 -fcontracts -fcontracts-p3098 -fsyntax-only cdtor-capture-implicit-this.C
struct A1 {
  int v = 0;
  A1 () post [c = v] (c == 0) {}          // Error, implicit this in ctor capture
};
struct A2 {
  int v = 0;
  ~A2 () post [c = v] (c == 0) {}         // OK
};
