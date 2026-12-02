// RUN: rm -rf %t
// RUN: mkdir -p %t
// RUN: split-file %s %t
// RUN: %clang_cc1 -std=c++26 -fcontracts -emit-module-interface %t/lambda.cppm -o %t/lambda.pcm 2>&1 | FileCheck %t/lambda.cppm
// RUN: %clang_cc1 -std=c++26 -fcontracts -emit-module-interface %t/static.cppm -o %t/static.pcm 2>&1 | FileCheck %t/static.cppm

// [basic.link] ignores only the function-body of a non-inline function when
// deciding whether a declaration exposes a TU-local entity, and a function
// contract specifier is not part of the function-body.  So an exported
// non-inline function whose precondition contains a lambda (a closure type
// defined outside a class-specifier, function body or initializer, which is
// TU-local) or names an internal-linkage function exposes a TU-local entity
// (notadragon_wg21 DECISIONS.md E235, the strict reading; CLANG-956: these
// were accepted silently).  Clang's -WTU-local-entity-exposure says so, as
// it does for the same entity in an inline function's body.  The lambda half
// is CLANG-966: E255 treats a contract specifier's contents as inline, so a
// lambda there is not TU-local
// (OpenBugs/module-contract-lambda-not-exposure.cpp).

//--- lambda.cppm
// CHECK: {{(warning|error): .*[Ee]xpos}}
export module M;
export int f(int x) pre([x] { return x > 0; }());
export int g(int x) pre([x] { return x > 0; }()) { return x; }

//--- static.cppm
// CHECK: {{(warning|error): .*[Ee]xpos}}
export module N;
static int s() { return 1; }
export int p(int x) pre(s() > 0);
export int q(int x) post(s() > 0) { return x; }
