// StmtCanThrow (CGContracts.cpp) decides whether a predicate needs the
// evaluation_exception try/catch.  It only recognises CallExpr, CXXThrowExpr
// and CXXBindTemporaryExpr, and CXXDefaultArgExpr has no children, so each of
// these throwing predicates is emitted with no EH region: the exception
// escapes f instead of being reported as an evaluation_exception violation.
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontract-evaluation-semantic=observe -DCASE=N predicate-throw-not-detected.cpp -o a && ./a
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -DCASE=N predicate-throw-not-detected.cpp -Wl,-rpath,$G/lib64 -lstdc++exp -o a && ./a
// Expect (N = 1..4): "handler=1 escaped=0".
#include <contracts>
#include <cstdio>
#include <typeinfo>
static int handled = 0;
void handle_contract_violation(const std::contracts::contract_violation &v) {
  if (v.detection_mode() ==
      std::contracts::detection_mode::evaluation_exception)
    ++handled;
}
struct T { T(int) { throw 1; } bool ok() const noexcept { return true; } };
struct B { virtual ~B() = default; };
struct D : B {};
int thrower() { throw 2; }
bool check(int, int = thrower()) noexcept { return true; }
#if CASE == 1
bool f(int x) pre(T(x).ok()) { return true; }                 // constructor
#elif CASE == 2
const B gb{};
bool f(int x) pre(&dynamic_cast<const D &>(gb) != nullptr) { return x; } // bad_cast
#elif CASE == 3
bool f(int x) pre(check(x)) { return true; }                   // default arg
#elif CASE == 4
bool f(int x) pre(new int[x] != nullptr) { return true; }      // bad_array_new_length
#endif
int main() {
  int escaped = 0;
  try { f(-1); } catch (...) { escaped = 1; }
  std::printf("handler=%d escaped=%d\n", handled, escaped);
  return !(handled == 1 && escaped == 0);
}
