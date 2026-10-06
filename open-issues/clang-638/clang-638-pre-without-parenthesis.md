# CLANG-638: `pre` not followed by `(` asserts after the parse error

**Status:** Open, this branch.
**Kind:** defect.
**Affects:** measured 2026-10-06 on the branch install (`e7fb317a03cb`).
**Watch test:** `clang/test/Contracts/OpenBugs/pre-without-parenthesis.cpp`.

## What is wrong

    void f(int x) pre x > 0;

    error: expected '(' after 'pre'
    error: expected function body after function declarator
    Assertion `LateParsedContracts.empty() && "Late-parsed contracts
    unhandled"' failed.  (Declarator::clear, DeclSpec.h)

Any token other than `(` or `[` after `pre`/`post` at namespace scope does
it: the error path leaves the late-parsed contract tokens in the declarator.
The member-function form recovers but reports "expected '('" twice.

## Elsewhere

GCC reports the syntax error and recovers
(`g++.dg/contracts/cpp26/pre-without-parenthesis.C`).  Found by the M0-M4
audit of the EDG tests (`parse/`), 2026-10-06.
