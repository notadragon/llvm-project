// [assertions.assert] p3: if __VA_ARGS__ does not expand to an
// assignment-expression, the program is ill-formed.  assert(a, b) is a
// comma expression, so it must be diagnosed.  Compare the stock assert.
// Clang: $C/bin/clang++ -std=c++26 $L -fsyntax-only [-fcontracts-p3290] cassert_comma.cpp
// GCC:   $G/bin/g++ -std=c++26 -fsyntax-only [-fcontracts-p3290] cassert_comma.cpp
#define __STDC_WANT_ASSERT_USES_CONTRACTS__ 1
#include <cassert>
constexpr bool ok() { assert(true); return true; }
static_assert(ok());
void f(int a, int b) {
  assert(a, b);   // expected: error (not an assignment-expression)
}
