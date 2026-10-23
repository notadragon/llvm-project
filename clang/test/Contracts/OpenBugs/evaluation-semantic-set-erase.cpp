// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 %libcxx_flags \
// RUN:   -fsyntax-only %s
// REQUIRES: contracts-libcxx
// XFAIL: *

// OPEN BUG (CLANG-827 in this fork's open-issues/): P3400
// [support.contract.control.semset.mod] names the member that takes a semantic
// out of an evaluation_semantic_set erase(evaluation_semantic); libc++
// provides it only under its earlier name, remove.

#include <contracts>

using std::contracts::evaluation_semantic;
using std::contracts::evaluation_semantic_set;

consteval bool erase_works() {
  evaluation_semantic_set s{evaluation_semantic::ignore,
                            evaluation_semantic::observe};
  s.erase(evaluation_semantic::observe);
  return !s.contains(evaluation_semantic::observe) &&
         s.contains(evaluation_semantic::ignore) && s.size() == 1;
}
static_assert(erase_works());
