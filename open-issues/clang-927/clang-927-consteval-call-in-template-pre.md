# CLANG-927: a consteval call in a constexpr template's precondition reaches CodeGen

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/consteval-call-in-template-pre.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep, TG-BUG-7; the case comes from EricWF's efcs `contracts-review-20261009` branch (`constexpr-immediate-escalating.cpp`)
**Stack PR:** S3 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
consteval int ce(int x) { return x; }
template <class T> constexpr int in_pre(T x) pre(ce(x) > 0) { return x; }
int rt(int v) { return in_pre(v); }
```

Accepted by Sema; CodeGen asserts "trying to emit a call to an immediate function".  The same in a postcondition (`post(r : ce(r) > 0)`).  In a non-template `constexpr int nt(int x) pre(ce(x) > 0)` the call is already diagnosed ("call to consteval function 'ce' is not a constant expression").

## Expected

Ill-formed, diagnosed at the precondition (notadragon_wg21 DECISIONS.md E243 item 1a): a function's preconditions and postconditions are not its function-body, so an immediate invocation in them does not make the function immediate-escalating, and a consteval call with a non-constant argument there is ill-formed in a template specialization exactly as in a non-template function.  The EDG front end agrees.  The related rule that a contract violation never escalates is CLANG-960.
