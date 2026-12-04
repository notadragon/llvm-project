---
id: 2900-umbrella-option
subject: '[clang][contracts][P3850] add the -fcontracts-p3850 umbrella option'
depends: []
regenerates: []
fixes: []
---

## Rationale
`-fcontracts-p3850`, and its implication of `-fcontracts-p4451`.

The umbrella turns on every extension this fork implements at once.  It is
the flag a user of the fork actually types, and it is separated out for two
reasons that pull in the same direction: it is the one option that is not
upstreamable under any circumstances -- no paper proposes it -- and a
reviewer taking only some of this series needs it to be a single commit
they can drop.

**The per-paper `-fcontracts-pNNNN` options are deliberately NOT here.**
Each rides with the commit that implements its paper, so that taking a
paper takes its flag.  The consequence is that this commit's help text
promises implications that nothing yet performs: the reconciliation of the
umbrella against the ten sub-flags lives in the driver, and that block is
`6900-cross-paper-options`, last in the series because it is the one place
where every paper's flag is named at once.

**It sits immediately before the first paper, and not earlier.**  It is not
inside the base facility: `-fcontracts` -- the standard feature's own flag
-- belongs to `1010-p2900-base-driver`, and the two are different things.
One enables C++26 contracts; this one enables our extensions to them, so it
belongs after the facility it extends rather than in front of it.

It is not later either, and that is GCC's constraint rather than Clang's.
On GCC each per-paper option carries
`LangEnabledBy(C++ ObjC++,fcontracts-p3850)` on its own `c.opt` line, so
the umbrella has to be declared before the first paper or nine commits each
stub it.  Clang has no such coupling -- its per-paper options never name
the umbrella -- but the band number is a shared contract between the two
mappings, so it matches.

**P4451 is the exception.**  `1500-p4451` precedes this commit, so the
umbrella's implication of `-fcontracts-p4451` is here, in
`CompilerInvocation.cpp`: `ParseLangArgs` turns it on unless it is given
in either form, even with `-fno-contracts-p3400`, and `GenerateLangArgs`
records an explicit `-fno-contracts-p4451` for the round trip.

## Compile gap
None.  `ContractsP3850` is declared here (`LangOptions.def`), and nothing
here is forward-referenced.

**Drops `1600-p3097`'s scaffold `no-umbrella-option`:** with the option
declared, P3097's C++29 rule in `GenerateLangArgs` takes back its
`!Opts.ContractsP3850` operand, so an explicit `-fno-contracts-p3097` is
recorded once when `-fcontracts-p3850` is on too.

**Behaviour trap:** the flag compiles, parses and sets its option, and does
nothing whatsoever.  Nothing reads `ContractsP3850` until the driver block
in `6900-cross-paper-options` lands, so between here and there
`-fcontracts-p3850` is accepted in silence and implies none of the nine
papers its own help text names.

## Contents
- clang/include/clang/Options/Options.td : @p3850
- clang/lib/Frontend/CompilerInvocation.cpp : #11:1, #14:1
- clang/test/Contracts/p3850-implies.cpp : *
- clang/test/Contracts/contracts-ftm-below-cxx26.cpp : *
- clang/include/clang/Basic/LangOptions.def : /^LANGOPT\(ContractsP3850    , 1, 0, NotCompatible, "all P3850 contract extensions for C\+\+29"\)$/
- clang/include/clang/Driver/CommonArgs.h : /^\/\/\/ P3850: whether the per\-paper contracts flag \\p Pos, whose negation is$/
- clang/lib/Driver/ToolChains/CommonArgs.cpp : /^          \/\/ P3850, the umbrella$/, /^bool tools::hasContractsPaperFlag\(const ArgList &Args, OptSpecifier Pos,$/
- clang/test/Contracts/p3097-cxx29.cpp : #0:1
