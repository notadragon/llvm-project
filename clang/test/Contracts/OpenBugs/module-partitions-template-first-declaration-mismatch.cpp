// RUN: rm -rf %t
// RUN: mkdir -p %t
// RUN: split-file %s %t
// RUN: %clang_cc1 -std=c++26 -fcontracts %t/a.cppm -emit-module-interface -o %t/p-a.pcm
// RUN: %clang_cc1 -std=c++26 -fcontracts %t/b.cppm -emit-module-interface -o %t/p-b.pcm
// RUN: %clang_cc1 -std=c++26 -fcontracts -fprebuilt-module-path=%t %t/p.cppm -emit-module-interface -o %t/p.pcm
// RUN: %clang_cc1 -std=c++26 -fcontracts -fprebuilt-module-path=%t %t/use.cpp -fsyntax-only -verify
// XFAIL: *

// OPEN BUG (CLANG-968 in this fork's open-issues/).
//
// Two partitions each declare a function template first, with different
// preconditions.  [dcl.contract.func] requires no diagnostic, but where an
// importer sees both declarations the mismatch is diagnosed for a function
// (module-partitions-first-declaration-mismatch.cpp) and should be for a
// function template too; it is accepted silently.  When this is fixed the
// XFAIL becomes an XPASS.

//--- a.cppm
export module p:a;
export template <class T> T tmpl(T x) pre(x > T{});

//--- b.cppm
export module p:b;
export template <class T> T tmpl(T x) pre(x >= T{});

//--- p.cppm
export module p;
export import :a;
export import :b;

//--- use.cpp
import p;
int main() { return tmpl(1); }
// expected-error@b.cppm:2 {{function redeclaration differs in contract specifier sequence}}
// expected-note@b.cppm:2 {{in contract specified here}}
// expected-note@a.cppm:2 {{contract previously specified with a non-equivalent condition}}
