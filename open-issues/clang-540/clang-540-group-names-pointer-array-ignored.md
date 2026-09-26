# CLANG-540: `group_names` held as a pointer array or a `std::array` is silently ignored

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-a-1)
**Affects:** `-fcontracts-p3400`; a label whose `group_names` is
`const char* const[]` or `std::array<const char*, N>` (both satisfy
`labels::identification_label`)
**Workaround:** spell `group_names` as a `char[N][M]` array
**GCC:** has the same defect

## Symptom

[`group-names-pointer-array.cpp`](group-names-pointer-array.cpp), with
`-fcontract-evaluation-semantic=enforce
-fcontract-group-evaluation-semantic=safety:observe`: both labels pass the
`static_assert (labels::identification_label<...>)`, yet both runs abort --
group `safety` is never seen, so the default `enforce` applies.  The control,
`static constexpr char group_names[1][7] = { "safety" }`, prints `1`.

## Cause

`decodeGroupNameArray` / `extractStringFromAPValue`
(`clang/lib/Sema/SemaContract.cpp`) walk the `APValue` of `group_names` and
understand only a `char[N][M]` array.  An element that is an lvalue pointing
at a string literal, and the `std::array` struct wrapping the array, decode to
nothing.  The concept is written in terms of `group_names[i]` converting to
`const char*`; evaluating that expression per index (or following an
lvalue-to-string-literal element and unwrapping a single-field struct) would
cover every shape the concept admits.

## Watch test

`clang/test/Contracts/OpenBugs/group-names-pointer-array.cpp` (XFAIL),
mirrored in the GCC fork.
