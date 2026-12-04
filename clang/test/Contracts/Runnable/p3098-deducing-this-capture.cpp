// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3098 -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t

// A postcondition capture (P3098) whose initializer names a non-const
// by-value explicit object parameter: [dcl.contract.func]/7 constrains what
// the PREDICATE odr-uses, and this predicate names only `old`.  The capture
// sees the parameter before the body runs, and the body mutates the
// parameter, not the caller's object.  The rest of what an explicit object
// parameter denotes in a contract assertion is deducing-this-runtime.cpp.
//
// GCC mirror: g++.dg/contracts/cpp26/deducing-this-runtime.C

#include <contracts>

static int violations = 0;

void handle_contract_violation(const std::contracts::contract_violation &) {
  ++violations;
}

static int captured_old;

static bool note_old(int v) {
  captured_old = v;
  return true;
}

// A postcondition capture whose initializer names a non-const by-value
// explicit object parameter: [dcl.contract.func]/7 constrains what the
// PREDICATE odr-uses, and this predicate names only `old`.
struct Captured {
  int x = 5;

  int take(this Captured self) post[old = self.x](note_old(old)) {
    self.x = 77;
    return self.x;
  }
};

int main() {
  {
    Captured o;
    if (o.take() != 77)
      __builtin_abort();
    if (captured_old != 5)
      __builtin_abort();
    if (o.x != 5) // the body mutated the parameter, not the caller's object
      __builtin_abort();
  }

  if (violations != 0)
    __builtin_abort();
  return 0;
}
