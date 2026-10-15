// CLANG-762.
// A trivial copy of an empty class through a null pointer accesses nothing,
// but is reported under ub:expr.unary.dereference.nullptr.access, not
// .indirection.  Under .indirection alone, each should report.
struct E {};
[[gnu::noinline]] void f(E *ep, E &e) { *ep = e; }        // not reported
[[gnu::noinline]] void g(E *ep) { E e2 = *ep; (void)e2; } // not reported
int main() {
  E *volatile ve = nullptr;
  E e;
  f(ve, e);
  g(ve);
}
