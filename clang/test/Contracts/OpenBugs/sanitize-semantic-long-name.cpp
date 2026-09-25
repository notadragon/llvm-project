// RUN: not %clang --target=x86_64-linux-gnu -c -fcontracts -fcontracts-p3100 \
// RUN:   -fsanitize=address -fsanitize-semantic=address:xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxABCDEFGHIJ \
// RUN:   %s -### 2>&1 | FileCheck %s

// Mirror of an open GCC bug (GCC-79 in that fork): GCC copies the semantic
// name of a -fsanitize-semantic= entry into a 64-byte buffer, so an unknown
// name longer than 63 characters is reported truncated.  Clang quotes the
// whole 70-character name, and this pins that.
//
// Mirror: gcc/testsuite/g++.dg/contracts/cpp26/open-bug-sanitize-semantic-long-name.C

// CHECK: unknown contract evaluation semantic '{{x+}}ABCDEFGHIJ'

int main() { return 0; }
