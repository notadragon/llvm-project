// RUN: %clangxx -std=c++26 -fcontracts %libcxx_flags -fsyntax-only -Xclang -verify -DHDR_VERSION %s
// RUN: %clangxx -std=c++26 -fcontracts %libcxx_flags -fsyntax-only -Xclang -verify %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-536 in this fork's open-issues/): libc++ does not define
// __cpp_lib_replaceable_contract_violation_handler, which <version> and
// <contracts> must define (202603L when the violation handler is
// replaceable, as libc++'s is).
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-ftm-replaceable-handler.C
// (expected pass: libstdc++ defines it).

#ifdef HDR_VERSION
#include <version>
#else
#include <contracts>
#endif

#if !defined(__cpp_lib_replaceable_contract_violation_handler) ||             \
    __cpp_lib_replaceable_contract_violation_handler != 202603L
#error "__cpp_lib_replaceable_contract_violation_handler"
#endif
