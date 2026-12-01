# CLANG-949: a repeated lambda predicate is not rejected across header units or module partitions

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions); re-measured and retargeted 2026-12-01
(M1c-Clang, notadragon_wg21 DECISIONS.md E233)
**Watch tests:** `clang/test/Contracts/OpenBugs/header-unit-lambda-predicate-renamed.cpp`, `clang/test/Contracts/OpenBugs/module-partition-lambda-predicate.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-29; the case comes from EricWF's efcs `contracts-review-20261009` branch (`Modules/contracts-mismatch-headers.cpp`)
**Stack PR:** S2 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
// a.h: int f(int x) pre([x] { return x > 0; }());
// b.h: int f(int y) pre([y] { return y > 0; }());
// c.h: int f(int x) pre([x] { return x > 0; }());
// each built as a header unit
```

- `a.h` + `b.h` imported: "'(lambda at a.h:2:18)' has different definitions
  in different modules; first difference is ... method 'operator()' with
  body" -- upstream's ODR check of the closure type, not a contracts
  diagnostic.
- `a.h` + `c.h` imported: accepted silently.
- The same two pairs as partitions of one named module, imported by the
  primary interface: the same two outcomes.
- In one translation unit, and through a PCH, the repeat is already
  rejected: "function redeclaration differs in contract specifier
  sequence".

## Expected

A redeclaration that repeats a predicate containing a lambda never has the
same contract specifiers, because each lambda-expression has its own
closure type; E228.4 rejects it in one translation unit, and E233 (a)
applies the same rule wherever both declarations are visible -- named
modules (where [dcl.contract.func] requires the diagnostic), header units
and PCH -- and never crashes.  All four cases above draw the
contract-specifier diagnostic, renamed parameters or not.
