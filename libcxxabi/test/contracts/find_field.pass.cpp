//===----------------------------------------------------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//

// UNSUPPORTED: c++03, c++11, c++14, c++17

// __cxa_find_field walks the chain head to tail; the first block that has any
// of the requested fields provides it, a block without a descriptor is
// skipped, and an extended field is found through its pointer.

#include <cassert>
#include <cstring>

#include "support.h"

using namespace __cxxabiv1;

struct ExtendedBlock {
  const __cxa_descriptor_table_t* descriptor;
  const __cxa_contract_data_block* next;
};

int main(int, char**) {
  BasicBlock tail = make_basic_block("tail.cpp", "g", 2, 3, "tail");
  KindBlock kinds = make_kind_block(CXA_AK_POST, CXA_ES_OBSERVE, CXA_DM_PREDICATE_FALSE, tail.get());
  BasicBlock head = make_basic_block("head.cpp", "f", 1, 2, "head", kinds.get());

  // The first block with the field provides it.
  const char* const* comment = __cxa_find_field_ptr<const char*>(head.get(), CXA_FIELD_COMMENT);
  assert(comment && std::strcmp(*comment, "head") == 0);
  assert(__cxa_find_field_value<std::uint8_t>(head.get(), CXA_FIELD_ASSERTION_KIND, 0) == CXA_AK_POST);

  // A field no block has.
  assert(__cxa_find_field_ptr<void>(head.get(), 0x3F) == nullptr);

  // Any of several IDs: the first block that has one of them provides it.
  const std::uint8_t ids[] = {CXA_FIELD_ASSERTION_KIND, CXA_FIELD_COMMENT};
  assert(__cxa_find_field(head.get(), ids, 2) == &head.comment);

  // A block without a descriptor is skipped.
  ExtendedBlock skipped = {nullptr, tail.get()};
  const char* const* tail_comment =
      __cxa_find_field_ptr<const char*>(reinterpret_cast<const __cxa_contract_data_block*>(&skipped), CXA_FIELD_COMMENT);
  assert(tail_comment && std::strcmp(*tail_comment, "tail") == 0);

  // An extended field holds a pointer to its data, not an offset.
  static const int payload = 42;
  DescriptorTable<1> extended_descriptor = {kClangHeader, 1, {CXA_FIELD_EXTENDED}, {}, {}};
  extended_descriptor.data[0].pointer    = &payload;
  ExtendedBlock extended                 = {extended_descriptor.get(), nullptr};
  assert(__cxa_find_field_ptr<int>(reinterpret_cast<const __cxa_contract_data_block*>(&extended), CXA_FIELD_EXTENDED) ==
         &payload);

  // An empty chain.
  assert(__cxa_find_field_ptr<void>(nullptr, CXA_FIELD_COMMENT) == nullptr);
  return 0;
}
