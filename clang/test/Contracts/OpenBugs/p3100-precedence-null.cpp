// RUN: %clangxx -std=c++26 %s -fcontracts-p3100 -fcontracts-p4298 \
// RUN:   -fsanitize=null -fsanitize-semantic=null:noexcept_observe \
// RUN:   -fcontract-configuration-file=%S/p3100-precedence.json \
// RUN:   %libcxx_flags -o %t && %t

// Expected pass accompanying an open bug (CLANG-576 in this fork's
// open-issues/): where a P3100 implicit check and the sanitizer check are
// handled at the same place, the contract configuration must win (ruled in
// DECISIONS.md I11).  For a load through a null pointer Clang already does
// this; the test pins it (signed overflow, bounds and bool/enum loads are the
// p3100-precedence-*.cpp XFAILs).  The configuration selects noexcept_enforce,
// the sanitizer is routed at noexcept_observe; the handler exits 0 only when
// it sees the configuration's semantic.
//
// Mirror: gcc/testsuite/g++.dg/ubsan/open-bug-p3100-precedence-null.C in the
// gnu_gcc fork (expected pass).

#include <contracts>
#include <cstdlib>

void handle_contract_violation(const std::contracts::contract_violation &v) {
  // Exit 0 only for the configuration's semantic.
  std::_Exit(v.semantic() ==
                     std::contracts::evaluation_semantic::noexcept_enforce
                 ? 0
                 : 1);
}

__attribute__((noinline)) int op(int *p) { return *p; }

int main() {
  volatile int r = 0;
  r = op(nullptr);
  return 2; // no handler call at all
}
