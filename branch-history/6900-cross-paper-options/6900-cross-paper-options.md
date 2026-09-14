---
id: 6900-cross-paper-options
subject: '[clang][contracts] option-registry residue'
depends: []
regenerates: []
fixes: []
---

## Rationale
The option-registry residue that genuinely cannot be divided by paper.

Almost all of Clang's registry files split cleanly -- `Options.td` gives one
segment per option, `TokenKinds.def` and `IdentifierTable.cpp` cut per
feature, and `InitPreprocessor.cpp` cuts nine ways, one per feature-test
macro.  `Driver/ToolChains/Clang.cpp` does not.  Its contracts block decides
whether contracts are enabled at all -- from the language standard, from
`-fcontracts`, from the umbrella, and from any per-paper sub-flag -- and
then forwards the resolved set to `-cc1`.  The papers are not separable
there because reconciling them against each other IS what the block does.

This is the same shape as GCC's `6900`, arrived at for a different reason:
GCC's residue survived because `.opt`'s format resisted cutting, Clang's
because the logic is genuinely cross-cutting.

## Compile gap
Every per-paper flag this block forwards is introduced by that paper's own
commit, so ordering it last means it needs no stubs.  Ordering it earlier
would need each flag stubbed in turn, which is why it is last.

## Contents
- clang/lib/Driver/ToolChains/Clang.cpp : #2
