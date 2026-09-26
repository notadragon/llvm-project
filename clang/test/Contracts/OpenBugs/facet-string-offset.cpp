// RUN: %clangxx -std=c++26 %s -fcontracts -fcontracts-p3400 -fcontracts-p3099 -fcontract-evaluation-semantic=observe %libcxx_flags -o %t && %t
// XFAIL: *

// OPEN BUG (CLANG-549 in this fork's open-issues/; GCC has it too): a
// compute_comment / compute_message facet whose result is a constant pointer
// into the middle of the incoming string (here, past its first character) is
// silently ignored.  Both spellings: `c ? c + 1 : c' and `m + 1' (which GCC
// rejects instead).
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-facet-string-offset.C
// and open-bug-facet-message-offset-rejected.C

#include <contracts>
#include <cstring>

static const char *comment, *message;

void handle_contract_violation(const std::contracts::contract_violation &v) {
  comment = v.comment();
  message = v.message();
}

static bool is(const char *p, const char *s) { return p && !std::strcmp(p, s); }

struct skip1_t {
  using assertion_control_object = skip1_t;
  constexpr const char *compute_comment(const char *c) const { return c ? c + 1 : c; }
  constexpr const char *compute_message(const char *m) const { return m ? m + 1 : m; }
};
constexpr skip1_t skip1{};

struct plus1_t {
  using assertion_control_object = plus1_t;
  constexpr const char *compute_message(const char *m) const { return m + 1; }
};
constexpr plus1_t plus1{};

void f(int x) pre<skip1>(x > 0, "xmsg") {}
void g(int x) pre<plus1>(x > 0, "xmsg") {}

int main() {
  f(0);
  if (!is(comment, " > 0") || !is(message, "msg"))
    __builtin_abort();
  g(0);
  if (!is(message, "msg"))
    __builtin_abort();
}
