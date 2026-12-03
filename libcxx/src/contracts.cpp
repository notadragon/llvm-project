//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

// The C++ interface of [support.contract] to the contract-violation runtime of
// the Itanium C++ Contracts ABI.  The accessors of
// std::contracts::contract_violation read the chain of data blocks inline
// (<contracts>); what is here calls down into the runtime: the entry points,
// the dispatch to the handler and the default handler, which libc++abi
// provides when libc++ is built on it, and libc++ otherwise (see the end of
// this file).

#include "../include/contracts"
#include <__config>
#include <__contracts/abi.h>
#include <cstdlib>
#include <exception>

using namespace std::contracts;
using namespace __cxxabiv1;

void std::contracts::invoke_default_contract_violation_handler(const contract_violation& violation) noexcept {
  __contract_invoke_default_handler(&violation);
}

// P4301: contract_violation::report().  Finds the CXA_FIELD_REPORT field and,
// if a populator is present, invokes it on demand to obtain a producer-owned
// diagnostic string.  Returns nullptr when no report field is present (the
// common case for ordinary contract violations), so the populator is never
// invoked unless a caller actually asks for the report.  A throwing populator
// yields the static-storage literal "Error generating report" rather than
// escaping the noexcept accessor.
const char* std::contracts::contract_violation::report() const noexcept {
  auto __p = __cxa_find_field_ptr<__cxa_contract_report_populator>(__chain_, CXA_FIELD_REPORT);
  if (!__p || !__p->populate)
    return nullptr;
#if _LIBCPP_HAS_EXCEPTIONS
  try {
    return __p->populate(__p->ctx);
  } catch (...) {
    return "Error generating report";
  }
#else
  return __p->populate(__p->ctx);
#endif
}

// P3290 API support: build a data block on the stack and report it through
// the runtime's universal entry point.  libcontracts' c_api.c builds the same
// block for the C API (c_fill_block); the two must agree, which
// clang/test/Contracts/Runnable/p3290-data-block-crosscheck.cpp checks.

namespace {

struct __p3290_data_block_t {
  const __cxa_descriptor_table_t* descriptor;
  const __cxa_contract_data_block* next;
  __cxa_source_location location;
  const char* comment;
  __UINT8_TYPE__ kind;
  __UINT8_TYPE__ semantic;
  __UINT8_TYPE__ mode;
};

struct __p3290_desc_t {
  __UINT8_TYPE__ header;
  __UINT8_TYPE__ num_entries;
  __UINT8_TYPE__ fid[5];
  __UINT8_TYPE__ pad[1];
  __cxa_descriptor_data_t data[5];
};

const __p3290_desc_t __p3290_desc = {
    static_cast<__UINT8_TYPE__>((1u << 4) | CXA_VENDOR_CLANG),
    5,
    {CXA_FIELD_SOURCE_LOCATION,
     CXA_FIELD_COMMENT,
     CXA_FIELD_ASSERTION_KIND,
     CXA_FIELD_EVALUATION_SEMANTIC,
     CXA_FIELD_DETECTION_MODE},
    {0},
    {
        {offsetof(__p3290_data_block_t, location)},
        {offsetof(__p3290_data_block_t, comment)},
        {offsetof(__p3290_data_block_t, kind)},
        {offsetof(__p3290_data_block_t, semantic)},
        {offsetof(__p3290_data_block_t, mode)},
    }};

} // anonymous namespace

// The universal entry point reads the semantic from the block: an enforced
// violation whose handler returns terminates there, and a noexcept one
// (__can_throw false) terminates when the handler throws.
void std::contracts::__handle_manual_contract_violation(
    assertion_kind __kind,
    evaluation_semantic __semantic,
    detection_mode __mode,
    const char* __comment,
    std::source_location __loc,
    bool __can_throw) {
  __p3290_data_block_t __data = {
      reinterpret_cast<const __cxa_descriptor_table_t*>(&__p3290_desc),
      nullptr,
      {__loc.file_name(), __loc.function_name(), __loc.line(), __loc.column()},
      __comment ? __comment : "",
      static_cast<__UINT8_TYPE__>(__kind),
      static_cast<__UINT8_TYPE__>(__semantic),
      static_cast<__UINT8_TYPE__>(__mode),
  };
  if (__can_throw)
    __cxa_contract_violation(&__data);
  else
    __cxa_contract_violation_noexcept(&__data);
}

// Shared assert-integration entry point (P3290).  Both libstdc++ and libc++
// expand the <cassert> `assert` macro (under __STDC_WANT_ASSERT_USES_CONTRACTS__) to a call
// to this single symbol.  It reports evaluation_semantic=enforce and
// assertion_kind=cassert to the handler.  Unlike the general contract entry
// points, *any* completion of the handler results in std::abort(): a normal
// return aborts via the enforce post-action inside the ABI, and an escaping
// exception is caught here and turned into std::abort() as well.  This matches
// classic assert() termination semantics regardless of how the handler exits.
// The user-facing declaration lives in <__cassert/assert_contract.h>, which is
// not included here; declare it explicitly so the definition has a prototype.
extern "C++" [[noreturn]] _LIBCPP_EXPORTED_FROM_ABI void
__cxa_handle_cassert_violation(const char*, std::source_location) noexcept;

extern "C++" [[noreturn]] _LIBCPP_EXPORTED_FROM_ABI void
__cxa_handle_cassert_violation(const char* __comment, std::source_location __loc) noexcept {
  __p3290_data_block_t __data = {
      reinterpret_cast<const __cxa_descriptor_table_t*>(&__p3290_desc),
      nullptr,
      {__loc.file_name(), __loc.function_name(), __loc.line(), __loc.column()},
      __comment ? __comment : "",
      CXA_AK_CASSERT,
      CXA_ES_ENFORCE,
      CXA_DM_PREDICATE_FALSE,
  };
#if _LIBCPP_HAS_EXCEPTIONS
  try {
#endif
    __cxa_contract_violation(const_cast<void*>(static_cast<const void*>(&__data)));
#if _LIBCPP_HAS_EXCEPTIONS
  } catch (...) {
    std::abort();
  }
#endif
  std::abort();
}

// When libc++ is not built on libc++abi, nothing else provides the runtime, so
// libc++ hosts it, the same way it hosts operator new; the entry points are
// exported from libc++ instead of libc++abi.
#if !defined(LIBCXX_BUILDING_LIBCXXABI)
#  include "support/contracts_runtime.ipp"
#endif
