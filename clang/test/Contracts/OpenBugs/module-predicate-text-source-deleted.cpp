// RUN: rm -rf %t
// RUN: mkdir -p %t
// RUN: split-file %s %t
// RUN: %clang_cc1 -std=c++26 -fcontracts -triple x86_64-unknown-linux-gnu \
// RUN:   %t/C.cppm -emit-module-interface -o %t/C.pcm
// RUN: rm %t/C.cppm
// RUN: %clang_cc1 -std=c++26 -fcontracts -triple x86_64-unknown-linux-gnu \
// RUN:   -fmodule-file=C=%t/C.pcm %t/use.cpp -emit-llvm -o - | FileCheck %s
// XFAIL: *

// WATCH (CLANG-950 in this fork's open-issues/).  The text of a contract
// predicate, which the violation report carries, is re-read from the
// module's source file when an importer generates code for the module's
// inline function.  With the source gone, the importer stops with "cannot
// open file" and then asserts (PresumedLoc::getFilename); with the source
// changed, it would print the new text.  The text must come from the module
// file.  When it does, this XFAIL becomes an XPASS, the signal to close the
// bug.

//--- C.cppm
export module C;
export inline int g(int x) pre(x > 0) { return x; }

//--- use.cpp
import C;
int use() { return g(1); }

// CHECK: c"x > 0\00"
