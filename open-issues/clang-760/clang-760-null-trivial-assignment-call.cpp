// CLANG-760.
// A trivial assignment operator called through a null pointer,
// sp->operator=(s), is not checked by ub:expr.unary.dereference.nullptr.access
// (the program faults); (*sp).operator=(s) and *sp = s are.
struct S { int m; };
[[gnu::noinline]] void f(S *sp, S &s) { sp->operator=(s); } // not reported
int main() {
  S *volatile vs = nullptr;
  S s{};
  f(vs, s);
}
