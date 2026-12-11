//===- ContractOptions.cpp - C++ Contract Options -------------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
//  This file defines the classes from ContractOptions.h
//
//===----------------------------------------------------------------------===//

#include "clang/Basic/ContractOptions.h"

using namespace clang;

unsigned clang::gatedContractSemanticsMask(const LangOptions &LangOpts) {
  unsigned Mask = AllContractSemanticsMask;
  return Mask;
}

