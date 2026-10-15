// CLANG-773.
// A class copied from an element through a null pointer is not checked
// (sp[1]), checked under .indirection (hp->sa[1]), or reported twice
// (hp->sa[0] at the object's address).
struct S { int a, b; };
struct HS { int x; S sa[2]; };
[[gnu::noinline]] void f(S *sp, S &s) { s = sp[1]; }       // not checked
[[gnu::noinline]] void g(HS *hp, S &s) { s = hp->sa[1]; }  // .indirection
int main() {
  int *volatile vp = nullptr;
  S s;
  f(reinterpret_cast<S *>(vp), s);
  g(reinterpret_cast<HS *>(vp), s);
}
