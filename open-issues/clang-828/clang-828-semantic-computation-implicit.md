# CLANG-828: `semantic_computation_label` accepts a `compute_semantic` result only explicitly convertible to `evaluation_semantic`, and Sema applies an `int` result

**Status:** Open -- filed 2026-10-23; not fixed (recorded by instruction)
**Kind:** defect (a non-conforming label is accepted and its facet applied)
**Upstream:** `--` (contracts are not upstream in Clang)
**Mirror:** gnu_gcc twin being recorded in parallel (no GCC ID yet)
**Affects:** `std::contracts::labels::semantic_computation_label` in
`libcxx/include/contracts`; Sema's `callLabelMethod` (the
`LabelFacet::ComputeSemantic` calls in `clang/lib/Sema/SemaContract.cpp`)
**Workaround:** declare `compute_semantic` to return
`std::contracts::evaluation_semantic`
**Measured:** 2026-10-23, this branch's install of `a16e84eff550`, by hand
(no lit run)
**Watch tests:**
[`OpenBugs/semantic-computation-label-explicit-conversion.cpp`](../../clang/test/Contracts/OpenBugs/semantic-computation-label-explicit-conversion.cpp)
(the concept),
[`OpenBugs/semantic-computation-label-int-result.cpp`](../../clang/test/Contracts/OpenBugs/semantic-computation-label-int-result.cpp)
(Sema applies the facet)

## What the wording requires

D3400R5 [support.contract.control.compute]:

```c++
template<class T>
  concept semantic_computation_label =
    assertion_control_object<T> &&
    requires (const T t, evaluation_semantic s) {
      { t.compute_semantic(s) } -> convertible_to<evaluation_semantic>;
    };
```

and *T models `semantic_computation_label` if it is a computed-semantics
control type*.  The core definition ([basic.contract.control]) agrees: the
type is one only if `o.compute_semantic(s)` "is convertible to
`std::contracts::evaluation_semantic`" for a `const` lvalue `o` and a
prvalue `s` -- an implicit conversion.  A type that is not a
computed-semantics control type contributes nothing to the choice of
evaluation semantic ([basic.contract.eval]: "is not a computed-semantics
control type ... then R is S").

`evaluation_semantic` is a scoped enumeration, so `int` converts to it only
by an explicit cast, as does a class whose conversion function is
`explicit`.

## What libc++ does

```c++
concept semantic_computation_label =
    assertion_control_object<_Tp> && requires(const _Tp __t, contracts::evaluation_semantic __s) {
      contracts::evaluation_semantic(__t.compute_semantic(__s));
    };
```

The functional cast is a `static_cast`, which accepts `int` and an explicit
conversion function.  The combined label's `compute_semantic` applies each
operand's result through the same cast.

Measured:

```
semantic-computation-label-explicit-conversion.cpp:59:15: error: static assertion failed due to requirement '!L::semantic_computation_label<int_sem_t>'
semantic-computation-label-explicit-conversion.cpp:60:15: error: static assertion failed due to requirement '!L::is_semantic_computation_label<int_sem_t{}>'
semantic-computation-label-explicit-conversion.cpp:61:15: error: static assertion failed due to requirement '!L::semantic_computation_label<expl_sem_t>'
semantic-computation-label-explicit-conversion.cpp:62:15: error: static assertion failed due to requirement '!L::is_semantic_computation_label<expl_sem_t{}>'
```

The `sem_t` control (returning `evaluation_semantic`) and the two
`is_convertible_v` premises hold.

## What Sema does

`callLabelMethod` builds `label.compute_semantic(arg)` by ordinary overload
resolution, constant-evaluates the call and takes any integer result
(`Eval.Val.isInt()`); it never asks whether the result converts implicitly
to `evaluation_semantic`.  So:

- **`int` result: participates, no diagnostic.**  With
  `-fcontract-evaluation-semantic=ignore`, `pre<int_sem>(x > 0)` where
  `compute_semantic` returns `int(observe)` calls the violation handler
  (`violations=1`, the watch test exits 1); with `=enforce` it observes and
  continues rather than terminating.  The wording makes the facet absent,
  so neither should change the configured semantic.  An `int` result that
  is not a semantic value (99) is diagnosed as
  `compute_semantic result is not in the allowed evaluation semantics`,
  i.e. as a participating facet's bad result, where the wording has no
  facet.  No `-Wall -Wextra` warning either way.
- **Class result with only an explicit conversion: silently absent.**  The
  constant-evaluated value is a struct, not an integer, so
  `callLabelMethod` returns `std::nullopt` and the label behaves as if it
  had no `compute_semantic` (`violations=0` under `ignore`).  That matches
  the wording, but disagrees with libc++, whose concept says the label is a
  semantic-computation label; and an implicitly convertible class result
  (which the wording admits) would be dropped the same way -- not measured
  here.

## Existing tests that encode the current behaviour

`clang/test/Contracts/combined-label-cast-semantic.cpp` (mirror of gnu_gcc's
`combined-label-cast-semantic.C`) asserts
`semantic_computation_label<int_sem_t>` and
`semantic_computation_label<expl_sem_t>` and combines both; it was written
to the earlier functional-cast concept and must be inverted (or removed)
with the fix.  `p3400-compute-semantic-no-header.cpp` and
`p3400-compute-semantic-header-after.cpp` use `constexpr int
compute_semantic(int) const` and expect no diagnostic, which stays true
(the label is simply not a computed-semantics type).

## Fix

libc++: spell the concept as the wording does,
`{ __t.compute_semantic(__s) } -> convertible_to<evaluation_semantic>`, and
apply operand results in the combined label by implicit conversion.
Sema: after building the call, `PerformImplicitConversion` to
`std::contracts::evaluation_semantic` (as `callLabelStringMethod` already
does for `const char*`) and treat failure as an absent facet, then evaluate
the converted expression -- which also makes an implicitly convertible
class result participate.  Mirror in libstdc++ and GCC's facet reader.
