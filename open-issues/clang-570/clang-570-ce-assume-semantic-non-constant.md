# CLANG-570: Under the assume semantic, constant evaluation makes a false or non-constant predicate non-constant (silent SFINAE)

**Kind:** defect
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, c-c-16;
ruled in DECISIONS.md I5)
**Affects:** `-fcontracts-allow-assume` with a contract whose semantic is
`assume`, reached during constant evaluation
**Workaround:** none short of not using `assume` on constexpr functions
**GCC:** conforms to the ruling (treats `assume` as ignore during constant
evaluation: both shapes are constant)

## Ruling

DECISIONS.md I5 (2026-09-25):

> **Answer:** this should never just be making the evaluation non-constant
> (as that could SFINAE).  It is either a violation if false, or ignored.

## Symptom

[`ce-assume-semantic.cpp`](ce-assume-semantic.cpp),
`-fcontracts -fcontracts-allow-assume -fcontract-evaluation-semantic=assume`:

```
constexpr int f (int x) pre (x > 0) { return x; }
int g (int x) { return x; }
constexpr int h (int x) pre (g (x) > 0) { return x; }

constexpr int a = f (-1);   error: constexpr variable 'a' must be initialized by a constant expression
                            error: contract failed during execution of constexpr function
constexpr int b = h (1);    error: constexpr variable 'b' must be initialized by a constant expression
                            note: non-constexpr function 'g' cannot be used in a constant expression

template <int V> concept CF = requires { typename K<f (V)>; };
template <int V> concept CH = requires { typename K<h (V)>; };
static_assert (CF<-1>);     error: static assertion failed   (no contract diagnostic)
static_assert (CH<1>);      error: static assertion failed   (no contract diagnostic)
```

The concept cases are the ruling's concern: the assumption is turned into a
substitution failure and the concept silently becomes false.  A
non-constant predicate cannot be a violation, so it must be ignored.

## Cause

`EvaluateContract` (`clang/lib/AST/ExprConstant.cpp`) returns early only for
`ContractEvaluationSemantic::Ignore`; `Assume` falls through to the
evaluation of the predicate, where a non-constant predicate fails the
evaluation (`EvaluateCond` returns false) and a false one takes the
enforce path (`CCEDiag(err_constexpr_contract_failure)`, return false), both
of which make the expression non-constant.

Fix direction: treat `Assume` like `Ignore` in `EvaluateContract` (GCC's
behaviour, and P3100's "potentially evaluated, but not evaluated").  If a
false assumption is instead to be diagnosed, it has to be a violation that
is not a substitution failure, and a non-constant predicate still has to be
ignored.

## Watch test

`clang/test/Contracts/OpenBugs/ce-assume-nonconstant-predicate.cpp` (XFAIL;
unambiguous under the ruling) and `ce-assume-false-predicate.cpp` (XFAIL;
written to the ignore reading, see its header), mirrored in the GCC fork by
the expected pass `g++.dg/contracts/cpp26/open-bug-ce-assume-semantic.C`.
