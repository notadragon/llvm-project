// CLANG-573: [expr.contract.control] (D3400R5 wording):
//   assertion-control-expression: contract_control ( constant-expression )
// "is an lvalue denoting a constexpr object with a deduced type initialized
// by its constant-expression", and it is a postfix-expression alternative
// ([expr.post.general]).  Ruled in DECISIONS.md I8: follow the wording.
//
// clang++ -std=c++26 -fcontracts -fcontracts-p3400 -fsyntax-only contract-control-expr.cpp
//   -> A, B: static assertion failed (the expression is a prvalue of e);
//      C: "taking the address of a temporary object"; D and E accepted (the
//      operand is never required to be a constant expression).  P accepted
//      (right).
// GCC: A, B, C the same (GCC-581 there), P accepted; D and E rejected.
#include <type_traits>
struct L { using assertion_control_object = L; int v; };
constexpr L make () { return L{3}; }
static_assert (std::is_same_v<decltype ((contract_control (42))), const int &>);     // A: OK
static_assert (std::is_same_v<decltype ((contract_control (make ()))), const L &>);  // B: OK
constexpr const L *p = &contract_control (make ());                                  // C: OK
constexpr int q = contract_control (make ()).v;       // P: OK, a postfix-expression
int g (int x)
{
  L l{x};
  auto a = contract_control (l);        // D: error, not a constant expression
  auto b = contract_control (x + 1);    // E: error, not a constant expression
  return a.v + b;
}
