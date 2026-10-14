struct S { int m; int n; };
[[gnu::noinline]] int read(S *q, int S::*pm) { return (*q).*pm; }
int main() {
  return read(nullptr, &S::n);   // undefined; NOT caught (segfault)
}
