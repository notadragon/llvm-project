// CLANG-506: a result binding is a local entity ([basic.pre]) and may be
// captured by a lambda in the postcondition (the standard's own example in
// [expr.prim.id.unqual] uses `post(r: [=] mutable { ++r; ... }())`).  Clang
// builds no capture for it.
//
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontract-evaluation-semantic=observe \
//   result-binding-in-lambda.cpp && ./a.out
//   Clang: "post(r: [&]{ return r; }() == 5) failed" and the same for f2
//          (the lambdas read garbage); f3 fails, correctly.
//   GCC:   only f3 is reported (correct).
// clang++ -std=c++26 -fcontracts -fsyntax-only -DBAD result-binding-in-lambda.cpp
//   Clang: b0, b1: error: 'r' in capture list does not name a variable;
//          b2 (`++r` through [&], r is const) accepted;
//          c1: static assertion expression is not an integral constant
//          expression, "in call to '[&] {}.operator()()'" (no captures).
//   GCC:   b0 and c1 accepted, b2 rejected (correct); b1 rejected ("increment
//          of read-only variable 'r'"), wrong: the closure member is not const.
#include <cstdio>
int f1() post(r: [&]{ return r; }() == 5) { return 5; }
int f2() post(r: [=]{ return r; }() == 5) { return 5; }
int f3() post(r: [&]{ return r; }() == 6) { return 5; }   // violation expected
#ifdef BAD
int b0() post(r: [r]{ return r; }() > 0) { return 1; }               // OK
int b1() post(r: [r]() mutable { return ++r; }() > 0) { return 1; }  // OK
int b2() post(r: [&]{ return ++r; }() > 0) { return 1; }             // error: r is const
constexpr int c1() post(r: [&]{ return r; }() == 5) { return 5; }
static_assert(c1() == 5);                                            // OK
#endif
int main() { std::printf("%d %d %d\n", f1(), f2(), f3()); }
