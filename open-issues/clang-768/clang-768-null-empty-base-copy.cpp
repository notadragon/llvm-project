// CLANG-768.
// An empty non-virtual base of *dp copied, and an empty member of *hp
// stored to, access no object, but are reported under
// ub:expr.unary.dereference.nullptr.access, not .indirection.
struct E {};
struct A { int a; };
struct DE : A, E {};
struct HE { int x; E e; };
[[gnu::noinline]] void f(DE *dp, E &e) { e = *dp; }    // .access
[[gnu::noinline]] void g(HE *hp, E &e) { hp->e = e; }  // .access
int main() {
  int *volatile vp = nullptr;
  E e;
  f(reinterpret_cast<DE *>(vp), e);
  g(reinterpret_cast<HE *>(vp), e);
}
