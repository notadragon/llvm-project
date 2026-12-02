---
id: 0180-prefix-map-precedence
subject: '[clang][test] Pin how -ffile-prefix-map and -fmacro-prefix-map combine for __FILE__'
depends: []
regenerates: []
fixes: []
---

## Rationale
A test of upstream behaviour, no code change.  `-ffile-prefix-map=` and
`-fmacro-prefix-map=` go into one map keyed by the old prefix and tried
greatest key first, so for an equal old prefix the first option given
wins, whichever kind it is; the old prefix is compared with the name as
written, and only the result has its `./` components removed; there is no
`-fcanon-prefix-map`.  GCC's rules differ on each point (it tries every
`-ffile-prefix-map=` first, the last of one kind wins, and it has
`-fcanon-prefix-map`), so the test pins Clang's to make any change to them
deliberate.

## Compile gap
None: builds on upstream alone and passes there.  Its comment cites this
fork's CLANG-896 and DECISIONS E188, which a posted version drops.

## Contents
- clang/test/Preprocessor/prefix-map-precedence.c : *
