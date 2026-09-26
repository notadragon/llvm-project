// CLANG-544: a non-first declaration may not add or change contracts
// ([dcl.contract.func]), but an out-of-line destructor definition that does
// so is accepted, defaulted or not.
//
//   clang++ -std=c++26 -fcontracts -fsyntax-only -DTC={1,2,3,4} dtor-redecl-contracts-not-compared.cpp
//
// Expected: an error for TC=2,3,4 (as for TC=1, the constructor form, which
// gives "method out-of-line definition differs in contract specifier
// sequence").  Seen: TC=1 diagnosed, TC=2,3,4 accepted.
#if TC == 1
struct S { S (); };
S::S () pre (true) = default;
#elif TC == 2
struct S { ~S (); };
S::~S () pre (true) = default;
#elif TC == 3
struct T { ~T (); };
T::~T () pre (true) {}
#elif TC == 4
struct T { ~T () pre (true); };
T::~T () pre (false) {}
#else
#error define TC
#endif
