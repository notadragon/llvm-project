# CLANG-17: A contract specifier in a typedef declaration is accepted and silently dropped

**Kind:** defect
**Status:** Open
**Affects:** `-fcontracts`, C++26 and later; a function-contract-specifier-seq
written inside a `typedef` declaration
**Workaround:** none needed -- the construct is meaningless; the cost is that
a user who writes one is not told.

## Symptom

Accepted with no diagnostic, and the contract has no effect on any function
later declared through the typedef-name:

```cpp
typedef int FTypedef(int) pre(true);            // accepted; ill-formed
typedef int FTypedefPost(int) post(r : r > 0);  // accepted; ill-formed
```

A function-contract-specifier-seq is part of a function declarator
([dcl.contract.func]).  A typedef declaration declares a typedef-name, not a
function, so there is nothing for the contract to belong to and no call is
ever checked against it.

This is the worst failure mode a contract facility has: the user writes a
precondition, is told nothing, and gets no check.  A rejected program is
fixed in seconds; a silently dropped precondition is indistinguishable from a
working one until it matters.

## The restriction exists and is simply not reached

USING the typedef-name as a declarator and writing the contract there IS
diagnosed, and correctly:

```cpp
typedef int FTypedef(int);
FTypedef g pre(true);   // error: 'pre' can only appear on a function declaration
```

The alias-declaration spelling is also rejected, though only as a generic
parse failure -- "expected ';' after alias declaration" -- so the three
spellings of nearly the same mistake behave three different ways.

## Trigger

Pinned by `clang/test/Contracts/OpenBugs/contract-on-function-typedef.cpp`,
which is XFAILed on the two silent rows and deliberately keeps the
alias-declaration row un-xfailed beside them, so that a fix for the silent
rows cannot quietly change the one that already works.

`clang/test/Contracts/contract-declarator-positions.cpp` is the passing
counterpart covering the spellings we already get right.

## GCC has it too, and there it is upstream's

Stock g++ 16.1.0 and 16.2.0 accept the same shapes, measured 2026-09-16, so
on that side it is an upstream defect rather than a fork one: tracked as
**GCC-45** in `gnu_gcc`'s `bug-reports/`, with the mirror watch test
`gcc/testsuite/g++.dg/contracts/cpp26/open-bug-contract-on-function-typedef.C`.
That GCC test xfails one row more than the Clang one -- GCC also accepts a
contract on a function-typed PARAMETER (GCC-46), where Clang rejects it.

Here it is OURS: contracts do not exist in upstream Clang, so there is
nothing to file.

## Why it is open

Found 2026-09-16 while porting our grammar tests onto Chuanqi Xu's
independent Clang contracts implementation, which rejects every shape above.
Nothing in our suite covered a contract in a typedef declaration, because it
had not occurred to anyone to write one.

Tracked rather than fixed at the user's direction the same day.
