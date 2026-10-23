// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4298 \
// RUN:   -fcontracts-p4405 %libcxx_flags -fsyntax-only %s
// REQUIRES: contracts-libcxx
// XFAIL: *

// OPEN BUG (CLANG-825 in this fork's open-issues/):
// std::contracts::is_continuing is defined as !is_terminating, so it is
// true for assume.  P3400 [support.contract.control.semfun] makes it true
// for ignore, observe, and an implementation-defined semantic after whose
// contract violation execution continues with well-defined behaviour;
// continuing after a violation under assume is undefined behaviour, so
// is_continuing(assume) must be false.  assume is neither terminating nor
// continuing.  Every other assertion here holds today, so the file starts
// passing when the bug is fixed.
//
// unspecified is a "no semantic" sentinel; whether it is continuing is not
// settled (the literal text says false; DECISIONS.md E65 said continuing),
// so it is not asserted.
//
// GCC: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-is-continuing-assume.C
// (GCC-898).

#include <contracts>

using std::contracts::is_continuing;
using std::contracts::is_terminating;
using enum std::contracts::evaluation_semantic;

static_assert(is_continuing(ignore));
static_assert(is_continuing(observe));
static_assert(!is_continuing(enforce));
static_assert(!is_continuing(quick_enforce));
static_assert(is_continuing(noexcept_observe));
static_assert(!is_continuing(noexcept_enforce));
static_assert(is_continuing(prove));
static_assert(is_continuing(diagnose));

static_assert(!is_terminating(assume));
static_assert(!is_continuing(assume)); // fails today: CLANG-825
