---
id: 4990-library-open-bug-watch
subject: '[clang][contracts][P3400] watch tests for the open <contracts> library bugs'
depends: [4200-p3400-core, 4800-p4298, 4900-p4405]
regenerates: []
fixes: []
---

## Rationale
Watch tests for places where libc++'s `<contracts>` and the P3400 facet
reader still differ from the P3400 library wording.  Each is a whole-file
`XFAIL` in `OpenBugs/`, written to the wording, so it starts passing (and
the suite says so) when the library is fixed.  `open-issues/` carries the
writeups.

`is-continuing-assume.cpp` (CLANG-825) asserts the classification
`std::contracts::is_continuing` gives each evaluation semantic: true for
`ignore`, `observe`, `noexcept_observe`, `prove` and `diagnose`, false for
the terminating ones and for `assume`, after whose violation continuing is
undefined behaviour.  The library negates `is_terminating`, which makes it
true for `assume`.

`identification-label-string-view-range.cpp`,
`identification-label-string-view-groups.cpp` and
`identification-label-pointer-array-combine.cpp` (CLANG-826) use labels
whose `group_names` is a range of `std::string_view`, which P3400 makes an
identification label, and combine labels whose `group_names` is an array of
pointers to strings, whose combined `group_names` P3400 makes the union of
the constituents'.  One file per failing behaviour: the concept, the groups
Sema reads, and the merge.

`evaluation-semantic-set-erase.cpp` (CLANG-827) calls
`evaluation_semantic_set::erase`, P3400's name for the modifier libc++
still calls `remove`.

`semantic-computation-label-explicit-conversion.cpp` and
`semantic-computation-label-int-result.cpp` (CLANG-828) use labels whose
`compute_semantic` result converts to `evaluation_semantic` only
explicitly (`int`, or a class with an `explicit` conversion function),
which P3400 does not make semantic-computation labels: one file for the
concept, one for Sema, which applies an `int` result to the contract.

## Compile gap
None.  A pure test addition.  `is-continuing-assume.cpp` names the P4298 and
P4405 enumerators, so the entry follows both.

## Contents
- clang/test/Contracts/OpenBugs/evaluation-semantic-set-erase.cpp : *
- clang/test/Contracts/OpenBugs/identification-label-pointer-array-combine.cpp : *
- clang/test/Contracts/OpenBugs/identification-label-string-view-groups.cpp : *
- clang/test/Contracts/OpenBugs/identification-label-string-view-range.cpp : *
- clang/test/Contracts/OpenBugs/is-continuing-assume.cpp : *
- clang/test/Contracts/OpenBugs/semantic-computation-label-explicit-conversion.cpp : *
- clang/test/Contracts/OpenBugs/semantic-computation-label-int-result.cpp : *
