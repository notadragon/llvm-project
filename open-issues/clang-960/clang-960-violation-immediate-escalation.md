# CLANG-960: a contract violation in constant evaluation makes a function immediate-escalating

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-01, this branch at `cfef07ce0d97` (the install,
release build with assertions)
**Watch test:** `clang/test/Contracts/OpenBugs/violation-never-immediate-escalates.cpp`
**Found by:** P2900 upstream-stack M1 test-gap sweep (EricWF's efcs `contracts-review-20261009` `constexpr-immediate-functions.cpp`, `not_escalating`); recorded under notadragon_wg21 DECISIONS.md E243 item 2a by M1c-Clang
**Stack PR:** S4 (notadragon_wg21 `src/projects/p3850impl/p2900-upstream/`)

## Symptom

```c++
consteval int cv(int x) pre(x > 0) { return x; }
template <class T> constexpr int not_escalating(T) { return cv(0); }
int (*pointer)(int) = &not_escalating<int>;
```

Under enforce: "cannot take address of immediate function
'not_escalating<int>' outside of an immediate invocation ... its body
contains a call to a consteval function 'cv' and that call is not a
constant expression".  Under observe the precondition warns and nothing
escalates (correct).

## Expected

A function becomes immediate only through an immediate invocation that is
not a constant expression, and a contract violation never makes an
expression non-constant (E225).  So a violation never escalates (E243 2a):
`not_escalating<int>` stays an ordinary constexpr function, and under
enforce the violation itself is the error, at the call to `cv`, as it is
in a non-template constexpr function ("call to consteval function 'cv' is
not a constant expression" with "contract failed during execution of
constexpr function").
