// CLANG-30: libc++ <contracts> declares ::handle_contract_violation, so a
// noexcept handler -- explicitly allowed by [basic.contract.handler] -- is
// rejected: "exception specification in declaration does not match previous
// declaration".
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fsyntax-only noexcept-violation-handler-rejected.cpp
#include <contracts>
void handle_contract_violation (const std::contracts::contract_violation&) noexcept {}
int main(){}
