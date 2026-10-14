struct S { int m; int n; };
[[gnu::noinline]] int *addr(S *q, int i) { return &q[i].n; }
int main() {
  return addr(nullptr, 0) != nullptr; // reported under .access; should be
}                                     // .indirection only
