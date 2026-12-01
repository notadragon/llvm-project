// RUN: rm -rf %t
// RUN: mkdir -p %t
// RUN: split-file %s %t
// RUN: cd %t
// RUN: %clang_cc1 -std=c++26 -fcontracts -emit-module-interface A.cppm -o M-A.pcm
// RUN: %clang_cc1 -std=c++26 -fcontracts -emit-module-interface B.cppm -o M-B.pcm
// RUN: %clang_cc1 -std=c++26 -fcontracts -emit-module-interface D.cppm -o N-A.pcm
// RUN: %clang_cc1 -std=c++26 -fcontracts -emit-module-interface C.cppm -o N-C.pcm
// RUN: not %clang_cc1 -std=c++26 -fcontracts -emit-module-interface \
// RUN:   -fmodule-file=M:A=M-A.pcm -fmodule-file=M:B=M-B.pcm M.cppm -o M.pcm 2>&1 \
// RUN:   | FileCheck M.cppm
// RUN: not %clang_cc1 -std=c++26 -fcontracts -emit-module-interface \
// RUN:   -fmodule-file=N:A=N-A.pcm -fmodule-file=N:C=N-C.pcm N.cppm -o N.pcm 2>&1 \
// RUN:   | FileCheck N.cppm
// XFAIL: *

// WATCH (CLANG-949 in this fork's open-issues/).  The named-module half:
// two partitions of one module each declaring f with a predicate
// containing a lambda are redeclarations attached to a named module, so a
// diagnostic is required ([dcl.contract.func]), and the rule is
// notadragon_wg21 DECISIONS.md E228.4/E233's (a repeated predicate with a
// lambda never matches).  As with header units, a primary interface
// importing both partitions is accepted when the spellings are identical,
// and rejected by upstream's ODR check of the closure type when the
// parameter is renamed.  Both must draw the contract-specifier diagnostic.
// When they do, this XFAIL becomes an XPASS, the signal to close the bug.

//--- A.cppm
export module M:A;
export int f(int x) pre([x] { return x > 0; }());

//--- B.cppm
export module M:B;
export int f(int x) pre([x] { return x > 0; }());

//--- M.cppm
// CHECK: error: function redeclaration differs in contract specifier sequence
export module M;
export import :A;
export import :B;
int use() { return f(1); }

//--- D.cppm
export module N:A;
export int f(int x) pre([x] { return x > 0; }());

//--- C.cppm
export module N:C;
export int f(int y) pre([y] { return y > 0; }());

//--- N.cppm
// CHECK: error: function redeclaration differs in contract specifier sequence
// CHECK-NOT: different definitions in different modules
export module N;
export import :A;
export import :C;
int use() { return f(1); }
