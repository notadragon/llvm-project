// RUN: not %clang_cc1 -std=c++98 -fcontracts -fsyntax-only %s
// RUN: not %clang_cc1 -std=c++03 -fcontracts -fsyntax-only %s
// XFAIL: *

// WATCH (CLANG-951 in this fork's open-issues/).  With -fcontracts,
// contract_assert is a keyword in every language mode (notadragon_wg21
// DECISIONS.md E227.8).  Before C++11 it is an ordinary identifier even
// with -fcontracts (../contract-assert-cxx98.cpp pins that and flips with
// the fix).  The C++26 half is contract-assert-keyword-cxx26-no-contracts.cpp.
// When it is rejected, this XFAIL becomes an XPASS, the signal to close the
// bug.

int contract_assert = 1;
