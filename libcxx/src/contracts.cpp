//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#include "../include/contracts"
#include <__config>
#include <__contracts/abi.h>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <utility>

using namespace std::contracts;
using namespace __cxxabiv1;

extern "C" __attribute__((weak)) void __handle_contract_violation(const std::contracts::contract_violation&);

namespace {

void __default_violation_handler(const contract_violation& violation) {
  // P4301: emit the producer-supplied report() text, when present, ahead of the
  // basic diagnostic line.  A producer (e.g. a routed sanitizer) can attach a
  // fuller diagnostic that shows up even without a custom
  // handle_contract_violation.  When report() is null (the common case -- no
  // report field on the violation chain), behavior is unchanged.
  if (const char* __r = violation.report(); __r && __r[0] != '\0')
    std::fprintf(stderr, "%s\n", __r);
  // A location part or comment the violation leaves empty is left out
  // (-fcontract-violation-information=none records neither): no ":0: " and no
  // "()".
  const char* file    = violation.location().file_name();
  const unsigned line = static_cast<unsigned>(violation.location().line());
  if (file && file[0] != '\0')
    std::fprintf(stderr, "%s:%u: ", file, line);
  else if (line != 0)
    std::fprintf(stderr, "line %u: ", line);
  auto assert_str = [&]() -> std::pair<const char*, const char*> {
    switch (violation.kind()) {
    case assertion_kind::pre:
      return {"pre(", ")"};
    case assertion_kind::post:
      return {"post(", ")"};
    case assertion_kind::assert:
      return {"contract_assert(", ")"};
    // P3290: the assert macro's.
    case assertion_kind::cassert:
      return {"assert(", ")"};
    // P3098: a postcondition's captures'.
    case assertion_kind::post_capture:
      return {"post capture(", ")"};
    // P3100: an implicit contract assertion's.
    case assertion_kind::implicit:
      return {"implicit(", ")"};
    // P3290: a manual violation's.
    case assertion_kind::manual:
    default:
      return {"", ""};
    }
  }();
  const char* comment = violation.comment();
  if (comment && comment[0] != '\0')
    std::fprintf(stderr, "%s%s%s", assert_str.first, comment, assert_str.second);
  else if (assert_str.first[0] != '\0')
    // The kind without the empty parentheses: "pre failed".
    std::fprintf(stderr, "%.*s", static_cast<int>(std::strlen(assert_str.first) - 1), assert_str.first);
  else
    // A violation of no kind with no comment: say what it is rather than
    // nothing.
    std::fputs("contract violation", stderr);
  switch (violation.detection_mode()) {
  case _DetectionMode::predicate_false:
    std::fputs(" failed", stderr);
    break;
  case _DetectionMode::evaluation_exception:
    std::fputs(" exited via exception", stderr);
    break;
  default:
    // unspecified: nothing was evaluated.
    break;
  }
  // P3099: the diagnostic message, unless it repeats the comment.
  const char* msg = violation.message();
  if (msg && msg[0] != '\0' && (!comment || std::strcmp(msg, comment) != 0)) {
    std::fprintf(stderr, ": %s", msg);
  }
  std::fputc('\n', stderr);
  std::fflush(stderr);
}

void __run_violation_handler(const std::contracts::contract_violation& violation) {
  if (::__handle_contract_violation)
    ::__handle_contract_violation(violation);
  else
    invoke_default_contract_violation_handler(violation);

  // When the handler returns normally for an enforced violation, terminate
  // via std::abort() (not std::terminate()): abort() is not affected by a
  // user-installed std::terminate handler, giving predictable, uniform
  // contract-termination (the P3290 assert integration relies on this).
  if (violation.semantic() == evaluation_semantic::enforce ||
      violation.semantic() == evaluation_semantic::noexcept_enforce)
    std::abort();
}

void __run_nothrow_violation_handler(const std::contracts::contract_violation& violation) noexcept {
#if _LIBCPP_HAS_EXCEPTIONS
  try {
#endif
    __run_violation_handler(violation);
#if _LIBCPP_HAS_EXCEPTIONS
  } catch (...) {
    // A handler that exits via an exception at a noexcept entry point
    // terminates via std::terminate() (the exception is still active).
    std::terminate();
  }
#endif
}

} // end namespace

void std::contracts::invoke_default_contract_violation_handler(const contract_violation& violation) noexcept {
  __default_violation_handler(violation);
}

// C-linkage always-default entry point (contracts ABI spec section 8.4).  This
// is the C form of std::contracts::invoke_default_contract_violation_handler:
// it always invokes the implementation default handler, bypassing any user
// replacement.  libcontracts (pure C) calls it for its dispatch fallback when
// no user handler (__handle_contract_violation) is present, and C violation
// handlers can call it to emit the default diagnostics.  The argument is a
// pointer to a contract_violation object (ABI-identical to a const reference).
extern "C" _LIBCPP_EXPORTED_FROM_ABI void __contract_invoke_default_handler(const std::contracts::contract_violation&);

extern "C" _LIBCPP_EXPORTED_FROM_ABI void
__contract_invoke_default_handler(const std::contracts::contract_violation& __violation) {
  std::contracts::invoke_default_contract_violation_handler(__violation);
}

// P3290 API support: build data blocks on the stack and call
// __cxa_contract_violation.  libcontracts' c_api.c builds the same block for
// the C API (c_fill_block); the two must agree, which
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

  contract_violation __cv{reinterpret_cast<const __cxa_contract_data_block*>(&__data)};

  if (!__can_throw)
    __run_nothrow_violation_handler(__cv);
  else
    __run_violation_handler(__cv);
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
