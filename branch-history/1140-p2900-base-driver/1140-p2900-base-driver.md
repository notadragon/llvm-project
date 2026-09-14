---
id: 1140-p2900-base-driver
subject: '[clang][contracts] driver and frontend plumbing for -fcontracts'
depends: []
regenerates: []
fixes: []
coauthors: ['Eric Fiselier <eric@efcs.ca>']
---

## Rationale
`-fcontracts` and the three behaviour switches beside it, plus the one
function that decides whether a compilation wants contracts at all.

`tools::wantsCxxContracts` is the part worth reading.  It answers the
question three ways, in order: an explicit `-fno-contracts` wins outright;
`-fcontracts` turns them on; otherwise the language standard decides, and
failing that any per-paper sub-flag implies them.

**The standard list is a hazard and its comment says so.**  Every standard
at or above C++26 has to appear in it, in both its year spelling and its
provisional one, and the next one has to be added when it appears.
Omitting `c++2d` is how contracts silently stopped being enabled there
while GCC still enabled them -- the same contract was a syntax error on one
compiler and not the other.  GCC had the mirror image of the same bug in
`g++spec.cc`, where an identical list decides whether to link the runtime.
Deriving this from the standard's own value rather than matching strings is
the obvious improvement and is deliberately not attempted here.

`-fcontracts-p4299` is excluded from the implying set on purpose: it is the
C front end's flag, and implying the C++ feature from it would be wrong.

The other three options are behaviour switches for the base facility rather
than features -- `-fcontract-exceptions`, `-fcontract-constification` and
`-fcontract-lambda-capture-restrictions`, all defaulting on.  They exist to
turn off a rule while measuring its cost, and each has a `-fno-` spelling
that reaches `-cc1`.

The `HaveCxx26` local extracted in `Clang.cpp` is used only inside
`HaveCxx20`'s own expression, where every value it tests is already listed;
the extraction is behaviour-neutral and the variable earns nothing.  It is
a leftover, noted so a reviewer does not go looking for the use.

## Compile gap
Needs `1000-p2900-base-basic` for `LangOpts<"Contracts">` and the three
behaviour LangOpts; it precedes this commit.

**`wantsCxxContracts` names all ten per-paper options**, and every one of
them is introduced by its own paper's commit, all of which come later --
`-fcontracts-p3097` at `3000-p3097` through `-fcontracts-p4301` at
`5200-p4301`, plus `-fcontracts-p3850` from `0900-umbrella-option`, which
does precede it.  Standing alone this needs each missing `OPT_fcontracts_pNNNN`
declared in `Options.td`; each paper's commit then replaces its stub with
the real option definition and its `LangOpts<>` binding.

The alternative -- deferring `wantsCxxContracts` to the end with the rest
of the driver reconciliation in `6900-cross-paper-options` -- was not taken
because `-fcontracts` itself would then not work until the last commit in
the series.

**Behaviour trap:** with those options stubbed, the implication chain
compiles and answers `false` for every paper flag that has not landed.  So
between here and each paper's commit, `-fcontracts-pNNNN` does not imply
`-fcontracts`, and a test relying on that implication silently compiles
without contracts rather than failing.

## Contents
- clang/include/clang/Driver/CommonArgs.h : *
- clang/include/clang/Options/Options.td : @contracts, @exceptions, @constification, @restrictions
- clang/lib/Driver/ToolChains/Clang.cpp : #0, #1
- clang/lib/Driver/ToolChains/CommonArgs.cpp : *
- clang/test/Contracts/contracts-inactive.cpp : *
- clang/test/Contracts/contracts-std-versions.cpp : *
- clang/test/Contracts/ftm-value.cpp : *
- clang/test/Contracts/p3850-implies.cpp : *
- clang/test/Contracts/virtual-contracts-require-p3097.cpp : *
