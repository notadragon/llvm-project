// CLANG-778.
// An indirection through pointer arithmetic with a constant, *(p + 1), is
// checked on the address p + 1, which is not null, so it is not reported.
struct S { int a; };
[[gnu::noinline]] int read(int *ip) { return *(ip + 1); }  // not reported
[[gnu::noinline]] int member(S *sp) { return (sp + 1)->a; } // not reported
int main() {
  int *volatile vp = nullptr;
  read(vp);
  member(reinterpret_cast<S *>(vp));
}
