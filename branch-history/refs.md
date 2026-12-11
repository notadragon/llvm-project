# Named refs on the generated branch

`branch_history.py generate` writes each item below as a local branch,
`refs/heads/<name>`, at the generated commit of the entry it names
(phase2-design.md 4.8).  Refs under `p2900-upstream/` that this file no
longer lists are deleted on the next generate.  They are never pushed.

The `p2900-upstream/` refs mark the P2900 upstream stack
(notadragon_wg21 `src/projects/p3850impl/p2900-upstream/README.md`).

## Upstream fixes

One ref per upstream fix, at its own commit.  The fixes are independent of
one another, but each ref's history also holds the fixes numbered before
it; post one by cherry-picking its commit onto upstream.

- p2900-upstream/fix-constexpr-vbase-lifetime : 0110-constexpr-vbase-lifetime
- p2900-upstream/fix-coroutine-param-restore : 0120-coroutine-param-restore
- p2900-upstream/fix-typedef-trailing-requires : 0130-typedef-trailing-requires
- p2900-upstream/fix-noexcept-array-filler : 0140-noexcept-array-filler
- p2900-upstream/fix-libcxx-tidy-extra-header : 0150-libcxx-tidy-extra-header
- p2900-upstream/fix-libcxx-std-module-chrono : 0160-libcxx-std-module-chrono
- p2900-upstream/fix-sanitizer-prefix-map : 0170-sanitizer-prefix-map
- p2900-upstream/fix-prefix-map-precedence : 0180-prefix-map-precedence

## Stack pull requests

Each `S<n>` points at the last entry of that pull request, so the PR is the
commits after `S<n-1>` up to `S<n>` (`S1`: after the last upstream fix).
S6 is two pull requests, `S6a` (the libc++abi runtime and `<contracts>`)
and `S6b` (observe/enforce CodeGen and the end-to-end tests), DECISIONS.md
E269.  `1200-p2900-base-format` (clang-format, posted on its own) sits
between `S6b` and `S7`; `1690-base-open-bug-watch` (this fork's watch tests, not for
posting) follows `S8`.

- p2900-upstream/S1 : 1015-p2900-base-parse
- p2900-upstream/S2 : 1062-p2900-base-serialization
- p2900-upstream/S3 : 1085-p2900-base-lambdas
- p2900-upstream/S4 : 1090-p2900-base-sema-constexpr
- p2900-upstream/S5 : 1100-p2900-base-codegen
- p2900-upstream/S6a : 1165-p2900-base-libcxxabi
- p2900-upstream/S6b : 1180-p2900-base-tests
- p2900-upstream/S7 : 1500-p4451
- p2900-upstream/S8 : 1600-p3097
