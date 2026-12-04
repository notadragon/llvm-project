// RUN: %clangxx -fcontract-evaluation-semantic=enforce -std=c++26 %s -fcontracts -fcontracts-p3400 %libcxx_flags -o %t && %t

// A labelled contract condition that calls a constexpr function already
// called earlier in the same constant evaluation must still be constant: the
// shape the bug of contract-constexpr-repeat-call.cpp was reported from, a
// formatter's parse loop in the BDE contracts integration.  The observe label
// produced a spurious warning rather than an error under GCC, so it is worth
// its own case.
//
// Mirror of gnu_gcc's contract-constexpr-repeat-call.C.

#include <contracts>

using std::contracts::evaluation_semantic;

struct label_enforce {
  using assertion_control_object = label_enforce;
  constexpr evaluation_semantic compute_semantic(evaluation_semantic) const {
    return evaluation_semantic::enforce;
  }
};

struct label_observe {
  using assertion_control_object = label_observe;
  constexpr evaluation_semantic compute_semantic(evaluation_semantic) const {
    return evaluation_semantic::observe;
  }
};

struct view {
  const char *p;
  unsigned len;
  constexpr bool empty() const { return len == 0; }
  constexpr char front() const { return *p; }
  constexpr void advance() { ++p; --len; }
};

// Labelled forms.  The observe one produced a spurious warning rather than an
// error under GCC, so it is worth its own case.
constexpr unsigned step_labelled(view *v) {
  contract_assert<label_enforce{}>(!v->empty());
  unsigned c = v->front() == 'x' ? 1u : 0u;
  v->advance();
  return c;
}

constexpr unsigned step_labelled_observe(view *v) {
  contract_assert<label_observe{}>(!v->empty());
  unsigned c = v->front() == 'x' ? 1u : 0u;
  v->advance();
  return c;
}

// The driver: empty() is called in the loop condition, so by the time the
// contract's condition calls it the callee's result is already known to the
// evaluation.
template <unsigned (*STEP)(view *)>
constexpr unsigned count(const char *s, unsigned n) {
  view v{s, n};
  unsigned total = 0;
  while (!v.empty())
    total += STEP(&v);
  return total;
}

static_assert(count<step_labelled>("xyx", 3) == 2);
static_assert(count<step_labelled_observe>("xyx", 3) == 2);

int main() {
  if (count<step_labelled>("xyx", 3) != 2)
    __builtin_abort();
  return 0;
}

// REQUIRES: contracts-libcxx, native
