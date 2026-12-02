# CLANG-966: a lambda in a function contract specifier is treated as a TU-local exposure

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-02, the install (release build with assertions,
`contracts-p3850-working` code of M2g): both units below warn, the
global-module-fragment shape does not.
**Watch test:** `clang/test/Contracts/OpenBugs/module-contract-lambda-not-exposure.cpp`
**Found by:** notadragon_wg21 DECISIONS.md E255 (the user's answer,
2026-12-02), which reverses E235 for lambdas
**Band:** `1062-p2900-base-serialization` (the exposure check of contracts,
`ExposureChecker::checkContractExposure` in `SemaModule.cpp`)

No implementation change for now, per the user (E255).

## Symptom

```
export module M;
export int f(int x) pre([x] { return x > 0; }());
export int g(int x) pre([x] { return x > 0; }()) { return x; }
```

```
export module N;
export inline int h(int x) pre([x] { return x > 0; }()) { return x; }
```

`-emit-module-interface` warns "TU local entity '(lambda at ...)' is
exposed [-WTU-local-entity-exposure]" for each lambda.  CLANG-956's fix
(under E235's strict reading of [basic.link]: only the function-body of a
non-inline function is exempt, and a contract specifier is not part of
it) added the check.

## Expected

The contents of a function contract specifier have the properties of an
inline function's body even when the function is not inline, so for
TU-locality they are treated as inline: a lambda there is not TU-local
(as one in an inline function's body is not), and none of the three units
in the watch test is diagnosed.  An internal-linkage entity named in a
contract stays an exposure, as it is in an inline function's body
(`module-contract-lambda-exposure.cpp`, `static.cppm`).

The closure type then needs the function as its mangling scope, as for a
lambda in an inline function's body; the fix decides that mangling.
