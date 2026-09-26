// g-b: P3097 virtual-call wrapper for a C-variadic virtual function.
// The variadic arguments must reach the final overrider.
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3097 -fcontract-evaluation-semantic=enforce p3097-variadic.C -Wl,-rpath,$G/lib64 -lstdc++exp
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3097 -fcontract-evaluation-semantic=enforce p3097-variadic.C
#include <cstdarg>
#include <cstdio>
struct B {
  virtual int sum (int n, ...) pre (n >= 0);
};
int B::sum (int n, ...)
{
  va_list ap; va_start (ap, n);
  int s = 0;
  for (int i = 0; i < n; ++i) s += va_arg (ap, int);
  va_end (ap);
  return s;
}
struct D : B {
  int sum (int n, ...) override
  {
    va_list ap; va_start (ap, n);
    int s = 100;
    for (int i = 0; i < n; ++i) s += va_arg (ap, int);
    va_end (ap);
    return s;
  }
};
[[gnu::noinline]] int call (B& r) { return r.sum (3, 1, 2, 3); }
int main ()
{
  B b; D d;
  int s1 = call (b), s2 = call (d);
  std::printf ("%d %d\n", s1, s2);
  return s1 == 6 && s2 == 106 ? 0 : 1;
}
