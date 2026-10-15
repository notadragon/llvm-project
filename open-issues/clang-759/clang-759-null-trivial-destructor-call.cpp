// CLANG-759.
// A trivial destructor called through a null pointer is not checked by
// ub:expr.unary.dereference.nullptr.indirection.  Each call should report.
struct S { int m; };
[[gnu::noinline]] void f(S *sp) { sp->~S(); }   // not reported
[[gnu::noinline]] void g(S *sp) { (*sp).~S(); } // not reported
int main() {
  S *volatile vs = nullptr;
  f(vs);
  g(vs);
}
