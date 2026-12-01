# CLANG-933: subobjects are not destroyed when the handler throws from a constructor postcondition or destructor precondition

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/handler-throw-structor-subobjects.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-13; the case comes from EricWF's efcs `contracts-review-20261009` branch (`contracts-structor-eh-cleanups.cpp`, `Runnable/structor-contracts.cpp`)
**Stack PR:** S6 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
void handle_contract_violation(const std::contracts::contract_violation &) { throw 42; }
struct M { ~M(); };
struct C { M m; C() post(false) {} };
struct D { M m; ~D() noexcept(false) pre(false) {} };
```

When the handler exits via an exception, `~M` never runs, for `C`'s constructor postcondition and for `D`'s destructor precondition (also with bases, virtual bases and member arrays).

## Expected

The constructed subobjects are destroyed ([except.ctor]).
