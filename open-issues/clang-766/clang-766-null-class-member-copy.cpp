// CLANG-766.
// A class member copied through a null pointer is read by the copy, but is
// reported under ub:expr.unary.dereference.nullptr.indirection, not .access;
// the first member, whose address is the object's, is reported twice.
struct S { int m; };
struct H { int x; S s; };
struct H0 { S s; int x; };
[[gnu::noinline]] void sbyval(S) {}
[[gnu::noinline]] void f(H *hp) { sbyval(hp->s); }       // .indirection
[[gnu::noinline]] void g(H0 *hp) { S s2 = hp->s; (void)s2; } // twice
int main() {
  int *volatile vp = nullptr;
  f(reinterpret_cast<H *>(vp));
  g(reinterpret_cast<H0 *>(vp));
}
