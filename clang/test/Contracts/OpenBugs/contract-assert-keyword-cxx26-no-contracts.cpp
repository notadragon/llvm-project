// RUN: not %clang_cc1 -std=c++26 -fsyntax-only %s
// RUN: not %clang -std=c++26 -fno-contracts -fsyntax-only %s
// XFAIL: *

// WATCH (CLANG-951 in this fork's open-issues/).  contract_assert is a
// keyword in C++26 and later whether or not contracts are enabled
// (notadragon_wg21 DECISIONS.md E227.8), so it cannot name a variable.
// Without -fcontracts (cc1's default) or with -fno-contracts, C++26 treats
// it as an identifier and accepts the declaration.  The pre-C++11 half is
// contract-assert-keyword-cxx98-fcontracts.cpp.  When both commands reject
// it, this XFAIL becomes an XPASS, the signal to close the bug.

int contract_assert = 1;
