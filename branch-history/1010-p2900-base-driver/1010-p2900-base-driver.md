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
`-fcontracts` turns them on; last, an option for an extension of C++
contracts implies them: the table is empty here, and each later paper's
commit adds its own line.  The language standard does not enable contracts
yet: until code can be generated for every semantic, a program has to ask
for them with `-fcontracts`, and `1170-p2900-base-codegen-handler` adds the
C++26 implication (DECISIONS.md E259 (a)).

`ConstructJob` forwards the answer for a C++ input: `-fcontracts` when it is
yes, `-fno-contracts` when the user asked for that explicitly.  Nothing in
`-cc1` keys contracts off the language standard; the driver is the gate.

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
only the keywords.  `__cpp_contracts` is not predefined until
`1170-p2900-base-codegen-handler` either (E270 (a)).

## Contents
- clang/include/clang/Options/Options.td : @contracts
- clang/lib/Driver/ToolChains/CommonArgs.cpp : /^bool tools::wantsCxxContracts\(const ArgList &Args\) \{$/, /^  \/\/ An option for an extension of C\+\+ contracts implies \-fcontracts, unless$/, /^  for \(const auto &\[Pos, Neg\] : SubFlags\)$/
- clang/lib/Driver/ToolChains/Clang.cpp : @ConstructJob:0
- clang/test/Contracts/contracts-inactive.cpp : *
- clang/test/Contracts/fno-contracts-driver-link.cpp : *
- clang/include/clang/Driver/CommonArgs.h : /^\/\/\/ Returns true if the C\+\+ contracts feature \(\-fcontracts\) is effectively$/
