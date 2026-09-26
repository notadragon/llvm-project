// CLANG-505: a `using contract_control namespace X;` directive must make X's names
// visible only inside assertion-control expressions (P3400 "names that are
// found *only* within assertion-control expressions").  Clang filters it out
// of unqualified lookup but not out of qualified lookup, so:
//   - q1 is rejected as ambiguous: `::empty_label` also finds
//     std::contracts::labels::empty_label through the directive libc++'s
//     <contracts> places in the global namespace, and
//   - q2 is accepted.
// Clang: clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontracts-p3850
//          -fsyntax-only contract-control-directive-qualified-lookup.cpp
//   -> error: reference to 'empty_label' is ambiguous (q1); q2 accepted
// GCC:   g++ -std=c++26 -fcontracts -fcontracts-p3850 -fsyntax-only
//          contract-control-directive-qualified-lookup.cpp
//   -> q1 accepted; q2: error: 'empty_label' is not a member of 'N' (correct)
#include <contracts>
namespace A { int empty_label = 1; }
using namespace A;
int z = ::empty_label;     // q1: OK, finds A::empty_label only
namespace N { using contract_control namespace A; }
int w = N::empty_label;    // q2: error
