// CLANG-777.
// A reference bound to, or a member function called on, the element at a
// subscript of a null pointer is checked on the element's address, which
// is not null, so it is not reported (at -O2 with a non-constant
// subscript the optimizer folds the check into one of sp).
struct S { int a; void f() {} };
[[gnu::noinline]] void bind(S *sp) { S &r = sp[1]; (void)r; } // not reported
[[gnu::noinline]] void call(S *sp) { sp[1].f(); }             // not reported
int main() {
  int *volatile vp = nullptr;
  bind(reinterpret_cast<S *>(vp));
  call(reinterpret_cast<S *>(vp));
}
