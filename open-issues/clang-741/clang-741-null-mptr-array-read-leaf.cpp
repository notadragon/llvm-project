struct S { int m; int arr[4]; };
[[gnu::noinline]] int read(S *p, int (S::*pa)[4], int i) {
  return (p->*pa)[i];            // a read: p's check should be .access
}
int main() {
  return read(nullptr, &S::arr, 1); // undefined; NOT caught (segfault)
}
