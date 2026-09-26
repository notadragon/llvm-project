# CLANG-486: A P3595 enforced violation unwinds to the first site's landing pad

**Kind:** defect (wrong code)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-a-3)
**Affects:** P3595 dynamic selection with exceptions on; a function with two or
more dynamically selected contracts of the same kind that reach the enforced
path (a selector value with no arm), where the first one is emitted inside an
EH scope (a `try`, or a scope with a cleanup) that the later ones are not, and
the violation handler throws
**Workaround:** none short of a non-throwing handler
**GCC:** correct (each site unwinds from where it is)

## Symptom

[`dyn-enforced-shared-block-eh.cpp`](dyn-enforced-shared-block-eh.cpp) with
[`dyn-enforced-shared-block-eh.json`](dyn-enforced-shared-block-eh.json): the
selector returns 9, so every `contract_assert` is an enforced violation, and
the handler throws.  The first site is inside `try { D d; ... } catch (int)`,
the second is outside it.

```
GCC:   inner=1 dtor=1 outer=1
Clang: looping: inner=3 dtor=3        (rc 2; the handler stops the loop)
```

The second site's exception is caught by the inner `catch`, and `~D` runs for
a `D` that was never constructed; control then falls back to the second site
and loops.

## Cause

`SharedEnforceBlock::Create` (`clang/lib/CodeGen/CGContracts.cpp`) emits the
entry-point call lazily, in the EH scope of the first contract that asks for
the block, so the call becomes an `invoke` to that scope's landing pad.
`CodeGenFunction::EmitContractStmtAsFullStmt` then branches the enforced arm
of every later dynamically selected contract of that kind into the same block.
Ordinary enforced checks use the shared block only under `-fno-exceptions`,
where this cannot happen.

Fix direction: on the dynamic enforced path with exceptions on, emit the
enforce call inline (as the Inline style does), or build the shared block
outside every EH scope and use it only when exceptions are off.

## Watch test

`clang/test/Contracts/OpenBugs/dyn-enforced-shared-block-eh.cpp` (XFAIL),
mirrored in the GCC fork by the expected pass
`g++.dg/contracts/cpp26/open-bug-dyn-enforced-shared-block-eh.C`.
