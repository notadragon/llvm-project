# CLANG-639: a friend redeclaring another class's member is not checked against the member's contracts

**Status:** Open, this branch.
**Kind:** defect.
**Affects:** measured 2026-10-06 on the branch install (`e7fb317a03cb`).
**Watch test:** `clang/test/Contracts/OpenBugs/qualified-friend-member-contract-mismatch.cpp`.

## What is wrong

    struct Inner { void fn(int n) pre(n > 0); void fn5(int n); };
    struct Outer {
      friend void Inner::fn(int n) pre(n < 0);   // accepted
      friend void Inner::fn5(int n) pre(n > 0);  // accepted
    };

A friend declaration whose declarator-id names a member of another class
redeclares that member, so its contract specifiers, when present, must
match the member's ([dcl.contract.func]).  Clang accepts a different
condition and an added contract, also for a nested class befriended by its
enclosing class; the same mismatch on an out-of-class definition is
diagnosed.  Possibly the friend path CLANG-12 (deferred) also misses.  Task
CLANG-120 asked for a pin of exactly this; the watch test is it for the
mismatch half.

## Elsewhere

GCC diagnoses all of them
(`g++.dg/contracts/cpp26/qualified-friend-member-contract-mismatch.C`);
EDG too (`sema/friend_member_redeclaration`).
