//===- unittest/Format/FormatTestContractsExtensions.cpp ------------------===//
//
// Part of the LLVM Project, under the Apache License v2.0 with LLVM Exceptions.
// See https://llvm.org/LICENSE.txt for license information.
// SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
//
//===----------------------------------------------------------------------===//
//
// clang-format support for this fork's contract extensions: P3400/P4451
// labels, P3098 captures, P4283 requires-clauses, P3099 messages, P4299 C
// spellings, P3400 contract_control.
//
//===----------------------------------------------------------------------===//

#include "FormatTestBase.h"

#define DEBUG_TYPE "format-test-contracts-extensions"

namespace clang {
namespace format {
namespace test {
namespace {

class FormatTestContractsExtensions : public FormatTestBase {};

TEST_F(FormatTestContractsExtensions, Labels) {
  verifyFormat(
      "int k(int x) pre<audit>(x > 0) post<observe, label2>(r: r > 0);");
  verifyFormat("void g() { contract_assert<enforce>(1 + 1 == 2); }");
  verifyFormat("int f(int a, int b) pre<(a > b ? l1 : l2)>(a != b);");
  verifyFormat("int f(int x) pre<L{}>(x) pre<make_label()>(x);");
  verifyFormat("int f(int x) pre<ns::enforced>(x > 0);");

  auto Style = getLLVMStyle();
  Style.SpaceBeforeParens = FormatStyle::SBPO_Custom;
  Style.SpaceBeforeParensOptions.AfterContractKeywords = true;
  verifyFormat("int f(int x) pre<audit> (x > 0);", Style);

  // A template named like a keyword, in a trailing return type, is no label.
  auto S = getLLVMStyle();
  S.BreakBeforeContractSpecifiers = FormatStyle::BBCSS_Always;
  verifyFormat("auto f() -> const pre<int> &;", S);
  verifyFormat("auto f() -> std::vector<post<int>>;", S);
  verifyFormat("auto f() -> typename pre<T>::type;", S);

  // An unterminated label in a directive ends at the directive's end.
  verifyNoCrash("#define M pre<(\n");
  verifyNoCrash("#define M int f() pre<g(\n");
  verifyNoCrash("#define M int f() pre<a < b>(x)");
}

TEST_F(FormatTestContractsExtensions, LabelSequenceBreaking) {
  // The whole sequence is measured past a label's braces.
  verifyFormat(
      "int very_long_function_name_here(int argument_one, int argument_two)\n"
      "    pre<L{}>(argument_one > 0)\n"
      "    pre<L{}>(argument_two > 0);");
  verifyFormat("int a_function_name_that_is_much_longer_than_usual()\n"
               "    pre<L{}>(x > 0) /* c */\n"
               "    post<L{}>(r: r > 0);");
  verifyFormat("int f(int argument_one) pre<L{}>(argument_one > 0) "
               "post<L{}>(r: r > 0);");
}

TEST_F(FormatTestContractsExtensions, Captures) {
  verifyFormat("void cap(int *p) post [p] (r: *p == r);",
               "void cap(int *p) post[p](r : *p == r);");
  verifyFormat(
      "constexpr void add(const int x) post [old = v] (v == old) { v += x; }");
  verifyFormat(
      "int f(int i) post [g = Good(), b = Bad()] (true) { return i; }");
  verifyFormat("auto l = [](int *p) post [p] (r: r == *p) { return *p; };");

  // A subscript after a C-style cast is no capture list.
  verifyFormat("y = (int)post[i];");
  verifyFormat("sum += (double)pre[k] * 2;");
  verifyFormat("y = (int)post[i][j];");
  verifyFormat("void f() {\n"
               "  y = (int)post[i];\n"
               "  sum += (double)pre[k] * 2;\n"
               "}");
  // Nor, after a cast, are a label and a capture list before a '('.
  verifyFormat("y = (T)pre<int>(x);");
  verifyFormat("y = (F)post[i](x);");
}

TEST_F(FormatTestContractsExtensions, RequiresClauses) {
  verifyFormat(
      "template <class T> void g(T x) pre<named> requires C<T> (x > 0);");
  verifyFormat("template <class T> void g(T x) pre requires(true) (x > 0);");
  verifyFormat(
      "template <class T>\n"
      "void g(T x) pre<named> requires Anything<decltype(L{})> (x > 0) {}");
  // A requires-expression as the constraint ends at its '}'.
  verifyFormat(
      "template <class T> void g(T x) pre requires requires { x.f(); } (x);");
  verifyFormat(
      "template <class T> T g(T x) post requires requires { x.f(); } (r: r);");
}

TEST_F(FormatTestContractsExtensions, ExtensionsBreakAsAUnit) {
  verifyFormat(
      "template <class T>\n"
      "int very_long_function_name_here(T argument_one, T argument_two)\n"
      "    pre<audit> requires C<T> (argument_one > 0)\n"
      "    post<observe> [argument_two] (r: r > argument_two);");
  // The whole sequence is measured past a capture list's braces.
  verifyFormat("int a_function_name_that_is_longer_than_usual()\n"
               "    post [g = Good{}] (r) /* c */\n"
               "    post [g = Good{}] (r: r > 0);");
  // And past a parenthesized requires-clause's braces.
  verifyFormat("template <class T>\n"
               "int function_name_here()\n"
               "    pre requires(sizeof(T{}) > 1) (x > 0) /* c */\n"
               "    post(r: r > 0);");
  // And past a requires-expression's body.
  verifyFormat("template <class T>\n"
               "int function_name_here()\n"
               "    pre requires requires { x.f(); } (x > 0) /* c */\n"
               "    post(r: r > 0);");
}

// Regression coverage: these already format correctly without contract support.
TEST_F(FormatTestContractsExtensions, Messages) {
  verifyFormat("void f(int x) pre(x > 0, \"must be positive\") {}");
  verifyFormat("void g() { contract_assert(true, \"always true\"); }");
}

TEST_F(FormatTestContractsExtensions, CSpellings) {
  verifyFormat("int f(int x) _Pre(x > 0) _Post(r: r > 0);");
  verifyFormat("void g() { _ContractAssert(x > 0); }");
  auto Style = getLLVMStyle(FormatStyle::LK_C);
  verifyFormat("int f(int x) _Pre(x > 0) _Post(r: r > 0);", Style);
  verifyFormat(
      "int f(int x) _Post(r: __extension__(count() ?: 1) > 0) { return x; }",
      Style);
}

// Regression coverage: these already format correctly without contract support.
TEST_F(FormatTestContractsExtensions, ContractControl) {
  verifyFormat("using contract_control namespace my_labels;");
  verifyFormat("constexpr auto ns_label = contract_control(my_label);");
}

} // namespace
} // namespace test
} // namespace format
} // namespace clang
