// RUN: %clang -fcontracts-p4299 -fsyntax-only -Xclang -verify %s

// Mirror of an open GCC bug (GCC-559 in that fork): GCC's C front end pushes
// the _Post result name into the function's outermost scope, so the body can
// name it, although D4299 scopes it to the postcondition predicate.  Clang
// rejects the use; this pins that.
//
// Mirror: gcc/testsuite/gcc.dg/contracts/open-bug-c-result-name-in-body.c

int f(void) _Post(r: r > 0) {
  return r; // expected-error {{use of undeclared identifier 'r'}}
}
