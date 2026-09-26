// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3098 -fcontract-evaluation-semantic=enforce %libcxx_flags -o %t && %t

// Mirror of an open GCC bug (GCC-534 in that fork): a lambda with a deduced
// return type and a postcondition with a capture crashes GCC.  Clang accepts
// it and evaluates the capture and the predicate, and this pins that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-lambda-deduced-return-capture.C

static int inits = 0;
int init() { ++inits; return 1; }

int main() {
  auto lam = [](int x) post [c = init()] (c == 1) { return x; };
  if (lam(7) != 7 || inits != 1)
    __builtin_abort();
}
