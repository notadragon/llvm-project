// RUN: %clangxx -fcontracts -fcontracts-p3098 -fcontract-evaluation-semantic=observe -g -std=c++26 -c %s -o /dev/null

// Code generation with debug information for a postcondition capture whose
// initializer may throw: its handler is emitted as IR with no statement of its
// own, so no lexical scope is opened for it (CLANG-129).  It must compile.
// The checks without captures are codegen-debug-info.cpp.

bool may_throw(int);
struct C { C(); C(const C &); };

void capture(C c) post [d = c] (true) {}
template <class T> void tmpl(const T x) pre(may_throw(x)) post [y = x] (y == x) {}
template void tmpl<int>(int);
