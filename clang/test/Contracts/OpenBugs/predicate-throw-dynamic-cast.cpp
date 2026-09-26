// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-485 in this fork's open-issues/): a predicate that can throw
// only through a dynamic_cast to a reference (std::bad_cast) is emitted without
// the evaluation_exception try/catch, because CodeGen's StmtCanThrow does not
// recognise it, so the exception escapes the function instead of reaching the
// violation handler.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-predicate-throw-not-detected.C,
// an expected pass.

#include <contracts>
#include <new>
#include <typeinfo>

static int handled = 0;
void handle_contract_violation(const std::contracts::contract_violation &v) {
  if (v.detection_mode() ==
      std::contracts::detection_mode::evaluation_exception)
    ++handled;
}

struct B { virtual ~B() = default; };
struct D : B {};
const B gb{};
bool f(int x) pre(&dynamic_cast<const D &>(gb) != nullptr) { return x; }

int main() {
  int escaped = 0;
  try { f(-1); } catch (...) { escaped = 1; }
  if (handled != 1 || escaped != 0)
    __builtin_abort();
}
