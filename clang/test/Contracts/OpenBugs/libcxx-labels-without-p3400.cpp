// RUN: %clangxx -std=c++26 -fcontracts %libcxx_flags -fsyntax-only -Xclang -verify %s
// REQUIRES: contracts-libcxx
// XFAIL: *

// OPEN BUG (CLANG-883 in this fork's open-issues/).
//
// libc++'s <contracts> declares the P3400 labels namespace, and the std
// module exports it, whenever the header is used, with or without
// -fcontracts-p3400; only the contract_control directive is gated.  The
// labels are P3400's library and should follow it, as libstdc++'s do.
// When they are gated the error below is issued, the XFAIL becomes an
// XPASS, which lit reports.

#include <contracts>

auto x = std::contracts::labels::empty_label; // expected-error {{no member named 'labels'}}
