---
id: 1010-p2900-base-driver
subject: '[clang][contracts][P2900] driver and frontend plumbing for -fcontracts'
depends: []
regenerates: []
fixes: []
coauthors: ['Eric Fiselier <eric@efcs.ca>']
---

## Rationale
`-fcontracts` / `-fno-contracts`, and the one function that decides whether
a C++ compilation wants contracts at all, with the driver forwarding its
answer to `-cc1`.

`tools::wantsCxxContracts` is the part worth reading.  It answers the
question in order: an explicit, final `-fno-contracts` wins outright;
`-fcontracts` turns them on; otherwise the language standard decides --
C++26 and every later standard, asked of the standard itself
(`LangStandard::isCPlusPlus26`) rather than matched against a list of
spellings, so that a new standard or another spelling of one needs no change
here (a hand-kept list once omitted `c++2d`, and the same contract was a
syntax error on Clang and not on GCC).  clang-cl's `/std:c++latest` and
`/std:c++26preview` count as C++26.  Last, an option for an extension of
C++ contracts implies them: the table is empty here, and each later paper's
commit adds its own line.

`ConstructJob` forwards the answer for a C++ input: `-fcontracts` when it is
yes, `-fno-contracts` when the user asked for that explicitly.  Nothing in
`-cc1` keys contracts off the language standard; the driver is the gate
(`contracts-std-versions.cpp`).

## Compile gap
Needs `1000-p2900-base-basic` for `LangOpts<"Contracts">`; it precedes this
commit.  Nothing is stubbed: the per-paper implication table starts empty
and each paper's commit adds its line, and the rest of `ConstructJob`'s
contracts block -- the option rule, the configuration and the per-paper
flags -- is `6900-cross-paper-options`'s, cut after the base forwarding
(`splits.md`).  `needsContractsRuntime` and `linksCxxOrUnknownInput`, the
link of the contracts runtime, are `2200-libcontracts`'s, with the toolchains
that call them.

**Behaviour trap:** until the parser and Sema land, `-fcontracts` turns on
only the keywords and the feature-test macro.

## Contents
- clang/include/clang/Options/Options.td : @contracts
- clang/lib/Driver/ToolChains/CommonArgs.cpp : /^#include "clang\/Basic\/LangStandard\.h"$/, /^bool tools::wantsCxxContracts\(const ArgList &Args\) \{$/, /^  for \(const auto &\[Pos, Neg\] : SubFlags\)$/
- clang/lib/Driver/ToolChains/Clang.cpp : @ConstructJob:0
- clang/test/Contracts/contracts-inactive.cpp : *
- clang/test/Contracts/contracts-std-versions.cpp : *
- clang/test/Contracts/ftm-base.cpp : *
- clang/test/Contracts/clang-cl-std-latest.cpp : *
- clang/test/Contracts/fno-contracts-driver-link.cpp : *
- clang/include/clang/Driver/CommonArgs.h : /^\/\/\/ Returns true if the C\+\+ contracts feature \(\-fcontracts\) is effectively$/
