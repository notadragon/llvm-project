// CLANG-771.
// A store to an element of an array of empty class objects through a null
// pointer writes no object, but is reported under
// ub:expr.unary.dereference.nullptr.access, not .indirection.
struct E {};
struct HA { int x; E ea[2]; };
[[gnu::noinline]] void f(HA *hp, E &e) { hp->ea[1] = e; }  // .access
[[gnu::noinline]] void g(E *ep, E &e) { ep[1] = e; }       // .access
int main() {
  int *volatile vp = nullptr;
  E e;
  f(reinterpret_cast<HA *>(vp), e);
  g(reinterpret_cast<E *>(vp), e);
}
