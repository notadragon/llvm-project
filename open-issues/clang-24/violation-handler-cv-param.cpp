// CLANG-24: a contract-violation handler whose parameter is a reference to
// const volatile contract_violation is accepted; [basic.contract.handler]
// requires exactly "lvalue reference to const std::contracts::contract_violation".
// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fsyntax-only violation-handler-cv-param.cpp
#include <contracts>
void handle_contract_violation (const volatile std::contracts::contract_violation&) {}
