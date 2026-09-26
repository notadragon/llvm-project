// CLANG-504: the extension spellings `__pre`, `__post` and
// `__contract_assert` are recognized whenever C++11 is on, but with contracts
// off the contract configuration is never initialized, and the first
// contract statement fails an assertion.
//
// clang++ -std=c++17 -fsyntax-only extension-spelling-without-contracts.cpp
//   -> Assertion `Diags && "contract configuration initialized without a
//      DiagnosticsEngine"' failed (ContractOptions::initConfig, from
//      resolveContractDynamic <- Sema::populateContractSemanticState)
//   Same with -std=c++11/14/20/23, with -std=c++26 -fno-contracts, and with
//   -DASSERT_ONLY (only __contract_assert).
// GCC: g++ -std=c++17 -> "expected initializer before '__pre'" and
//   "'__contract_assert' is only available with '-fcontracts'"; no crash.
#ifndef ASSERT_ONLY
void f(int x) __pre(x > 0) {}
#endif
void g(int x) { __contract_assert(x > 0); }
