// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontract-evaluation-semantic=enforce -emit-llvm-only %s
// XFAIL: *

// OPEN BUG (CLANG-626).  A variable declared in a GNU statement expression
// in the postcondition of a lambda with a deduced return type, naming its
// result, reaches code generation with an undeduced type ("undeduced type in
// IR-generation", CodeGenFunction.cpp).  With an explicit return type, or a
// statement expression without a declaration, it compiles
// (../stmt-expr-local-lambda-pre.cpp has the precondition case).  When this
// compiles, the XFAIL becomes an XPASS, which lit reports, and that is the
// signal to close the bug.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-stmt-expr-local-lambda-deduced-post.C,
// which GCC also fails (an ICE of its own in the gimplifier).

void f() {
  auto l = [](int x) post(r: ({ int z = r; z > 0; })) { return x; };
  l(1);
}
