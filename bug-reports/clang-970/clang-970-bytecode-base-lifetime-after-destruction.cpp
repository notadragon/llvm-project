// clang -cc1 -std=c++26 -fsyntax-only -fexperimental-new-constant-interpreter clang-970-bytecode-base-lifetime-after-destruction.cpp
// Expected: both x and y rejected (as the default evaluator does); the
// interpreter rejects only y.

struct B { int b = 1; };
struct D : B { int m = 2; constexpr ~D() {} };
union U { D d; char c; constexpr U() : d() {} constexpr ~U() {} };
constexpr int base_read() { U u; u.d.~D(); return u.d.b; }
constexpr int member_read() { U u; u.d.~D(); return u.d.m; }
constexpr int x = base_read();
constexpr int y = member_read();
