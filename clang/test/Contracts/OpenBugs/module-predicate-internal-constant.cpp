// RUN: rm -rf %t
// RUN: mkdir -p %t
// RUN: split-file %s %t
// RUN: cd %t
// RUN: %clang_cc1 -std=c++26 -fcontracts -Wno-experimental-header-units -emit-header-unit -xc++-user-header a.h -o a.pcm
// RUN: %clang_cc1 -std=c++26 -fcontracts -Wno-experimental-header-units -emit-header-unit -xc++-user-header b.h -o b.pcm
// RUN: %clang_cc1 -std=c++26 -fcontracts -Wno-experimental-header-units -fmodule-file=a.pcm -fmodule-file=b.pcm use-hu.cpp -fsyntax-only -verify
// RUN: %clang_cc1 -std=c++26 -fcontracts m1.cppm -emit-module-interface -o m1.pcm
// RUN: %clang_cc1 -std=c++26 -fcontracts m2.cppm -emit-module-interface -o m2.pcm
// RUN: %clang_cc1 -std=c++26 -fcontracts -fmodule-file=m1=m1.pcm -fmodule-file=m2=m2.pcm use-gmf.cpp -fsyntax-only -verify
// XFAIL: *

// OPEN BUG (CLANG-967 in this fork's open-issues/).
//
// Two first declarations of `f` in different header units (or global module
// fragments) name, in the same predicate, a constexpr constant from an
// unnamed namespace.  Each translation unit has its own such constant, but
// [basic.def.odr] lets corresponding names in two definitions refer to
// different non-volatile const objects with internal linkage that have the
// same literal type and constant initializer and are not odr-used, so the
// predicates are the same and the declarations must be accepted.  They are
// rejected as a contract specifier mismatch.  When this is fixed the XFAIL
// becomes an XPASS.

//--- tl.h
#ifndef TL_H
#define TL_H
namespace { constexpr int kAnon = 3; }
#endif

//--- a.h
#include "tl.h"
int f(int x) pre(x > kAnon);

//--- b.h
#include "tl.h"
int f(int x) pre(x > kAnon);

//--- use-hu.cpp
// expected-no-diagnostics
import "a.h";
import "b.h";
int use() { return f(1); }

//--- m1.cppm
module;
#include "a.h"
export module m1;
export inline int use1() { return f(1); }

//--- m2.cppm
module;
#include "b.h"
export module m2;
export inline int use2() { return f(1); }

//--- use-gmf.cpp
// expected-no-diagnostics
import m1;
import m2;
int main() { return use1() + use2(); }
