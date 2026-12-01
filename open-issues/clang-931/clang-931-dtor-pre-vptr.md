# CLANG-931: a virtual call in a destructor's precondition reaches the derived overrider

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/dtor-pre-virtual-call-vptr.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-11; the case comes from EricWF's efcs `contracts-review-20261009` branch (`contracts-destructor-vptr.cpp`, `Runnable/structor-contracts.cpp`)
**Stack PR:** S6 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
struct P { virtual int id() const { return 1; } ~P() pre(id() == 1) {} };
struct D : P { int id() const override { return 2; } };
int main() { D d; }
```

The precondition fails: the vptr is set to P's vtable after the precondition is checked (or the store is elided), so `id()` calls D's overrider.  -O0 and -O2.

## Expected

Once the destructor has begun, a virtual call resolves to the destructor's class's final overrider ([class.cdtor]p4): the vptr store precedes the precondition.
