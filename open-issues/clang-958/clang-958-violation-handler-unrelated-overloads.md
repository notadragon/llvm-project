# CLANG-958: unrelated overloads named `::handle_contract_violation` are rejected

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/violation-handler-unrelated-overloads.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep (Chuanqi Xu's `contracts_take2` `cxx26-contracts-handler-malformed.cpp`); recorded under notadragon_wg21 DECISIONS.md E239 by M1c-Clang
**Stack PR:** S6 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
#include <contracts>
int handle_contract_violation(int);          // "must return 'void'", "parameter ... must be an lvalue reference ..."
void handle_contract_violation(double, int); // "must have a single parameter of type ..."
void handle_contract_violation();            // likewise
```

Every global declaration of the name is checked as if it declared the
replaceable violation handler.

## Expected

[dcl.fct.def.replace] constrains only a declaration of the replaceable
function, `::handle_contract_violation(const std::contracts::contract_violation&)`.
An overload with another parameter list is a different function, and the
name is not reserved, so these are valid (E239 a).  A declaration with the
replaceable parameter list stays checked: wrong return type, `inline`,
C language linkage, deletion (A1).

E239 also requires that the handler may be declared `noexcept` or
`noexcept(false)`.  Measured: both definitions are accepted today
(`noexcept-violation-handler.cpp` covers `noexcept`), so that part needs
no change.

`violation-handler-signature-wording.cpp` declares several such overloads
with `expected-error`s; the ones whose parameter list differs from the
replaceable function's must become valid when this is fixed.
