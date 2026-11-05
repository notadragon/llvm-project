// RUN: %clang_cc1 -std=c++26 -fcontracts -fcontracts-p3400 \
// RUN:   -fcontract-evaluation-semantic=enforce \
// RUN:   -fcontract-group-evaluation-semantic=safety:ignore -fsyntax-only \
// RUN:   -verify %s

// P3400 [support.contract.control.ident] and notadragon_wg21 DECISIONS.md
// E187 (a): Clang reads at most 4096 names from a label's group_names, each
// in an evaluation of its own; a range that has not ended by then, or an
// array of more names, is an error rather than a label silently in no
// group.  4096 names are read: the last of them is "safety", whose group is
// ignored, so g's violated precondition is not evaluated during constant
// evaluation.  The ranges walk pointers, which keeps the reading cheap.
//
// No GCC mirror: GCC has no cap of its own, and relies on its constexpr
// operation limit (p3400-group-names-steps-limit.cpp mirrors that).

struct names_t {
  const char *a[4097];
};
constexpr names_t make() {
  names_t r{};
  for (int i = 0; i != 4097; ++i)
    r.a[i] = "a";
  r.a[4095] = "safety";
  return r;
}
constexpr names_t names = make();

// A range of N names, walked as a range-based for walks it.
template <int N> struct range {
  constexpr const char *const *begin() const { return names.a; }
  constexpr const char *const *end() const { return names.a + N; }
};

template <int N> struct range_label {
  using assertion_control_object = range_label;
  static constexpr range<N> group_names{};
};
constexpr range_label<4097> range_too_many{};
constexpr range_label<4096> range_most{};

// An array of N names, whose length is its type's.
template <int N> struct array_label {
  using assertion_control_object = array_label;
  static constexpr const char *group_names[N] = {"a"};
};
constexpr array_label<4097> array_too_many{};

void f1(int x) pre<range_too_many>(x > 0) {}  // expected-error {{group_names facet of assertion-control object 'range_label<4097>' holds more than 4096 names}}
void f2(int x) pre<array_too_many>(x > 0) {}  // expected-error {{group_names facet of assertion-control object 'array_label<4097>' holds more than 4096 names}}

constexpr int g(int x) pre<range_most>(x > 0) { return x; }
static_assert(g(0) == 0);
