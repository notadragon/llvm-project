//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

#ifndef _LIBCPP_CONTRACTS_ABI_H
#define _LIBCPP_CONTRACTS_ABI_H

// The wire format of the Itanium C++ Contracts ABI
// (https://github.com/notadragon/efcs_contracts-abi-specification).
//
// This header defines the binary interface between the code the compiler emits
// for a contract assertion and the contract-violation runtime: the data block
// chain that describes a violation, the descriptor tables that make the blocks
// self-describing, the enumerations encoded in them, and the entry points the
// compiler calls when a violation is detected.  The entry points are provided
// by the contract-violation runtime, libc++abi's (or libc++'s own when libc++
// is not built on libc++abi; see libcxx/src/support/contracts_runtime.ipp);
// std::contracts::contract_violation is a wrapper around the chain pointer
// that reads the data through __cxa_find_field.
//
// Every type, enumerator value and symbol name here is ABI: it must stay
// byte-compatible with the specification and with the other implementations
// of it (GCC's bits/contracts_abi.h, and libcontracts' contracts-abi.h, the
// runtime of C programs).

#include <__config>
#include <cstddef>
#include <cstdint>

#if !defined(_LIBCPP_HAS_NO_PRAGMA_SYSTEM_HEADER)
#  pragma GCC system_header
#endif

// The symbols of the contract-violation runtime are provided by the library
// that hosts it: libc++abi, or libc++ itself when it is built on another ABI
// library.  The host declares them with its export annotation, so that its
// definitions are exported; everywhere else they have default visibility and
// no dllimport annotation, since the host is not known.
#if defined(_LIBCXXABI_BUILDING_LIBRARY)
#  define _LIBCPP_CONTRACTS_RUNTIME_VIS _LIBCXXABI_FUNC_VIS
#elif defined(_LIBCPP_BUILDING_LIBRARY) && !defined(LIBCXX_BUILDING_LIBCXXABI)
#  define _LIBCPP_CONTRACTS_RUNTIME_VIS _LIBCPP_EXPORTED_FROM_ABI
#elif defined(_LIBCPP_OBJECT_FORMAT_COFF)
#  define _LIBCPP_CONTRACTS_RUNTIME_VIS
#else
#  define _LIBCPP_CONTRACTS_RUNTIME_VIS _LIBCPP_VISIBILITY("default")
#endif

namespace __cxxabiv1 {

// The source location of an assertion.  This has the layout of the data
// std::source_location refers to (std::source_location::__impl in libc++ and
// libstdc++), so that a source_location can refer to it directly.
struct __cxa_source_location {
  const char* file_name;
  const char* function_name;
  unsigned line;
  unsigned column;
};

// The ABI encodings of the std::contracts enumerations.  Each has fixed
// enumerator values and a fixed underlying type, independent of the standard
// library's types, and 0 means "unspecified": the value of a field that is
// absent from the chain.

enum __cxa_assertion_kind_t : __UINT8_TYPE__ {
  CXA_AK_UNSPECIFIED = 0x00,
  CXA_AK_PRE         = 0x01,
  CXA_AK_POST        = 0x02,
  CXA_AK_ASSERT      = 0x03,
  // P3290: a manual violation's, and the assert macro's.
  CXA_AK_MANUAL  = 0x04,
  CXA_AK_CASSERT = 0x05,
  // P3098: a postcondition's captures'.
  CXA_AK_POST_CAPTURE = 0x06,
  // P3100: an implicit contract assertion's.
  CXA_AK_IMPLICIT = 0x07,
}; // __cxa_assertion_kind_t

enum __cxa_evaluation_semantic_t : __UINT8_TYPE__ {
  CXA_ES_UNSPECIFIED   = 0x00,
  CXA_ES_IGNORE        = 0x01,
  CXA_ES_OBSERVE       = 0x02,
  CXA_ES_ENFORCE       = 0x03,
  CXA_ES_QUICK_ENFORCE = 0x04,
  // P4298: the noexcept semantics.
  CXA_ES_NOEXCEPT_OBSERVE = 0x06,
  CXA_ES_NOEXCEPT_ENFORCE = 0x07,
}; // __cxa_evaluation_semantic_t

enum __cxa_detection_mode_t : __UINT8_TYPE__ {
  CXA_DM_UNSPECIFIED          = 0x00,
  CXA_DM_PREDICATE_FALSE      = 0x01,
  CXA_DM_EVALUATION_EXCEPTION = 0x02,
};

// Field IDs.  Each ID identifies both a logical field and its encoding; the
// first block of the chain that has a field provides it.
enum __cxa_field_id_t : __UINT8_TYPE__ {
  // Standard fields (< 0x40): a byte offset into the containing data block.
  CXA_FIELD_SOURCE_LOCATION     = 0x01,
  CXA_FIELD_COMMENT             = 0x02,
  CXA_FIELD_ASSERTION_KIND      = 0x07,
  CXA_FIELD_EVALUATION_SEMANTIC = 0x08,
  CXA_FIELD_DETECTION_MODE      = 0x09,
  // P3099: the diagnostic message.
  CXA_FIELD_MESSAGE = 0x03,
  // P3400: the label's control object, and the function that queries it.
  CXA_FIELD_QUERY_FUNCTION = 0x05,
  CXA_FIELD_LABEL_PTR      = 0x06,
  // P3400: the label's local violation handler.
  CXA_FIELD_LOCAL_HANDLER = 0x04,
  // P4301: the report, populated on demand by its producer.
  CXA_FIELD_REPORT = 0x0B,

  // Extended fields (>= 0x40): a direct pointer, not an offset.
  CXA_FIELD_EXTENDED = 0x40,
  // 0x40 - 0x7F: vendor-specific extensions.
  // 0x80 - 0xFF: reserved for future use.
};

// Vendor IDs (4 bits, packed into the descriptor table header).
enum __cxa_vendor_id_t : __UINT8_TYPE__ {
  CXA_VENDOR_GENERIC = 0x0,
  CXA_VENDOR_GCC     = 0x1,
  CXA_VENDOR_CLANG   = 0x2,
  CXA_VENDOR_MSVC    = 0x3,
};

// Descriptor data entry.  For a standard field (ID < 0x40), 'offset' is a
// byte offset into the containing data block; for an extended field (ID >=
// 0x40), 'pointer' points directly at the data.
union __cxa_descriptor_data_t {
  __UINTPTR_TYPE__ offset;
  const void* pointer;
};

// Descriptor table: which fields a data block has and where to find them.
//
// Binary layout:
//   byte 0:     [table_version : 4 bits][vendor_id : 4 bits]
//   byte 1:     num_entries
//   bytes 2..:  field_ids[num_entries]
//   <padding to alignof(__cxa_descriptor_data_t)>
//   data[num_entries] (__cxa_descriptor_data_t)
struct __cxa_descriptor_table_t {
  __UINT8_TYPE__ header;
  __UINT8_TYPE__ num_entries;
  __UINT8_TYPE__ field_ids[];

  __UINT8_TYPE__
  table_version() const { return header >> 4; }

  __UINT8_TYPE__
  vendor_id() const { return header & 0x0F; }

  const __cxa_descriptor_data_t* data() const {
    auto __p = reinterpret_cast<__UINTPTR_TYPE__>(field_ids + num_entries);
    __p      = (__p + alignof(__cxa_descriptor_data_t) - 1) & ~(alignof(__cxa_descriptor_data_t) - 1);
    return reinterpret_cast<const __cxa_descriptor_data_t*>(__p);
  }
};

// Data block: one node of the chain describing a violation.  The runtime walks
// it head to tail, taking the first occurrence of each field.
struct __cxa_contract_data_block {
  const __cxa_descriptor_table_t* descriptor;
  const __cxa_contract_data_block* next;
  // Field data follows (laid out as the descriptor says, at byte offsets from
  // the start of this struct).
};

// P3400: a local violation handler.  The second argument points to the
// contract_violation object (void*, to avoid depending on std::contracts).
using __cxa_local_handler_fn_t = int (*)(const void* /*label_ptr*/, const void* /*contract_violation_ptr*/);

// P3400: the function that queries a label's control object.
using __cxa_query_fn_t = void* (*)(const void* /*label_ptr*/, const void* /*key*/, std::size_t /*index*/);

// P4301: a lazy report populator.  report() calls populate(ctx) on demand and
// returns a producer-owned NUL-terminated string valid for the violation's
// lifetime.
struct __cxa_contract_report_populator {
  const char* (*populate)(const void*);
  const void* ctx;
};

// Chain walking: walks the chain head to tail, looking in each block's
// descriptor for any of the 'ids', and returns the address of the field data
// where the first match is found, or nullptr.
extern "C" _LIBCPP_CONTRACTS_RUNTIME_VIS const void*
__cxa_find_field(const __cxa_contract_data_block* __chain, const __UINT8_TYPE__* __ids, __UINT8_TYPE__ __num_ids);

// Typed convenience: the value of a scalar field.
template <typename _Tp>
_LIBCPP_HIDE_FROM_ABI _Tp
__cxa_find_field_value(const __cxa_contract_data_block* __chain, __UINT8_TYPE__ __field_id, _Tp __default_value) {
  __UINT8_TYPE__ __ids[] = {__field_id};
  auto __p               = __cxa_find_field(__chain, __ids, 1);
  if (__p)
    return *static_cast<const _Tp*>(__p);
  return __default_value;
}

// Typed convenience: the address of a structured field.
template <typename _Tp>
_LIBCPP_HIDE_FROM_ABI const _Tp*
__cxa_find_field_ptr(const __cxa_contract_data_block* __chain, __UINT8_TYPE__ __field_id) {
  __UINT8_TYPE__ __ids[] = {__field_id};
  return static_cast<const _Tp*>(__cxa_find_field(__chain, __ids, 1));
}

} // namespace __cxxabiv1

// The entry points the compiler calls, and the default handler.  Each entry
// point takes the address of the head of a data block chain.
extern "C" {

// The default contract-violation handler: prints a diagnostic for the
// contract_violation object (a pointer to the chain pointer) it is passed.
// std::contracts::invoke_default_contract_violation_handler calls it.
_LIBCPP_CONTRACTS_RUNTIME_VIS void __contract_invoke_default_handler(const void* __violation);

// The universal entry points: the kind, semantic and detection mode are read
// from the chain.
_LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation(void* __data);
_LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_noexcept(void* __data) noexcept;

// The specialized entry points: __cxa_contract_violation_<kind>_<semantic>_
// <mode>[_noexcept], where <mode> is pf (the predicate was false) or ex (its
// evaluation exited via an exception), and _noexcept terminates when the
// handler exits via an exception.  The enforce ones do not return.
#define _LIBCPP_CONTRACTS_ENTRY_POINTS(__kind)                                                                       \
  _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_##__kind##_observe_pf(void*);                          \
  _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_##__kind##_observe_pf_noexcept(void*) noexcept;        \
  _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_##__kind##_observe_ex(void*);                          \
  _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_##__kind##_observe_ex_noexcept(void*) noexcept;        \
  [[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_##__kind##_enforce_pf(void*);             \
  [[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_##__kind##_enforce_pf_noexcept(           \
      void*) noexcept;                                                                                               \
  [[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_##__kind##_enforce_ex(void*);             \
  [[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_##__kind##_enforce_ex_noexcept(           \
      void*) noexcept;
_LIBCPP_CONTRACTS_ENTRY_POINTS(pre)
_LIBCPP_CONTRACTS_ENTRY_POINTS(post)
_LIBCPP_CONTRACTS_ENTRY_POINTS(assert)
// P3098: a postcondition's captures.
_LIBCPP_CONTRACTS_ENTRY_POINTS(post_capture)
// P3100: implicit contract assertions.
_LIBCPP_CONTRACTS_ENTRY_POINTS(implicit)

// P4298: the noexcept semantics' entry points, which are all noexcept.
#define _LIBCPP_CONTRACTS_NOEXCEPT_SEMANTIC_ENTRY_POINTS(__kind)                                                     \
  _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_##__kind##_noexcept_observe_pf_noexcept(               \
      void*) noexcept;                                                                                               \
  _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_##__kind##_noexcept_observe_ex_noexcept(               \
      void*) noexcept;                                                                                               \
  [[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_##__kind##_noexcept_enforce_pf_noexcept(  \
      void*) noexcept;                                                                                               \
  [[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_contract_violation_##__kind##_noexcept_enforce_ex_noexcept(  \
      void*) noexcept;
_LIBCPP_CONTRACTS_NOEXCEPT_SEMANTIC_ENTRY_POINTS(pre)
_LIBCPP_CONTRACTS_NOEXCEPT_SEMANTIC_ENTRY_POINTS(post)
_LIBCPP_CONTRACTS_NOEXCEPT_SEMANTIC_ENTRY_POINTS(assert)
_LIBCPP_CONTRACTS_NOEXCEPT_SEMANTIC_ENTRY_POINTS(post_capture)
// P3100: implicit contract assertions under the noexcept semantics.
_LIBCPP_CONTRACTS_NOEXCEPT_SEMANTIC_ENTRY_POINTS(implicit)

// P4299: the dispatch primitives and the check helpers of the C runtime
// (libcontracts), which C translation units call; the C++ runtime provides
// them too, for programs that mix C and C++ and link only the C++ runtime.
_LIBCPP_CONTRACTS_RUNTIME_VIS void
__contract_dispatch_core(const __cxxabiv1::__cxa_contract_data_block* __chain, __UINT8_TYPE__ __semantic);
_LIBCPP_CONTRACTS_RUNTIME_VIS void __contract_dispatch_core_noexcept(
    const __cxxabiv1::__cxa_contract_data_block* __chain, __UINT8_TYPE__ __semantic) noexcept;
_LIBCPP_CONTRACTS_RUNTIME_VIS void
__dispatch_with_override_core(void* __data, __UINT8_TYPE__ __kind, __UINT8_TYPE__ __semantic, __UINT8_TYPE__ __mode);
[[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __c_contract_check_enforce(
    const char* __comment, const char* __file, const char* __func, unsigned __line, unsigned char __kind);
_LIBCPP_CONTRACTS_RUNTIME_VIS void __c_contract_check_observe(
    const char* __comment, const char* __file, const char* __func, unsigned __line, unsigned char __kind);
_LIBCPP_CONTRACTS_RUNTIME_VIS void __c_contract_check_noexcept(
    const char* __comment,
    const char* __file,
    const char* __func,
    unsigned __line,
    unsigned char __kind,
    unsigned char __semantic);

// P3100: the pure-virtual-call termini.  The compiler points a pure virtual's
// vtable slot at one of these instead of __cxa_pure_virtual when the class's
// implicit contract configuration selects a checking semantic.
[[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_pure_virtual_quick(void) noexcept;
[[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_pure_virtual_enforce(void);
[[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_pure_virtual_noexcept_enforce(void) noexcept;
[[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_pure_virtual_observe(void);
[[noreturn]] _LIBCPP_CONTRACTS_RUNTIME_VIS void __cxa_pure_virtual_noexcept_observe(void) noexcept;

} // extern "C"

#endif // _LIBCPP_CONTRACTS_ABI_H
