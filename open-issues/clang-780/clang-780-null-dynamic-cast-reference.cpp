// CLANG-780.
// A dynamic_cast to a reference type of *vp, vp null, is not checked.
struct V { virtual void h() {} };
struct W : V {};
[[gnu::noinline]] void f(V *vp) {
  try { (void)dynamic_cast<W &>(*vp); } catch (...) {}  // not reported
}
int main() {
  int *volatile p = nullptr;
  f(reinterpret_cast<V *>(p));
}
