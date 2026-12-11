// -*- C++ -*-
//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// The contract-violation runtime of the Itanium C++ Contracts ABI
// (https://github.com/notadragon/efcs_contracts-abi-specification).
//
// When a contract assertion is violated, the compiler calls one of the entry
// points below with the address of a chain of data blocks describing the
// violation (see <__contracts/abi.h>).  An entry point dispatches the
// violation to the contract-violation handler: the program's replacement of
// ::handle_contract_violation if it has one, otherwise the default handler,
// which prints a diagnostic.  If the evaluation semantic is 'enforce', the
// program is then terminated.
//
// This file is compiled into the library that hosts the runtime:
//
//  * libc++abi, when libc++ is built on it (libcxxabi/src/cxa_contracts.cpp).
//    Keeping the dispatch and the default handler together there means
//    nothing here calls up into libc++, which matters for static linking and
//    for Mach-O's two-level namespace.
//
//  * libc++ itself, when it is built on another ABI library
//    (libcxx/src/contracts.cpp), as is done for operator new.
//
// std::contracts::contract_violation and
// std::contracts::invoke_default_contract_violation_handler live in libc++
// and call down into this runtime.  A C program uses libcontracts instead, a
// C implementation of the same ABI; the two never meet in one program.
//
//===----------------------------------------------------------------------===//

#include <__config>
#include <__contracts/abi.h>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>

using namespace __cxxabiv1;

//===----------------------------------------------------------------------===//
// Chain walking
//===----------------------------------------------------------------------===//

extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS const void*
__cxa_find_field(const __cxa_contract_data_block* chain, const uint8_t* ids, uint8_t num_ids) {
  // The first block of the chain that has any of the requested fields
  // provides it.  Fields with unknown IDs, and blocks without a descriptor,
  // are skipped.
  for (const __cxa_contract_data_block* block = chain; block; block = block->next) {
    const __cxa_descriptor_table_t* desc = block->descriptor;
    if (!desc)
      continue;
    const __cxa_descriptor_data_t* data = desc->data();
    for (uint8_t i = 0; i < desc->num_entries; ++i) {
      for (uint8_t j = 0; j < num_ids; ++j) {
        if (desc->field_ids[i] != ids[j])
          continue;
        if (desc->field_ids[i] >= CXA_FIELD_EXTENDED)
          return data[i].pointer;
        return reinterpret_cast<const char*>(block) + data[i].offset;
      }
    }
  }
  return nullptr;
}

// The runtime's own helpers.
namespace {

// The value of a string field, or nullptr if the chain has no such field or
// the field is null.
const char* find_string(const __cxa_contract_data_block* chain, uint8_t id) {
  const char* const* p = __cxa_find_field_ptr<const char*>(chain, id);
  return p ? *p : nullptr;
}

// std::contracts::contract_violation holds nothing but the chain pointer, so
// this has the same layout and the handlers can be called with its address.
struct violation_t {
  const __cxa_contract_data_block* chain;
};

//===----------------------------------------------------------------------===//
// Override blocks
//===----------------------------------------------------------------------===//

// A specialized entry point knows the assertion kind, evaluation semantic and
// detection mode from its name.  It makes them available to the handler by
// prepending an override block with these three fields to the chain it was
// called with; since the first block that has a field provides it, they take
// precedence over anything in the compiler-emitted block.
struct override_block_t {
  const __cxa_descriptor_table_t* descriptor;
  const __cxa_contract_data_block* next;
  uint8_t kind;
  uint8_t semantic;
  uint8_t mode;
};

// The override block's descriptor table, laid out by hand with the padding
// the ABI requires between the field IDs and the data entries.
struct override_descriptor_t {
  uint8_t header;
  uint8_t num_entries;
  uint8_t field_ids[3];
  uint8_t padding[(5 + alignof(__cxa_descriptor_data_t) - 1) / alignof(__cxa_descriptor_data_t) *
                      alignof(__cxa_descriptor_data_t) -
                  5];
  __cxa_descriptor_data_t data[3];
};

static_assert(offsetof(override_descriptor_t, data) % alignof(__cxa_descriptor_data_t) == 0 &&
                  offsetof(override_descriptor_t, data) - 5 < alignof(__cxa_descriptor_data_t),
              "the override descriptor's data entries are misplaced");

constexpr override_descriptor_t override_descriptor = {
    (1u << 4) | CXA_VENDOR_GENERIC, // version 1
    3,
    {CXA_FIELD_ASSERTION_KIND, CXA_FIELD_EVALUATION_SEMANTIC, CXA_FIELD_DETECTION_MODE},
    {},
    {{offsetof(override_block_t, kind)}, {offsetof(override_block_t, semantic)}, {offsetof(override_block_t, mode)}},
};

} // namespace

//===----------------------------------------------------------------------===//
// Handler resolution
//===----------------------------------------------------------------------===//

// The program's replacement of ::handle_contract_violation, if any, is reached
// through the C-linkage symbol __handle_contract_violation, which the compiler
// defines as an alias of the replacement.  The dispatch must find out whether
// the program defines it, which the object formats support differently.
#if defined(__MACH__)
// Mach-O's two-level namespace cannot express a reference to a symbol that
// the program may or may not define.  Instead, this is a weak definition that
// the program's strong definition overrides (as for operator new).
extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS __attribute__((__weak__)) void
__handle_contract_violation(const void* violation) {
  __contract_invoke_default_handler(violation);
}
#elif defined(_WIN32)
// FIXME: Neither weak references nor weak definitions resolve across DLL
// boundaries on Windows (MinGW and Windows Itanium alike).  Until a mechanism
// exists, the default handler is always used there.
#else
extern "C" __attribute__((__weak__)) void __handle_contract_violation(const void* violation);
#endif

// The dispatch.
namespace {

// Call the contract-violation handler: the program's replacement if it has
// one, otherwise the default handler.
void call_handler(const violation_t& violation) {
  // P3400: an assertion with a label that has a local violation handler (a
  // trampoline the compiler emits, with the address of the label's control
  // object) calls it first; if it reports that it handled the violation, the
  // contract-violation handler is not called.
  if (__cxa_local_handler_fn_t local_handler =
          __cxa_find_field_value<__cxa_local_handler_fn_t>(violation.chain, CXA_FIELD_LOCAL_HANDLER, nullptr))
    if (local_handler(__cxa_find_field_value<const void*>(violation.chain, CXA_FIELD_LABEL_PTR, nullptr),
                      &violation) == 1)
      return;
#if defined(_WIN32)
  __contract_invoke_default_handler(&violation);
#else
  if (&__handle_contract_violation)
    __handle_contract_violation(&violation);
  else
    __contract_invoke_default_handler(&violation);
#endif
}

//===----------------------------------------------------------------------===//
// Dispatch
//===----------------------------------------------------------------------===//

// Dispatch a violation to the handler, and terminate the program when the
// handler returns from a violation with a terminating semantic.  The
// termination is std::abort(), which a std::terminate handler does not affect.
void dispatch(const __cxa_contract_data_block* chain, uint8_t semantic) {
  violation_t violation = {chain};
  call_handler(violation);
  if (semantic == CXA_ES_ENFORCE)
    std::abort();
  // P4298: so does noexcept_enforce.
  if (semantic == CXA_ES_NOEXCEPT_ENFORCE)
    std::abort();
}

// Dispatch under the noexcept barrier: a handler that exits via an exception
// terminates the program, with the exception still active for the terminate
// handler to inspect.
void dispatch_noexcept(const __cxa_contract_data_block* chain, uint8_t semantic) noexcept {
#if _LIBCPP_HAS_EXCEPTIONS
  try {
    dispatch(chain, semantic);
  } catch (...) {
    std::terminate();
  }
#else
  dispatch(chain, semantic);
#endif
}

template <bool IsNoexcept>
void dispatch_with_override(void* data, uint8_t kind, uint8_t semantic, uint8_t mode) {
  override_block_t block = {
      reinterpret_cast<const __cxa_descriptor_table_t*>(&override_descriptor),
      static_cast<const __cxa_contract_data_block*>(data),
      kind,
      semantic,
      mode,
  };
  const __cxa_contract_data_block* chain = reinterpret_cast<const __cxa_contract_data_block*>(&block);
  if (IsNoexcept)
    dispatch_noexcept(chain, semantic);
  else
    dispatch(chain, semantic);
}

// The semantic a universal entry point reads from the chain.  A quick_enforce
// violation never reaches the handler: it terminates at once.
uint8_t universal_semantic(const __cxa_contract_data_block* chain) {
  uint8_t semantic = __cxa_find_field_value<uint8_t>(chain, CXA_FIELD_EVALUATION_SEMANTIC, CXA_ES_UNSPECIFIED);
  if (semantic == CXA_ES_QUICK_ENFORCE)
    __builtin_trap();
  return semantic;
}

//===----------------------------------------------------------------------===//
// The default handler
//===----------------------------------------------------------------------===//

// The name of an assertion kind as the diagnostic writes it, or nullptr for
// a violation that has no assertion to name.
const char* kind_name(uint8_t kind) {
  switch (kind) {
  case CXA_AK_PRE:
    return "pre";
  case CXA_AK_POST:
    return "post";
  case CXA_AK_ASSERT:
    return "contract_assert";
  // P3290: the assert macro's.
  case CXA_AK_CASSERT:
    return "assert";
  // P3098: a postcondition's captures'.
  case CXA_AK_POST_CAPTURE:
    return "post capture";
  // P3100: an implicit contract assertion's.
  case CXA_AK_IMPLICIT:
    return "implicit";
  // P3290: a manual violation's, which names no assertion.
  case CXA_AK_MANUAL:
  default:
    return nullptr;
  }
}

// P4301: the report of a violation whose producer supplies one, or nullptr.
// A populator that throws yields a fixed text instead.
const char* find_report(const __cxa_contract_data_block* chain) {
  const __cxa_contract_report_populator* p = __cxa_find_field_ptr<__cxa_contract_report_populator>(chain, CXA_FIELD_REPORT);
  if (!p || !p->populate)
    return nullptr;
#if _LIBCPP_HAS_EXCEPTIONS
  try {
    return p->populate(p->ctx);
  } catch (...) {
    return "Error generating report";
  }
#else
  return p->populate(p->ctx);
#endif
}

} // namespace

// The diagnostic is "file:line: kind(comment) failed", or "exited via
// exception" for a predicate whose evaluation exited via an exception.  A
// location part or comment the violation leaves empty is left out
// (-fcontract-violation-information=none records neither): no ":0: " and no
// "()".
extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS void __contract_invoke_default_handler(const void* violation) {
  const __cxa_contract_data_block* chain = static_cast<const violation_t*>(violation)->chain;

  // P4301: the producer-supplied report, when there is one, ahead of the
  // diagnostic line.
  if (const char* report = find_report(chain); report && *report)
    std::fprintf(stderr, "%s\n", report);

  const char* file = "";
  unsigned line    = 0;
  if (const __cxa_source_location* loc = __cxa_find_field_ptr<__cxa_source_location>(chain, CXA_FIELD_SOURCE_LOCATION)) {
    file = loc->file_name ? loc->file_name : "";
    line = loc->line;
  }
  if (*file)
    std::fprintf(stderr, "%s:%u: ", file, line);
  else if (line != 0)
    std::fprintf(stderr, "line %u: ", line);

  const char* kind    = kind_name(__cxa_find_field_value<uint8_t>(chain, CXA_FIELD_ASSERTION_KIND, CXA_AK_UNSPECIFIED));
  const char* comment = find_string(chain, CXA_FIELD_COMMENT);
  if (comment && *comment && kind)
    std::fprintf(stderr, "%s(%s)", kind, comment);
  else if (comment && *comment)
    std::fputs(comment, stderr);
  else if (kind)
    // The kind without the empty parentheses: "pre failed".
    std::fputs(kind, stderr);
  else
    // A violation of no kind with no comment: say what it is rather than
    // nothing.
    std::fputs("contract violation", stderr);

  switch (__cxa_find_field_value<uint8_t>(chain, CXA_FIELD_DETECTION_MODE, CXA_DM_UNSPECIFIED)) {
  case CXA_DM_PREDICATE_FALSE:
    std::fputs(" failed", stderr);
    break;
  case CXA_DM_EVALUATION_EXCEPTION:
    std::fputs(" exited via exception", stderr);
    break;
  default:
    // Nothing was evaluated.
    break;
  }
  // P3099: the diagnostic message, unless it repeats the comment.
  const char* message = find_string(chain, CXA_FIELD_MESSAGE);
  if (message && *message && (!comment || std::strcmp(message, comment) != 0))
    std::fprintf(stderr, ": %s", message);
  std::fputc('\n', stderr);
  std::fflush(stderr);
}

//===----------------------------------------------------------------------===//
// Entry points
//===----------------------------------------------------------------------===//

extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation(void* data) {
  const __cxa_contract_data_block* chain = static_cast<const __cxa_contract_data_block*>(data);
  dispatch(chain, universal_semantic(chain));
}

extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_noexcept(void* data) noexcept {
  const __cxa_contract_data_block* chain = static_cast<const __cxa_contract_data_block*>(data);
  dispatch_noexcept(chain, universal_semantic(chain));
}

#define CONTRACT_VIOLATION_OBSERVE_ENTRY_POINT(name, kind, semantic, mode)                                             \
  extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_##name(void* data) {                          \
    dispatch_with_override<false>(data, kind, semantic, mode);                                                         \
  }                                                                                                                    \
  extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_##name##_noexcept(void* data) noexcept {      \
    dispatch_with_override<true>(data, kind, semantic, mode);                                                          \
  }

#define CONTRACT_VIOLATION_ENFORCE_ENTRY_POINT(name, kind, semantic, mode)                                             \
  extern "C" [[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_##name(void* data) {             \
    dispatch_with_override<false>(data, kind, semantic, mode);                                                         \
    __builtin_unreachable();                                                                                           \
  }                                                                                                                    \
  extern "C" [[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_##name##_noexcept(void* data)    \
      noexcept {                                                                                                       \
    dispatch_with_override<true>(data, kind, semantic, mode);                                                          \
    __builtin_unreachable();                                                                                           \
  }

#define CONTRACT_VIOLATION_ENTRY_POINTS(name, kind)                                                                    \
  CONTRACT_VIOLATION_OBSERVE_ENTRY_POINT(name##_observe_pf, kind, CXA_ES_OBSERVE, CXA_DM_PREDICATE_FALSE)              \
  CONTRACT_VIOLATION_OBSERVE_ENTRY_POINT(name##_observe_ex, kind, CXA_ES_OBSERVE, CXA_DM_EVALUATION_EXCEPTION)         \
  CONTRACT_VIOLATION_ENFORCE_ENTRY_POINT(name##_enforce_pf, kind, CXA_ES_ENFORCE, CXA_DM_PREDICATE_FALSE)              \
  CONTRACT_VIOLATION_ENFORCE_ENTRY_POINT(name##_enforce_ex, kind, CXA_ES_ENFORCE, CXA_DM_EVALUATION_EXCEPTION)

CONTRACT_VIOLATION_ENTRY_POINTS(pre, CXA_AK_PRE)
CONTRACT_VIOLATION_ENTRY_POINTS(post, CXA_AK_POST)
CONTRACT_VIOLATION_ENTRY_POINTS(assert, CXA_AK_ASSERT)
// P3098: a postcondition's captures.
CONTRACT_VIOLATION_ENTRY_POINTS(post_capture, CXA_AK_POST_CAPTURE)
// P3100: implicit contract assertions.
CONTRACT_VIOLATION_ENTRY_POINTS(implicit, CXA_AK_IMPLICIT)

// P4298: the noexcept semantics' entry points, which are all noexcept.
#define CONTRACT_VIOLATION_NOEXCEPT_OBSERVE_ENTRY_POINT(name, kind, mode)                                              \
  extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_##name##_noexcept(void* data) noexcept {      \
    dispatch_with_override<true>(data, kind, CXA_ES_NOEXCEPT_OBSERVE, mode);                                           \
  }

#define CONTRACT_VIOLATION_NOEXCEPT_ENFORCE_ENTRY_POINT(name, kind, mode)                                              \
  extern "C" [[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_##name##_noexcept(void* data)    \
      noexcept {                                                                                                       \
    dispatch_with_override<true>(data, kind, CXA_ES_NOEXCEPT_ENFORCE, mode);                                           \
    __builtin_unreachable();                                                                                           \
  }

#define CONTRACT_VIOLATION_NOEXCEPT_SEMANTIC_ENTRY_POINTS(name, kind)                                                  \
  CONTRACT_VIOLATION_NOEXCEPT_OBSERVE_ENTRY_POINT(name##_noexcept_observe_pf, kind, CXA_DM_PREDICATE_FALSE)            \
  CONTRACT_VIOLATION_NOEXCEPT_OBSERVE_ENTRY_POINT(name##_noexcept_observe_ex, kind, CXA_DM_EVALUATION_EXCEPTION)       \
  CONTRACT_VIOLATION_NOEXCEPT_ENFORCE_ENTRY_POINT(name##_noexcept_enforce_pf, kind, CXA_DM_PREDICATE_FALSE)            \
  CONTRACT_VIOLATION_NOEXCEPT_ENFORCE_ENTRY_POINT(name##_noexcept_enforce_ex, kind, CXA_DM_EVALUATION_EXCEPTION)

CONTRACT_VIOLATION_NOEXCEPT_SEMANTIC_ENTRY_POINTS(pre, CXA_AK_PRE)
CONTRACT_VIOLATION_NOEXCEPT_SEMANTIC_ENTRY_POINTS(post, CXA_AK_POST)
CONTRACT_VIOLATION_NOEXCEPT_SEMANTIC_ENTRY_POINTS(assert, CXA_AK_ASSERT)
CONTRACT_VIOLATION_NOEXCEPT_SEMANTIC_ENTRY_POINTS(post_capture, CXA_AK_POST_CAPTURE)
// P3100: implicit contract assertions under the noexcept semantics.
CONTRACT_VIOLATION_NOEXCEPT_SEMANTIC_ENTRY_POINTS(implicit, CXA_AK_IMPLICIT)

// P3290: the data block of a violation reported through the C API, and of the
// C runtime's check helpers: libcontracts' c_api.c builds the same one, and
// libc++'s manual-violation API one with the same fields.
namespace {

struct c_data_block_t {
  const __cxa_descriptor_table_t* descriptor;
  const __cxa_contract_data_block* next;
  __cxa_source_location location;
  const char* comment;
  uint8_t kind;
  uint8_t semantic;
  uint8_t mode;
};

struct c_descriptor_t {
  uint8_t header;
  uint8_t num_entries;
  uint8_t field_ids[5];
  uint8_t padding[(7 + alignof(__cxa_descriptor_data_t) - 1) / alignof(__cxa_descriptor_data_t) *
                      alignof(__cxa_descriptor_data_t) -
                  7];
  __cxa_descriptor_data_t data[5];
};

constexpr c_descriptor_t c_descriptor = {
    (1u << 4) | CXA_VENDOR_CLANG, // version 1
    5,
    {CXA_FIELD_SOURCE_LOCATION,
     CXA_FIELD_COMMENT,
     CXA_FIELD_ASSERTION_KIND,
     CXA_FIELD_EVALUATION_SEMANTIC,
     CXA_FIELD_DETECTION_MODE},
    {},
    {{offsetof(c_data_block_t, location)},
     {offsetof(c_data_block_t, comment)},
     {offsetof(c_data_block_t, kind)},
     {offsetof(c_data_block_t, semantic)},
     {offsetof(c_data_block_t, mode)}},
};

c_data_block_t make_c_data_block(
    const char* comment, const char* file, const char* func, unsigned line, uint8_t kind, uint8_t semantic, uint8_t mode) {
  return {reinterpret_cast<const __cxa_descriptor_table_t*>(&c_descriptor),
          nullptr,
          {file ? file : "", func ? func : "", line, 0},
          comment ? comment : "",
          kind,
          semantic,
          mode};
}

} // namespace

// P3290: the C API's manual violations, which clang's <contracts.h> declares
// for C.
extern "C" {
[[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void
stdc_handle_enforced_contract_violation_explicit(const char*, const char*, const char*, unsigned);
_LIBCPP_CONTRACTS_RUNTIME_VIS void
stdc_handle_observed_contract_violation_explicit(const char*, const char*, const char*, unsigned);
[[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void
stdc_handle_quick_enforced_contract_violation_explicit(const char*, const char*, const char*, unsigned);
}

extern "C" [[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void stdc_handle_enforced_contract_violation_explicit(
    const char* comment, const char* file, const char* func, unsigned line) {
  c_data_block_t data = make_c_data_block(comment, file, func, line, CXA_AK_MANUAL, CXA_ES_ENFORCE, CXA_DM_UNSPECIFIED);
  __cxa_contract_violation(&data);
  std::abort();
}

extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS void stdc_handle_observed_contract_violation_explicit(
    const char* comment, const char* file, const char* func, unsigned line) {
  c_data_block_t data = make_c_data_block(comment, file, func, line, CXA_AK_MANUAL, CXA_ES_OBSERVE, CXA_DM_UNSPECIFIED);
  __cxa_contract_violation(&data);
}

extern "C" [[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void
stdc_handle_quick_enforced_contract_violation_explicit(const char*, const char*, const char*, unsigned) {
  // Terminates at once, without the handler.
  __builtin_trap();
}

// P4299: the C runtime's dispatch primitives.
extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS void
__contract_dispatch_core(const __cxa_contract_data_block* chain, uint8_t semantic) {
  dispatch(chain, semantic);
}

extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS void
__contract_dispatch_core_noexcept(const __cxa_contract_data_block* chain, uint8_t semantic) noexcept {
  dispatch_noexcept(chain, semantic);
}

// A noexcept semantic must not let the handler's exception escape: this is
// how C code reports one, since it cannot name the noexcept entry points.
extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS void
__dispatch_with_override_core(void* data, uint8_t kind, uint8_t semantic, uint8_t mode) {
  if (semantic == CXA_ES_NOEXCEPT_OBSERVE || semantic == CXA_ES_NOEXCEPT_ENFORCE)
    dispatch_with_override<true>(data, kind, semantic, mode);
  else
    dispatch_with_override<false>(data, kind, semantic, mode);
}

// P4299: the C runtime's check helpers.
extern "C" [[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __c_contract_check_enforce(
    const char* comment, const char* file, const char* func, unsigned line, unsigned char kind) {
  c_data_block_t data = make_c_data_block(comment, file, func, line, kind, CXA_ES_ENFORCE, CXA_DM_PREDICATE_FALSE);
  __cxa_contract_violation(&data);
  std::abort();
}

extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS void __c_contract_check_observe(
    const char* comment, const char* file, const char* func, unsigned line, unsigned char kind) {
  c_data_block_t data = make_c_data_block(comment, file, func, line, kind, CXA_ES_OBSERVE, CXA_DM_PREDICATE_FALSE);
  __cxa_contract_violation(&data);
}

extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS void __c_contract_check_noexcept(
    const char* comment, const char* file, const char* func, unsigned line, unsigned char kind, unsigned char semantic) {
  c_data_block_t data = make_c_data_block(comment, file, func, line, kind, semantic, CXA_DM_PREDICATE_FALSE);
  dispatch_noexcept(reinterpret_cast<const __cxa_contract_data_block*>(&data), semantic);
}

// P4299: the C accessors of a contract_violation_t, which is a
// std::contracts::contract_violation: a pointer to the chain.  Clang's
// <contracts.h> declares them for C.
extern "C" {
_LIBCPP_CONTRACTS_RUNTIME_VIS const char* stdc_contract_violation_comment(const void*);
_LIBCPP_CONTRACTS_RUNTIME_VIS const char* stdc_contract_violation_file(const void*);
_LIBCPP_CONTRACTS_RUNTIME_VIS const char* stdc_contract_violation_function(const void*);
_LIBCPP_CONTRACTS_RUNTIME_VIS unsigned stdc_contract_violation_line(const void*);
_LIBCPP_CONTRACTS_RUNTIME_VIS unsigned stdc_contract_violation_column(const void*);
_LIBCPP_CONTRACTS_RUNTIME_VIS int stdc_contract_violation_kind(const void*);
_LIBCPP_CONTRACTS_RUNTIME_VIS int stdc_contract_violation_semantic(const void*);
_LIBCPP_CONTRACTS_RUNTIME_VIS int stdc_contract_violation_detection_mode(const void*);
_LIBCPP_CONTRACTS_RUNTIME_VIS int stdc_contract_violation_is_terminating(const void*);
}

// The accessors' helpers.
namespace {

const __cxa_contract_data_block* c_chain(const void* violation) {
  return static_cast<const violation_t*>(violation)->chain;
}

const __cxa_source_location* c_location(const void* violation) {
  return __cxa_find_field_ptr<__cxa_source_location>(c_chain(violation), CXA_FIELD_SOURCE_LOCATION);
}

int c_byte(const void* violation, uint8_t id) {
  return __cxa_find_field_value<uint8_t>(c_chain(violation), id, 0);
}

} // namespace

extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS const char* stdc_contract_violation_comment(const void* violation) {
  const char* comment = find_string(c_chain(violation), CXA_FIELD_COMMENT);
  return comment ? comment : "";
}

extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS const char* stdc_contract_violation_file(const void* violation) {
  const __cxa_source_location* loc = c_location(violation);
  return loc && loc->file_name ? loc->file_name : "";
}

extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS const char* stdc_contract_violation_function(const void* violation) {
  const __cxa_source_location* loc = c_location(violation);
  return loc && loc->function_name ? loc->function_name : "";
}

extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS unsigned stdc_contract_violation_line(const void* violation) {
  const __cxa_source_location* loc = c_location(violation);
  return loc ? loc->line : 0;
}

extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS unsigned stdc_contract_violation_column(const void* violation) {
  const __cxa_source_location* loc = c_location(violation);
  return loc ? loc->column : 0;
}

extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS int stdc_contract_violation_kind(const void* violation) {
  return c_byte(violation, CXA_FIELD_ASSERTION_KIND);
}

extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS int stdc_contract_violation_semantic(const void* violation) {
  return c_byte(violation, CXA_FIELD_EVALUATION_SEMANTIC);
}

extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS int stdc_contract_violation_detection_mode(const void* violation) {
  return c_byte(violation, CXA_FIELD_DETECTION_MODE);
}

extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS int stdc_contract_violation_is_terminating(const void* violation) {
  int semantic = c_byte(violation, CXA_FIELD_EVALUATION_SEMANTIC);
  return semantic == CXA_ES_ENFORCE || semantic == CXA_ES_QUICK_ENFORCE || semantic == CXA_ES_NOEXCEPT_ENFORCE;
}

// P3100: a sanitizer runtime reports an error it detected through the
// contract-violation handler, as an implicit contract violation.  'semantic'
// is the sanitizer's wire value: 2 is noexcept_enforce, anything else
// noexcept_observe.  The handler always returns here: terminating is the
// sanitizer's job.  'report', when it has a populator, is chained on as the
// violation's report field.  ABI-identical to libcontracts' and GCC's.
namespace {

struct c_report_block_t {
  const __cxa_descriptor_table_t* descriptor;
  const __cxa_contract_data_block* next;
  __cxa_contract_report_populator report;
};

struct c_report_descriptor_t {
  uint8_t header;
  uint8_t num_entries;
  uint8_t field_ids[1];
  uint8_t padding[(3 + alignof(__cxa_descriptor_data_t) - 1) / alignof(__cxa_descriptor_data_t) *
                      alignof(__cxa_descriptor_data_t) -
                  3];
  __cxa_descriptor_data_t data[1];
};

constexpr c_report_descriptor_t c_report_descriptor = {
    (1u << 4) | CXA_VENDOR_CLANG, // version 1
    1,
    {CXA_FIELD_REPORT},
    {},
    {{offsetof(c_report_block_t, report)}},
};

} // namespace

// The sanitizer runtimes declare it (sanitizer_contract_routing.h).
extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_sanitizer(
    const char*, const char*, unsigned, unsigned char, const __cxa_contract_report_populator*);

extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_sanitizer(
    const char* comment, const char* file, unsigned line, unsigned char semantic, const __cxa_contract_report_populator* report) {
  c_data_block_t data = make_c_data_block(
      comment,
      file,
      "",
      line,
      CXA_AK_IMPLICIT,
      semantic == 2 ? CXA_ES_NOEXCEPT_ENFORCE : CXA_ES_NOEXCEPT_OBSERVE,
      CXA_DM_PREDICATE_FALSE);
  c_report_block_t report_block;
  if (report && report->populate) {
    report_block = {reinterpret_cast<const __cxa_descriptor_table_t*>(&c_report_descriptor), nullptr, *report};
    data.next    = reinterpret_cast<const __cxa_contract_data_block*>(&report_block);
  }
  // Dispatched as observe, so that the dispatch never terminates, and under
  // the noexcept barrier: the sanitizer's report path cannot be unwound.
  dispatch_noexcept(reinterpret_cast<const __cxa_contract_data_block*>(&data), CXA_ES_OBSERVE);
}

// P3100: the pure-virtual-call termini.  Each reports the generic implicit
// violation "pure virtual function called", with no source location (a
// terminus is shared by every pure virtual configured to its semantic).  A
// pure-virtual call has no valid continuation, so each one that returns from
// the handler terminates; a throwing handler unwinds out of the non-noexcept
// ones and terminates at the barrier of the noexcept ones.
extern "C" [[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_pure_virtual_quick(void) noexcept {
  __builtin_trap();
}

extern "C" [[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_pure_virtual_enforce(void) {
  __c_contract_check_enforce("pure virtual function called", "", "", 0, CXA_AK_IMPLICIT);
}

extern "C" [[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_pure_virtual_noexcept_enforce(void) noexcept {
  __c_contract_check_noexcept("pure virtual function called", "", "", 0, CXA_AK_IMPLICIT, CXA_ES_NOEXCEPT_ENFORCE);
  __builtin_unreachable();
}

// Not std::terminate(), which would say "terminate called without an active
// exception".
extern "C" [[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_pure_virtual_observe(void) {
  __c_contract_check_observe("pure virtual function called", "", "", 0, CXA_AK_IMPLICIT);
  std::abort();
}

extern "C" [[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_pure_virtual_noexcept_observe(void) noexcept {
  __c_contract_check_noexcept("pure virtual function called", "", "", 0, CXA_AK_IMPLICIT, CXA_ES_NOEXCEPT_OBSERVE);
  std::abort();
}
