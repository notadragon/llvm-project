// CLANG-575: "namespace": "" in a P3595 configuration entry must be an
// error (ruled in DECISIONS.md I10), in "match" and in "match"/"caller"
// alike.
//
// cfg='[{"match":{"namespace":""},"output":{"semantic":"ignore"}}]'
// C=~/repos/llvm_llvm-project-install
// $C/bin/clang++ -std=c++26 -stdlib=libc++ -fcontracts \
//   -fcontract-evaluation-semantic=observe -fcontract-configuration="$cfg" \
//   empty-namespace-match.cpp && ./a.out
//   -> accepted; reports nothing: "" is taken as no criterion, so the entry
//      matches (and ignores) every contract.
// '[{"match":{"caller":{"namespace":""}},"output":{"semantic":"ignore"}}]'
//   -> accepted silently too.
// Expected: an error for the entry.  GCC also accepts both, and matches ""
// against the global and anonymous namespaces (GCC-583 there).
namespace N { inline namespace v1 { int f (int x) pre (x > 0) { return x; } } }
namespace { int g (int x) pre (x > 0) { return x; } }
namespace N::M { int h (int x) pre (x > 0) { return x; } }
int main () { return N::f (-1) + g (-1) + N::M::h (-1) + 3; }
