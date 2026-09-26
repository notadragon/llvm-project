// A postcondition's result name, for a class-type result constructed in place
// into a subobject during constant evaluation.
// Clang: rejects o and arr (r designates the complete object, not the
// subobject: VisitResultNameDecl drops the result slot's designator) and accepts
// the invalid o2 (r.v reads Outer::a).  GCC: correct on all three.
// clang++ -std=c++26 -fcontracts -fsyntax-only ce-result-name-subobject.cpp
// g++ -std=c++26 -fcontracts -fsyntax-only ce-result-name-subobject.cpp
struct S { int v; };
constexpr S make (const int x) post (r : r.v == x) { return S{x}; }
struct Outer { int a; S s; };
constexpr Outer o{7, make (2)};      // expected: OK (r.v == 2)
static_assert (o.s.v == 2);
constexpr S arr[2] = {make (3), make (4)};
static_assert (arr[1].v == 4);
// accepts-invalid: r.v reads Outer::a (first field of the complete object)
constexpr S make7 (const int x) post (r : r.v == 7) { return S{x}; }
constexpr Outer o2{7, make7 (5)};    // expected: error (r.v is 5)
