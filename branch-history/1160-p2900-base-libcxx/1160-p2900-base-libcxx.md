---
id: 1160-p2900-base-libcxx
subject: '[libc++][contracts] <contracts> and std::contracts::contract_violation'
depends: []
regenerates: []
fixes: []
---

## Rationale

WRITE ME.  Why this commit exists as a unit, and what a reviewer should be
looking at.  Becomes the commit message body.

## Compile gap

WRITE ME.  The forward references this commit would need stubbed, and any
semantic trap that identifiers cannot show.

## Contents
- clang/test/Contracts/Runnable/library-compiler-interface.cpp : *
- clang/test/Contracts/default-handler-noexcept.cpp : *
- libcxx/include/CMakeLists.txt : *
- libcxx/include/assert.h : *
- libcxx/include/contracts : /#ifndef _LIBCPP_CONTRACTS/, @contracts, @char, @assertion_kind, @__UINT16_TYPE__, @evaluation_semantic, @detection_mode, @evaluation_semantic_set, @public, @handled, @contract_violation, /__cxa_contract_data_block\* __chain_/, @invoke_default_contract_violation_handler, @__handle_manual_contract_violation, /__can_throw=\*\/true/, @__attribute__
- libcxx/include/module.modulemap.in : *
- libcxx/include/source_location : *
- libcxx/include/version : *
- libcxx/modules/CMakeLists.txt : *
- libcxx/modules/std.cppm.in : *
- libcxx/modules/std/contracts.inc : *
- libcxx/src/CMakeLists.txt : *
- libcxx/src/contracts.cpp : *
- libcxx/test/extensions/libcxx/no_assert_include.gen.py : *
- libcxx/test/libcxx/module_std.gen.py : *
- libcxx/test/libcxx/transitive_includes/cxx26.csv : *
- libcxx/test/libcxx/transitive_includes/cxx29.csv : *
- libcxx/test/std/contracts/enums.compile.pass.cpp : *
- libcxx/test/std/contracts/violation_handler.pass.cpp : *
- libcxx/test/std/header_inclusions.gen.py : *
- libcxx/utils/libcxx/test/features/misc.py : *
- libcxx/utils/libcxx/test/params.py : *
