// DEFINE: %{cc} = %clangxx -std=c++26 %libcxx_flags -fsyntax-only -Xclang -verify %s
//
// RUN: %{cc} -fcontracts-p4451
// RUN: %{cc} -fcontracts-p3400 -DP3400
// RUN: %{cc} -fcontracts-p3400 -fcontracts-p4451 -DP3400
// RUN: %{cc} -fcontracts-p3850 -DP3400
// RUN: %{cc} -fcontracts -fcontracts-p4451
// REQUIRES: contracts-libcxx

// expected-no-diagnostics

// P4451: feature-test macros.  Under -fcontracts-p4451, and under
// -fcontracts-p3400 and -fcontracts-p3850, which imply it,
// __cpp_contracts and __cpp_lib_contracts are raised from P2900's 202502L
// (to a private date, not checked) and __clang_contracts_p4451 is defined;
// the P3400 library is there only with P3400.  (A later
// -fno-contracts-p4451: p4451-diag-no-flag.cpp.)
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/p4451-ftm.C, p4451-ftm-p3400.C
// and p4451-ftm-p3850.C

#include <contracts>  // `terminating`

#if !(__cpp_contracts > 202502L)
#error "__cpp_contracts"
#endif
#if !(__cpp_lib_contracts > 202502L)
#error "__cpp_lib_contracts"
#endif
#if !(__clang_contracts_p4451 > 0)
#error "__clang_contracts_p4451"
#endif
#if defined(P3400) != defined(__cpp_lib_contracts_labels)
#error "__cpp_lib_contracts_labels"
#endif

constexpr auto &t = std::contracts::labels::terminating;
