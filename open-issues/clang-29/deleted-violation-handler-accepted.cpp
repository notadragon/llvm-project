// CLANG-29: a deleted ::handle_contract_violation is accepted, and the
// default handler stays in effect.  (Declares contract_violation itself: with
// <contracts> included, CLANG-30 rejects the declaration for another reason.)
// clang++ -std=c++26 -fcontracts -stdlib=libc++ deleted-violation-handler-accepted.cpp
// Expected: error naming handle_contract_violation.
// Actual: compiles; running it prints the default handler's message and aborts.
namespace std::contracts { class contract_violation; }
void handle_contract_violation(const std::contracts::contract_violation &) = delete;
int f(int x) pre(x > 0) { return x; }
int main() { return f(0); }
