// RUN: rm -rf %t
// RUN: mkdir -p %t
// RUN: split-file %s %t
// RUN: %clang_cc1 -std=c++26 -fcontracts -triple x86_64-unknown-linux-gnu \
// RUN:   -fcontract-evaluation-semantic=ignore \
// RUN:   %t/M.cppm -emit-module-interface -o %t/M.pcm
// RUN: %clang_cc1 -std=c++26 -fcontracts -triple x86_64-unknown-linux-gnu \
// RUN:   -fcontract-evaluation-semantic=ignore %t/M.pcm -emit-llvm -o - \
// RUN:   | FileCheck %s --check-prefix=IGNORE
// RUN: %clang_cc1 -std=c++26 -fcontracts -triple x86_64-unknown-linux-gnu \
// RUN:   -fcontract-evaluation-semantic=observe %t/M.pcm -emit-llvm -o - \
// RUN:   | FileCheck %s --check-prefix=OBSERVE
// XFAIL: *

// WATCH (CLANG-948 in this fork's open-issues/).  In the two-phase build of
// a named module, the module file is itself compiled to code in the second
// phase; the evaluation semantic of that command applies to the functions
// defined in the module.  The module's functions are always compiled with
// enforce, whatever either phase was given.  When the second phase's
// semantic applies, this XFAIL becomes an XPASS, the signal to close the
// bug.

//--- M.cppm
export module M;
export int f(int x) pre(x > 0) { return x; }

// IGNORE-NOT: __cxa_contract_violation
// OBSERVE: __cxa_contract_violation_pre_observe
