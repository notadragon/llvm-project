// CLANG-43: the P3100 check on INT_MIN % -1 describes the operation as a
// division.  Expected: the two remainder comments name the same operation.
// Actual output:
//   signed division overflow       (INT_MIN % -1)
//   integer remainder by zero      (1 % 0)
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontracts-p3100
//     -fcontract-configuration-file=observe.json p3100-remainder-overflow-comment.cpp
// with observe.json:
//   [{"match": {"kind": "implicit"}, "output": {"semantic": "observe"}}]
#include <contracts>
#include <cstdio>

void handle_contract_violation(const std::contracts::contract_violation &v) {
  std::printf("%s\n", v.comment());
}

[[gnu::noinline]] int remi(int a, int b) { return a % b; }

int main() {
  volatile int zero = 0;
  remi(-__INT_MAX__ - 1, -1);
  remi(1, zero);
}
