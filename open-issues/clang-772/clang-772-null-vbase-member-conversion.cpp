// CLANG-772.
// A conversion to a virtual base through a null pointer reads the base's
// offset, ub:expr.unary.dereference.nullptr.access (DECISIONS.md E94 (b)),
// but a member object's is reported under .indirection, and an element
// vp[1]'s is not checked.
struct E {};
struct VE : virtual E { int v; };
struct HV { int x; VE ve; };
[[gnu::noinline]] E *f(HV *hp) { E &r = hp->ve; return &r; }  // .indirection
[[gnu::noinline]] E *g(VE *vp) { E &r = vp[1]; return &r; }   // not checked
int main() {
  int *volatile vp = nullptr;
  f(reinterpret_cast<HV *>(vp));
  g(reinterpret_cast<VE *>(vp));
}
