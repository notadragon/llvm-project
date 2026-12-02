// RUN: rm -rf %t
// RUN: mkdir -p %t
// RUN: split-file %s %t
// RUN: %clang_cc1 -std=c++26 -fcontracts -triple x86_64-unknown-linux-gnu \
// RUN:   %t/M.cppm -emit-module-interface -o %t/M.pcm
// RUN: %clang_cc1 -std=c++26 -fcontracts -triple x86_64-unknown-linux-gnu \
// RUN:   -fcontract-configuration-file=%t/observe.json %t/M.pcm -emit-llvm \
// RUN:   -o - | FileCheck %s
// XFAIL: *

// WATCH (CLANG-964 in this fork's open-issues/).  In the two-phase build of
// a named module, the command compiling the module file to code decides how
// the module's functions evaluate their contract assertions: its
// -fcontract-evaluation-semantic does (module-pcm-codegen-semantic.cpp,
// CLANG-948), but its P3595 configuration sources
// (-fcontract-configuration-file) are not honoured, so the default enforce
// semantic is used instead of the configured observe.  When the
// configuration applies, this XFAIL becomes an XPASS, the signal to close
// the bug.

//--- M.cppm
export module M;
export int f(int x) pre(x > 0) { return x; }

//--- observe.json
[ { "match": {}, "output": { "semantic": "observe" } } ]

// CHECK: __cxa_contract_violation_pre_observe
