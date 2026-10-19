// RUN: rm -rf %t
// RUN: mkdir -p %t
// RUN: split-file %s %t
// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4405 \
// RUN:   -fcontract-evaluation-semantic=prove -stdlib=libc++ \
// RUN:   -x c++-header %t/h.h -o %t/h.pch
// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4405 \
// RUN:   -fcontract-evaluation-semantic=prove -stdlib=libc++ \
// RUN:   -include-pch %t/h.pch -fsyntax-only -Xclang -ast-dump -Xclang -ast-dump-filter \
// RUN:   -Xclang checked_ %t/use.cpp | FileCheck %s
// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3400 -fcontracts-p4405 \
// RUN:   -fcontract-evaluation-semantic=prove -stdlib=libc++ \
// RUN:   -include %t/h.h -fsyntax-only -Xclang -ast-dump -Xclang -ast-dump-filter \
// RUN:   -Xclang checked_ %t/use.cpp | FileCheck %s

// The allowed-semantics mask a P3400 label puts on a contract survives a PCH
// whole: its highest bits are now the P4405 prove and diagnose, beyond the
// eight bits the mask once had.  The same dump without the PCH is the
// control.
//
// No GCC mirror: the serialized width of a Clang AST field
// (pch-contract-allowed-mask.cpp is the P4298 counterpart).

//--- h.h
#include <contracts>

struct prove_only_t {
  using assertion_control_object = prove_only_t;
  static constexpr std::contracts::evaluation_semantic_set allowed_semantics =
      {std::contracts::evaluation_semantic::prove};
};
constexpr prove_only_t prove_only{};

struct diagnose_only_t {
  using assertion_control_object = diagnose_only_t;
  static constexpr std::contracts::evaluation_semantic_set allowed_semantics =
      {std::contracts::evaluation_semantic::diagnose};
};
constexpr diagnose_only_t diagnose_only{};

inline void checked_one(int x) pre<prove_only>(x > 0) {}
inline void checked_two(int x) pre<diagnose_only>(x > 0) {}

//--- use.cpp
void g() {
  checked_one(1);
  checked_two(1);
}

// CHECK: FunctionDecl {{.*}} checked_one 'void (int)'
// CHECK: ContractStmt {{.*}} pre prove{{$}}
// CHECK: FunctionDecl {{.*}} checked_two 'void (int)'
// CHECK: ContractStmt {{.*}} pre diagnose{{$}}

// REQUIRES: contracts-libcxx
