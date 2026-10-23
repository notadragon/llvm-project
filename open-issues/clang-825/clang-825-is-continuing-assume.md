# CLANG-825: `is_continuing(assume)` is true

**Status:** Open -- filed 2026-10-23; not fixed (recorded by instruction)
**Kind:** defect (library returns the wrong classification)
**Upstream:** `--` (contracts are not upstream in Clang)
**Mirror of:** gnu_gcc GCC-898 (libstdc++ has the same definition)
**Affects:** `std::contracts::is_continuing` in `libcxx/include/contracts`,
for `evaluation_semantic::assume` (and possibly `unspecified`, see below)
**Workaround:** test `s != evaluation_semantic::assume` alongside
`is_continuing(s)`
**Measured:** 2026-10-23, this branch's install of `a16e84eff550`, by hand
(no lit run)
**Watch test:**
[`OpenBugs/is-continuing-assume.cpp`](../../clang/test/Contracts/OpenBugs/is-continuing-assume.cpp)

## Symptom

`static_assert(!is_continuing(evaluation_semantic::assume))` fails:

```
is-continuing-assume.cpp:39:15: error: static assertion failed due to requirement '!is_continuing(assume)'
```

Every other value the watch test asserts holds.

## Cause

`is_continuing` is defined as `!contracts::is_terminating(__s)`.  That
matched P3400R4, where `is_continuing` was the negation of
`is_terminating`, and DECISIONS.md E65 (1 a) classified `assume` and
`unspecified` as "unchecked (and so continuing)" on that basis.  D3400R5
[support.contract.control.semfun] no longer defines it as a negation:

> *Returns:* `true` if `s` is `evaluation_semantic::ignore`,
> `evaluation_semantic::observe`, or an implementation-defined evaluation
> semantic for which execution continues with well-defined behavior after a
> contract violation; otherwise, `false`.  [*Note:* An implementation-defined
> evaluation semantic can be neither terminating nor continuing, e.g., if
> continuing after a contract violation has undefined behavior. -- *end
> note*]

Continuing after a violation under `assume` is undefined behaviour, so
`assume` is neither terminating nor continuing.

## Correct values

| Enumerator | Value | Expected `is_continuing` | Today | Why |
|---|---|---|---|---|
| `unspecified` | 0 | false (literal text); unsettled | true | a "no semantic" sentinel; the text's "otherwise, false" covers it, but E65 chose continuing -- needs the user's decision, so not asserted by the watch test |
| `ignore` | 1 | true | true | named by the wording |
| `observe` | 2 | true | true | named by the wording |
| `enforce` | 3 | false | false | terminating |
| `quick_enforce` | 4 | false | false | terminating |
| `assume` | 5 | **false** | **true** | continuing after a violation is UB |
| `noexcept_observe` | 6 | true | true | P4298: checks, calls the handler, continues when it returns |
| `noexcept_enforce` | 7 | false | false | P4298: terminating |
| `prove` | 8 | true | true | P4405: no run-time effect, behaves as `ignore` at run time |
| `diagnose` | 9 | true | true | P4405: likewise |

## Fix

List the continuing semantics explicitly (`ignore`, `observe`,
`noexcept_observe`, `prove`, `diagnose`) instead of negating
`is_terminating`.  `libcxx/test/std/contracts/classification.compile.pass.cpp`
pins the old rule -- its loop requires `is_continuing(s) != is_terminating(s)`
for every enumerator, including `assume` and `unspecified` -- and must change
with the fix; E65's "and so continuing" is superseded by the R5 wording.
Mirror gnu_gcc's fix for GCC-898.
