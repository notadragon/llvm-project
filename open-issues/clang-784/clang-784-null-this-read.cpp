// CLANG-784.
// A read through an explicit *this inside a member function called through
// a null pointer is checked again at -O0 (.access), after the call's report.
struct T {
  int a;
  [[gnu::noinline]] int dr() { return (*this).a; }  // reported again
};
int main() {
  int *volatile p = nullptr;
  return reinterpret_cast<T *>(p)->dr();
}
