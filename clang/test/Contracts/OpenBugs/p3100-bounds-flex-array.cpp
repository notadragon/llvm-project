// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3100 -fcontract-configuration-file=%S/p3100-bounds-flex-array.json %libcxx_flags -o %t && %t

// Mirror of an open GCC bug (GCC-568 in that fork): the P3100 array-bounds
// check must leave the flexible-array idioms -- a GNU zero-length trailing
// array and a trailing [1] array -- alone; under `ignore' GCC replaces every
// out-of-range index with 0.  Clang does not check them; this pins that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-p3100-bounds-flex-array.C
// in the gnu_gcc fork, which is xfail.

#include <cstdlib>
struct Z { int n; __extension__ int a[0]; };
struct One { int n; int a[1]; };
int main ()
{
  Z *z = (Z *) std::malloc (sizeof (Z) + 4 * sizeof (int));
  One *o = (One *) std::malloc (sizeof (One) + 4 * sizeof (int));
  for (int i = 0; i < 4; ++i)
    {
      z->a[i] = 10 * (i + 1);
      o->a[i] = 10 * (i + 1);
    }
  volatile int two = 2;
  if (z->a[two] != 30 || z->a[0] != 10)
    __builtin_abort ();
  if (o->a[two] != 30 || o->a[0] != 10)
    __builtin_abort ();
  std::free (z);
  std::free (o);
}
