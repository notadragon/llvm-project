// RUN: %clang -fcontracts-p4299 %libcxx_flags %s -o %t && %t

// Mirror of an open GCC bug (GCC-560 in that fork): GCC's C front end emits
// the one parsed _Post predicate tree at every return, so a SAVE_EXPR in it
// (here from GNU "?:") is evaluated only on the first return path and read
// uninitialised on the others.  Clang evaluates the predicate afresh at each
// return; this pins that.
//
// Mirror: gcc/testsuite/gcc.dg/contracts/open-bug-c-post-shared-save-expr.c

#include <contracts.h>

static int calls = 0;
static int count(void) { return ++calls; }

int f(int x) _Post(r: __extension__(count() ?: 1) > 0) {
  if (x > 10)
    return 1;
  return x;
}

int main(void) { return f(3) == 3 && calls == 1 ? 0 : 1; }
