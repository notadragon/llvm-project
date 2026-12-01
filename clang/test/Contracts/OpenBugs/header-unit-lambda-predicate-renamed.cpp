// RUN: rm -rf %t
// RUN: mkdir -p %t
// RUN: split-file %s %t
// RUN: cd %t
// RUN: %clang_cc1 -std=c++26 -fcontracts -Wno-experimental-header-units \
// RUN:   -emit-header-unit -xc++-user-header a.h -o a.pcm
// RUN: %clang_cc1 -std=c++26 -fcontracts -Wno-experimental-header-units \
// RUN:   -emit-header-unit -xc++-user-header b.h -o b.pcm
// RUN: %clang_cc1 -std=c++26 -fcontracts -Wno-experimental-header-units \
// RUN:   -fmodule-file=a.pcm -fmodule-file=b.pcm -fsyntax-only -verify use.cpp
// XFAIL: *

// WATCH (CLANG-949 in this fork's open-issues/).  First declarations of a
// function in different translation units must have the same function
// contract specifiers, where the predicates are compared as by the
// one-definition rule except that parameters may be renamed
// ([dcl.contract.func]).  Two header units declaring f with a predicate
// that captures the parameter in a lambda, under different parameter names,
// are rejected when both are imported: the closures' call operators are
// compared as ordinary ODR-checked lambdas, which have "different
// definitions in different modules".  When they merge, this XFAIL becomes an
// XPASS, the signal to close the bug.

//--- a.h
#pragma once
int f(int x) pre([x] { return x > 0; }());

//--- b.h
#pragma once
int f(int y) pre([y] { return y > 0; }());

//--- use.cpp
// expected-no-diagnostics
import "a.h";
import "b.h";
int use() { return f(1); }
