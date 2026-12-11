//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

// Support for testing the contract-violation runtime of the Itanium C++
// Contracts ABI: data block chains built by hand, exactly as the specification
// lays them out, and a reader of the chain the handler is passed, so that the
// tests depend neither on the compiler's support for contracts nor on libc++'s
// std::contracts::contract_violation.

#ifndef LIBCXXABI_TEST_CONTRACTS_SUPPORT_H
#define LIBCXXABI_TEST_CONTRACTS_SUPPORT_H

#include <cstddef>
#include <cstdint>

#include <__contracts/abi.h>

// An independent statement of the ABI's constants, to check the header
// against the specification.
static_assert(__cxxabiv1::CXA_AK_UNSPECIFIED == 0x00, "");
static_assert(__cxxabiv1::CXA_AK_PRE == 0x01, "");
static_assert(__cxxabiv1::CXA_AK_POST == 0x02, "");
static_assert(__cxxabiv1::CXA_AK_ASSERT == 0x03, "");
static_assert(__cxxabiv1::CXA_ES_UNSPECIFIED == 0x00, "");
static_assert(__cxxabiv1::CXA_ES_IGNORE == 0x01, "");
static_assert(__cxxabiv1::CXA_ES_OBSERVE == 0x02, "");
static_assert(__cxxabiv1::CXA_ES_ENFORCE == 0x03, "");
static_assert(__cxxabiv1::CXA_ES_QUICK_ENFORCE == 0x04, "");
static_assert(__cxxabiv1::CXA_DM_UNSPECIFIED == 0x00, "");
static_assert(__cxxabiv1::CXA_DM_PREDICATE_FALSE == 0x01, "");
static_assert(__cxxabiv1::CXA_DM_EVALUATION_EXCEPTION == 0x02, "");
static_assert(__cxxabiv1::CXA_FIELD_SOURCE_LOCATION == 0x01, "");
static_assert(__cxxabiv1::CXA_FIELD_COMMENT == 0x02, "");
static_assert(__cxxabiv1::CXA_FIELD_ASSERTION_KIND == 0x07, "");
static_assert(__cxxabiv1::CXA_FIELD_EVALUATION_SEMANTIC == 0x08, "");
static_assert(__cxxabiv1::CXA_FIELD_DETECTION_MODE == 0x09, "");
static_assert(__cxxabiv1::CXA_FIELD_EXTENDED == 0x40, "");
static_assert(__cxxabiv1::CXA_VENDOR_GENERIC == 0x0, "");
static_assert(__cxxabiv1::CXA_VENDOR_CLANG == 0x2, "");

static_assert(sizeof(__cxxabiv1::__cxa_source_location) == 2 * sizeof(void*) + 2 * sizeof(unsigned), "");
static_assert(sizeof(__cxxabiv1::__cxa_descriptor_data_t) == sizeof(void*), "");
static_assert(sizeof(__cxxabiv1::__cxa_contract_data_block) == 2 * sizeof(void*), "");
static_assert(offsetof(__cxxabiv1::__cxa_contract_data_block, next) == sizeof(void*), "");

// A descriptor table with N entries, laid out as the specification requires:
// header, num_entries, field_ids[N], padding to the alignment of the data
// entries, data[N].
template <std::size_t N>
struct DescriptorTable {
  std::uint8_t header;
  std::uint8_t num_entries;
  std::uint8_t field_ids[N];
  std::uint8_t padding[(2 + N + sizeof(void*) - 1) / sizeof(void*) * sizeof(void*) - (2 + N)];
  __cxxabiv1::__cxa_descriptor_data_t data[N];

  const __cxxabiv1::__cxa_descriptor_table_t* get() const {
    return reinterpret_cast<const __cxxabiv1::__cxa_descriptor_table_t*>(this);
  }
};

constexpr std::uint8_t kGenericHeader = (1u << 4) | __cxxabiv1::CXA_VENDOR_GENERIC;
constexpr std::uint8_t kClangHeader   = (1u << 4) | __cxxabiv1::CXA_VENDOR_CLANG;

// The data block the compiler emits: the source location and the comment.
struct BasicBlock {
  const __cxxabiv1::__cxa_descriptor_table_t* descriptor;
  const __cxxabiv1::__cxa_contract_data_block* next;
  __cxxabiv1::__cxa_source_location location;
  const char* comment;

  const __cxxabiv1::__cxa_contract_data_block* get() const {
    return reinterpret_cast<const __cxxabiv1::__cxa_contract_data_block*>(this);
  }
  void* data() const { return const_cast<BasicBlock*>(this); }
};

inline const DescriptorTable<2> basic_descriptor = {
    kClangHeader,
    2,
    {__cxxabiv1::CXA_FIELD_SOURCE_LOCATION, __cxxabiv1::CXA_FIELD_COMMENT},
    {},
    {{offsetof(BasicBlock, location)}, {offsetof(BasicBlock, comment)}},
};

inline BasicBlock make_basic_block(const char* file,
                                   const char* function,
                                   unsigned line,
                                   unsigned column,
                                   const char* comment,
                                   const __cxxabiv1::__cxa_contract_data_block* next = nullptr) {
  return BasicBlock{basic_descriptor.get(), next, {file, function, line, column}, comment};
}

// A block with the kind, semantic and detection mode fields, as a block the
// universal entry points are called with, or an override block, has.
struct KindBlock {
  const __cxxabiv1::__cxa_descriptor_table_t* descriptor;
  const __cxxabiv1::__cxa_contract_data_block* next;
  std::uint8_t kind;
  std::uint8_t semantic;
  std::uint8_t mode;

  const __cxxabiv1::__cxa_contract_data_block* get() const {
    return reinterpret_cast<const __cxxabiv1::__cxa_contract_data_block*>(this);
  }
  void* data() const { return const_cast<KindBlock*>(this); }
};

inline const DescriptorTable<3> kind_descriptor = {
    kGenericHeader,
    3,
    {__cxxabiv1::CXA_FIELD_ASSERTION_KIND,
     __cxxabiv1::CXA_FIELD_EVALUATION_SEMANTIC,
     __cxxabiv1::CXA_FIELD_DETECTION_MODE},
    {},
    {{offsetof(KindBlock, kind)}, {offsetof(KindBlock, semantic)}, {offsetof(KindBlock, mode)}},
};

inline KindBlock make_kind_block(std::uint8_t kind,
                                 std::uint8_t semantic,
                                 std::uint8_t mode,
                                 const __cxxabiv1::__cxa_contract_data_block* next = nullptr) {
  return KindBlock{kind_descriptor.get(), next, kind, semantic, mode};
}

// What the handler sees: the address of an object holding the chain pointer,
// read here the way std::contracts::contract_violation reads it.
struct Violation {
  const __cxxabiv1::__cxa_contract_data_block* chain;

  std::uint8_t byte(std::uint8_t id) const { return __cxxabiv1::__cxa_find_field_value<std::uint8_t>(chain, id, 0); }
  std::uint8_t kind() const { return byte(__cxxabiv1::CXA_FIELD_ASSERTION_KIND); }
  std::uint8_t semantic() const { return byte(__cxxabiv1::CXA_FIELD_EVALUATION_SEMANTIC); }
  std::uint8_t mode() const { return byte(__cxxabiv1::CXA_FIELD_DETECTION_MODE); }
  const char* comment() const {
    const char* const* p = __cxxabiv1::__cxa_find_field_ptr<const char*>(chain, __cxxabiv1::CXA_FIELD_COMMENT);
    return p ? *p : "";
  }
  const __cxxabiv1::__cxa_source_location* location() const {
    return __cxxabiv1::__cxa_find_field_ptr<__cxxabiv1::__cxa_source_location>(
        chain, __cxxabiv1::CXA_FIELD_SOURCE_LOCATION);
  }
};

// The replacement handler is reached through the C-linkage symbol the compiler
// emits as an alias of ::handle_contract_violation.  The tests define the
// symbol directly, which does not depend on the compiler's support for
// contracts.
#define CONTRACTS_TEST_HANDLER() extern "C" void __handle_contract_violation([[maybe_unused]] const void* violation_ptr)

#endif // LIBCXXABI_TEST_CONTRACTS_SUPPORT_H
