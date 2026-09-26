// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontracts-p3100 \
//     -fcontract-configuration-file=enum-from-float.json enum-from-float.cpp \
//     && ./a.out
//
// P3100: static_cast from floating point to an enum without a fixed
// underlying type is "convert to the underlying type, then to the enum"
// ([expr.static.cast]); the second step is UB when out of range
// (ub:expr.static.cast.enum.outside.range), exactly as for an integer
// source.  The configuration observes the enum group and ignores
// ub:conv.fpint.  Expected: both casts reported.  GCC reports only A;
// Clang reports only A.

#include <cstdio>
enum E { a, b, c };           // range of values 0..3
volatile double d = 7.0;
volatile int i = 7;
int main ()
{
  E e1 = static_cast<E> (i);  // A: reported (integer source)
  E e2 = static_cast<E> (d);  // B: must be reported the same way
  std::printf ("%d %d\n", (int) e1, (int) e2);
}
