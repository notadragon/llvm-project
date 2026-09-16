---
id: 1190-base-open-bug-watch
subject: '[clang][contracts] watch tests for the bugs still open here'
depends: [1180-p2900-base-tests]
regenerates: []
fixes: []
---

## Rationale
Watch tests for defects that are still open on this branch, kept together so
that dropping them is one decision rather than six.

Each is an `XFAIL` pinning behaviour we know to be wrong: it fails today,
and the day it starts passing the suite says so.  They are deliberately not
filed against the features they touch, because they do not describe those
features -- they describe what is broken.  `open-issues/` carries the
writeups.

They come after `1180-p2900-base-tests` because several exercise the base
facility end to end and need the same harness.

**One watch test is deliberately not here.**
`OpenBugs/contract-before-virt-specifier.cpp` needs `-fcontracts-p3097` --
its subject is `override` written after a contract, which needs a virtual
function, and a contract on one is diagnosed without that flag.  A `depends`
edge must point backwards, so this commit cannot reach forward to P3097; the
test travels with `3000-p3097` instead.  The "drop them in one decision"
property costs that one file.

## Compile gap
None.  Every one is a test file; nothing in the compiler depends on them.

## Contents
- clang/test/Contracts/OpenBugs/address-before-ctor-member.cpp : *
- clang/test/Contracts/OpenBugs/address-before-ctor-vbase.cpp : *
- clang/test/Contracts/OpenBugs/contract-on-function-typedef.cpp : *
- clang/test/Contracts/OpenBugs/deferred-friend-contract-mismatch.cpp : *
- clang/test/Contracts/OpenBugs/retval-throwing-cleanup.cpp : *
- clang/test/Contracts/OpenBugs/this-in-out-of-line-member-contract.cpp : *
- clang/test/Contracts/OpenBugs/this-in-xobj-noexcept-specifier.cpp : *
- clang/test/Contracts/OpenBugs/this-in-xobj-trailing-return-type.cpp : *
