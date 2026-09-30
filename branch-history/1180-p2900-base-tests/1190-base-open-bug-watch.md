---
id: 1190-base-open-bug-watch
subject: '[clang][contracts][P2900] watch tests for the bugs still open here'
depends: [1180-p2900-base-tests]
regenerates: []
fixes: []
---

## Rationale
Watch tests for defects that are still open -- on this branch, or on the GCC
fork this one is mirrored against -- kept together so that dropping them is
one decision rather than seven.

Most are an `XFAIL` pinning behaviour we know to be wrong: the test fails
today, and the day it starts passing the suite says so.  They are
deliberately not filed against the features they touch, because they do not
describe those features -- they describe what is broken.  `open-issues/`
carries the writeups.

They come after `1180-p2900-base-tests` because several exercise the base
facility end to end and need the same harness.


## Compile gap
None.  Every one is a test file; nothing in the compiler depends on them.

## Contents
- clang/test/Contracts/OpenBugs/address-before-ctor-member.cpp : *
- clang/test/Contracts/OpenBugs/deferred-friend-contract-mismatch.cpp : *
- clang/test/Contracts/OpenBugs/retval-throwing-cleanup.cpp : *
- clang/test/Contracts/OpenBugs/this-in-xobj-noexcept-specifier.cpp : *
- clang/test/Contracts/OpenBugs/this-in-xobj-trailing-return-type.cpp : *
- clang/test/Contracts/OpenBugs/constexpr-delete-nonvirtual-dtor.cpp : *
- clang/test/Contracts/OpenBugs/constexpr-double-destroy.cpp : *
- clang/test/Contracts/OpenBugs/typedef-requires-clause.cpp : *
- clang/test/Contracts/OpenBugs/precondition-const-local-init.cpp : *
- clang/test/Contracts/OpenBugs/constexpr-contract-every-problem.cpp : *
- clang/test/Contracts/OpenBugs/constexpr-contract-observe-not-constant-init.cpp : *
- clang/test/Contracts/OpenBugs/constexpr-contract-array-bound.cpp : *
- clang/test/Contracts/OpenBugs/constexpr-contract-observe-warning-once.cpp : *
