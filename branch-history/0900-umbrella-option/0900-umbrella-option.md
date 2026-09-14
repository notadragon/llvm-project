---
id: 0900-umbrella-option
subject: '[clang][contracts] add the -fcontracts-p3850 umbrella option'
depends: []
regenerates: []
fixes: []
---

## Rationale
`-fcontracts-p3850`, and nothing else.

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

It sits at 0900 rather than inside the base facility because
`-fcontracts` -- the standard feature's own flag -- belongs to
`1140-p2900-base-driver`, and the two are different things: one enables
C++26 contracts, the other enables our extensions to them.

## Compile gap
`LangOpts<"ContractsP3850">` names a language option that does not exist
yet.  Every `LANGOPT` line is claimed by `1000-p2900-base-basic`, one
commit later, so standing alone this needs

    LANGOPT(ContractsP3850, 1, 0, NotCompatible, "P3850 contract extensions")

added to `LangOptions.def`, which `1000-p2900-base-basic` then provides for
real alongside the other sixteen.

**Behaviour trap:** with that stub in place the flag compiles, parses and
sets its option, and does nothing whatsoever.  Nothing reads
`ContractsP3850` until the driver block in `6900-cross-paper-options`
lands, so between here and there `-fcontracts-p3850` is accepted in silence
and implies none of the nine papers its own help text names.

## Contents
- clang/include/clang/Options/Options.td : @p3850
