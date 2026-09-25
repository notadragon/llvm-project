// CLANG-60: malformed P3595 location line ranges are silently coerced.
// clang++ -std=c++26 -fcontracts -stdlib=libc++ -fsyntax-only \
//   -fcontract-configuration-file=malformed-location-range.json malformed-location-range.cpp
// Expected: one "malformed line range" error per entry, entries skipped.
// Actual: no diagnostic, exit 0.
int f(int x) { return x; }
