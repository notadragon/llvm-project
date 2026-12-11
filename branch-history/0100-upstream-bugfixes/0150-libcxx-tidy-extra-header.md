---
id: 0150-libcxx-tidy-extra-header
subject: '[libc++] Do not register an empty extra-header regex in header_exportable_declarations'
depends: []
regenerates: []
fixes: [clang-666]
---

## Rationale
libc++'s clang-tidy plugin registered `isExpansionInFileMatching` with an
empty regex for a module partition given no `ExtraHeader` (a header has a
never-matching default; a partition has none).  An empty regex is an
error, which a clang-tidy built with assertions turns into an assertion
failure, so the generated std-module test (`module_std.gen.py`) aborted on
its first partition.  The extra-header matcher is now registered only when
the option is given.

## Compile gap
None: builds on upstream alone.  No test of its own: the existing
`module_std.gen.py` test exercises it with an assertions-enabled clang-tidy.

## Contents
- libcxx/test/tools/clang_tidy_checks/header_exportable_declarations.cpp : *
