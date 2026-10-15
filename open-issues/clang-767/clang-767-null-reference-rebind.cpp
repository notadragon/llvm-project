// CLANG-767.
// One null dereference, *p bound to a reference, is reported more than once
// when the reference is bound to another reference, converted to a base, or
// accessed through a call that returns it.
[[gnu::noinline]] int &id(int &r) { return r; }   // `return r` checked again
[[gnu::noinline]] int f(int *p) { return id(*p); } // 3 reports at -O0
[[gnu::noinline]] int g(int *p) {
  int &r = *p;
  const int &r2 = r; // checked again
  return r2;
}
int main() {
  int *volatile vp = nullptr;
  f(vp);
  g(vp);
}
