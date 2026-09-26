// P3097 virtual-call wrapper forwards only the named parameters
// (EmitVirtualContractWrapperBody: EmitDelegateCallArg per ParmVarDecl), so
// the variadic arguments of a variadic virtual function are lost.
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3097 -fcontract-evaluation-semantic=observe p3097-wrapper-variadic.cpp -o a && ./a
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3097 -fcontract-evaluation-semantic=observe p3097-wrapper-variadic.cpp -Wl,-rpath,$G/lib64 -lstdc++exp -o a && ./a
// Expect: "sum=60".
#include <contracts>
#include <cstdarg>
#include <cstdio>
struct Base {
  virtual int sum(int n, ...) pre(n >= 0) {
    va_list ap; va_start(ap, n);
    int s = 0;
    for (int i = 0; i < n; ++i) s += va_arg(ap, int);
    va_end(ap);
    return s;
  }
};
Base b;
Base &rb = b;
int main() {
  int s = rb.sum(3, 10, 20, 30);
  std::printf("sum=%d\n", s);
  return s != 60;
}
