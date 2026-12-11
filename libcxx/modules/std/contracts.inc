// -*- C++ -*-
//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

export namespace std::contracts {
  using std::contracts::assertion_kind;
  using std::contracts::contract_violation;
  using std::contracts::detection_mode;
  using std::contracts::evaluation_semantic;
  using std::contracts::invoke_default_contract_violation_handler;
#if defined(__cpp_lib_contracts_api)
  // Also the nothrow_t overloads, whichever namespace declares them.
  using std::contracts::handle_enforced_contract_violation;
  using std::contracts::handle_observed_contract_violation;
  using std::contracts::handle_quick_enforced_contract_violation;
#endif // __cpp_lib_contracts_api
} // namespace std::contracts

// P4451 without P3400: the enforced label alone, under the condition
// <contracts> declares it.
#if defined(__clang_contracts_p4451) && !defined(__cpp_contracts_labels)
export namespace std::contracts::controls {
  using std::contracts::controls::enforced;
} // namespace std::contracts::controls
#endif // __clang_contracts_p4451 && !__cpp_contracts_labels
