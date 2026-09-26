// -fcontracts-p3850 -fno-contracts-p3400 should leave P3400 off (GCC does).
// Clang: the driver's addOptInFlag renders only the positive form, so the -fno
// is dropped, and cc1 ParseLangArgs sets every sub-flag from the umbrella
// unconditionally; labels compile and __cpp_contracts_labels is defined.
// (SanitizerArgs honours -fno-contracts-p3100 against the umbrella, so for
// P3100 the driver and cc1 disagree about whether routing is on.)
// clang++ -std=c++26 -stdlib=libc++ -fcontracts-p3850 -fno-contracts-p3400 -fsyntax-only drv-umbrella-overrides-fno-subflag.cpp
// g++ -std=c++26 -fcontracts -fcontracts-p3850 -fno-contracts-p3400 -fsyntax-only drv-umbrella-overrides-fno-subflag.cpp
#include <contracts>
using namespace std::contracts::labels;            // GCC: error, expected
int f (int x) pre<"g"group> (x > 0) { return x; }  // expected: error (P3400 off)
#if defined(__cpp_contracts_labels)
#warning labels macro defined
#endif
int main () { return f (1) - 1; }
