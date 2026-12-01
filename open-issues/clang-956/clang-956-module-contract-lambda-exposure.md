# CLANG-956: a contract of an exported non-inline function exposing a TU-local entity is accepted

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/module-contract-lambda-exposure.cpp`
**Found by:** M1b-GCC (our GCC rejects; stock GCC agrees); recorded under notadragon_wg21 DECISIONS.md E235 by M1c-Clang
**Stack PR:** S2 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
export module M;
export int f(int x) pre([x] { return x > 0; }());
static int s() { return 1; }
export int p(int x) pre(s() > 0);
```

`-emit-module-interface` accepts both with no diagnostic.  The same
internal-linkage function named in an exported inline function's body
draws `-WTU-local-entity-exposure` ("TU local entity 's' is exposed").

## Expected

[basic.link] ignores only the function-body of a non-inline function when
deciding whether a declaration exposes a TU-local entity, and a function
contract specifier is not part of the function-body.  A closure type
introduced outside a function body is TU-local, and so is `s`; the
exported declarations expose them and the interface is ill-formed.
notadragon_wg21 DECISIONS.md E235 chose this strict reading for the
implementations (a core issue may be raised separately).  The diagnostic
should be Clang's existing exposure diagnostic.
