// RUN: %clang_cl --target=x86_64-pc-windows-msvc /std:c++latest /Zs -Xclang -verify -- %s
// XFAIL: *
// expected-no-diagnostics

// OPEN BUG (CLANG-524 in this fork's open-issues/): clang-cl /std:c++latest
// selects -std=c++2d but does not enable contracts, so a precondition is a
// syntax error ("expected function body after function declarator").
// tools::wantsCxxContracts compares the OPT_std_EQ value against a
// hand-written list of spellings and never looks at /std:.  The C-input
// shape is c-fcontracts-no-warning.c.
//
// No GCC mirror: GCC has no cl-compatible driver.

int f(int x) pre(x > 0) { return x; }
