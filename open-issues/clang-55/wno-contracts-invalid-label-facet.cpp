// clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontracts-p3400 -Wno-contracts -fsyntax-only wno-contracts-invalid-label-facet.cpp
//   -> still warns [-Wcontract-invalid-label-facet]
#include <contracts>

struct nonconst_t {
  using assertion_control_object = nonconst_t;
  void handle_contract_violation(const std::contracts::contract_violation &) {}
};
constexpr nonconst_t nonconst{};

void f(int x) pre<nonconst>(x > 0) {}
