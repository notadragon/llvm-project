// RUN: %clangxx -std=c++26 %s -fno-exceptions -fcontracts -fcontracts-p3097 -fcontracts-p3098 -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t

// Postcondition captures (P3098), and contracts on virtual functions (P3097),
// under -fno-exceptions: the part of noexceptions-contracts.cpp that needs
// those papers.  P3098 gives captures a five-phase exception model, so it has
// to degrade sensibly when there are no exceptions at all.
//
// The POSTCONDITION CAPTURES below are the reason this file matters rather
// than merely duplicating the GCC mirror.  GCC rejects every capture shape
// outright with -fno-exceptions ("exception handling disabled, use
// '-fexceptions' to enable"), because its capture lowering builds the
// try/catch for a throwing capture initializer unconditionally.  Clang does
// not, so this file pins Clang's correct behaviour and stops it regressing
// to match -- the GCC mirror,
// g++.dg/contracts/cpp26/noexceptions-postcondition-capture.C, is an xfail
// for the same property.

#include <contracts>

static int violations = 0;

void handle_contract_violation(const std::contracts::contract_violation &) {
  ++violations;
}

// Postcondition captures, in every shape GCC rejects here.
struct Tracked {
  static int live;
  int v;
  Tracked(int v) : v(v) { ++live; }
  Tracked(const Tracked &o) : v(o.v) { ++live; }
  ~Tracked() { --live; }
};
int Tracked::live = 0;

struct TrivialDtor {
  int v;
};

static int scalar_capture(const int x) post[old = x](old == x) { return x; }

static int trivial_dtor_capture(const int x)
    post[old = TrivialDtor{x}](old.v == x) {
  return x;
}

static int non_trivial_capture(const int x) post[old = Tracked(x)](old.v == x) {
  return x;
}

static int several_captures(const int x) post[a = x, b = x + 1](a + 1 == b) {
  return x;
}

struct Base {
  virtual int f(const int x) pre(x > 0) post(r : r > 0) { return x; }
  virtual ~Base() = default;
};

struct Derived : Base {
  int f(const int x) override { return x; }
};

struct VirtualCapture {
  virtual int f(const int x) post[old = x](old == x) { return x; }
  virtual ~VirtualCapture() = default;
};

int main() {
  int before;

  before = violations;
  if (scalar_capture(4) != 4 || trivial_dtor_capture(4) != 4)
    __builtin_abort();
  if (non_trivial_capture(4) != 4 || several_captures(4) != 4)
    __builtin_abort();
  if (violations != before)
    __builtin_abort();
  if (Tracked::live != 0) // the capture was destroyed
    __builtin_abort();

  {
    VirtualCapture vc;
    VirtualCapture *pv = &vc;
    before = violations;
    if (pv->f(4) != 4 || violations != before)
      __builtin_abort();
  }

  Derived d;
  Base *p = &d;
  before = violations;
  p->f(1);
  if (violations != before)
    __builtin_abort();
  before = violations;
  p->f(-1);
  if (violations - before != 2)
    __builtin_abort();

  return 0;
}
