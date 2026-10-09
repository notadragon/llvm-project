// RUN: rm -rf %t
// RUN: split-file %s %t
// RUN: %clangxx -std=c++26 %libcxx_flags -Wno-unused-command-line-argument -I%S/../../../../libcxx/modules --precompile %t/probe.cppm -o %t/probe.pcm
// RUN: %clangxx -std=c++26 %libcxx_flags -Wno-unused-command-line-argument -fmodule-file=probe=%t/probe.pcm -fsyntax-only -Xclang -verify %t/use.cpp
// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3850 %libcxx_flags -Wno-unused-command-line-argument -I%S/../../../../libcxx/modules --precompile %t/probe.cppm -o %t/probe-p3850.pcm
// RUN: %clangxx -std=c++26 -fcontracts -fcontracts-p3850 %libcxx_flags -Wno-unused-command-line-argument -fmodule-file=probe=%t/probe-p3850.pcm -fsyntax-only -Xclang -verify %t/use.cpp
// XFAIL: *

// OPEN BUG (CLANG-667 in this fork's open-issues/): the std module's
// contracts partition (libcxx/modules/std/contracts.inc) does not export
// what <contracts> declares.  The header declares std::contracts::labels for
// C++20 and later, whether or not the compiler implements P3400 labels; the
// partition exports it only under __cpp_lib_contracts_labels.  And it never
// exports the concept std::contracts::labels::assertion_control_object.
// Found by libc++'s module_std.gen.py (CLANG-657).

//--- probe.cppm
module;
#include <contracts>
export module probe;
#include "std/contracts.inc"

//--- use.cpp
// expected-no-diagnostics
import probe;
namespace L = std::contracts::labels;
constexpr L::empty_label_t e = L::empty_label;
static_assert(L::assertion_control_object<L::empty_label_t>);
static_assert(L::assertion_control_object<L::review_t>);
static_assert(!L::assertion_control_object<int>);

// REQUIRES: contracts-libcxx
