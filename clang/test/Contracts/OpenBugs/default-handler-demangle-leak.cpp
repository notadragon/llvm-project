// RUN: %clangxx -std=c++26 %s -fcontracts -fcontract-evaluation-semantic=observe \
// RUN:   -fsanitize=address %libcxx_flags -o %t && %t

// Mirror of an open GCC bug (GCC-85 in that fork): libstdc++'s default
// contract-violation handler demangles the type of an escaping exception and
// never frees the buffer, so each evaluation-exception violation under observe
// leaks one string.  libc++'s default handler does not leak, and this pins
// that: LeakSanitizer finds nothing at exit.
//
// Mirror: gcc/testsuite/g++.dg/asan/open-bug-default-handler-demangle-leak.C

extern "C" const char *__asan_default_options() { return "detect_leaks=1"; }

struct some_exception {};
bool boom(int) { throw some_exception{}; }
int f(int x) pre(boom(x)) { return x; }

int main() {
  for (int i = 0; i < 3; ++i)
    f(i);
  return 0;
}
