# CLANG-611 and CLANG-614: contract problems during constant evaluation

Found 2026-09-29 by the `notional` group of the contract test matrix, which
encodes DECISIONS.md M7-M9 (notadragon repository):

- A false or not-constant predicate met during a notional or manifestly
  constant evaluation is recorded, and evaluation continues past it.
- If the evaluation outside the predicates completes, each recorded problem is
  a contract violation ([basic.contract.eval]): an error under a terminating
  semantic, a warning under observe, reported once at its own assertion.
- If it does not complete, nothing recorded is reported: the value is
  initialized at run time, an array bound becomes a VLA, and a required
  constant is simply not constant.

None of this is upstream Clang (contracts are not upstream), so there is
nothing to file.  GCC had its own versions, fixed there: GCC-618 (reported
what an incomplete evaluation recorded) and GCC-619 (reported only the first
problem).

## CLANG-611: a contract problem ends the evaluation

Constant evaluation behaves as if a terminating violation, and any
not-constant predicate, were a failure of the whole evaluation rather than
something to record (inferred from the symptoms; not yet traced in
`ExprConstant.cpp`).  Three symptoms:

- A second problem after the first is never reported.
- A not-constant predicate is not reported as its own diagnostic, only as a
  note under the use site's error.
- In a context that requires a constant, or an array bound that is a VLA
  anyway, a violation is reported even when the rest of the expression is
  not constant (under observe, a warning).

      constexpr int f1(const int &v) pre(false) pre(false) { return 1; }
      int use1(int p) { const int k = f1(p); return k; }
      // one "contract failed" error, at the first pre; expected: one each

      int g = 1;
      constexpr int f3(const int &v) pre(false) { return v; }
      constexpr int k3 = f3(g);
      // reports the contract; expected: only that k3 is not constant

## CLANG-612 (retired before landing)

Filed from a matrix probe that ran against a local install predating batch
87, which had already fixed it (DECISIONS.md M1 (a)): under observe, a
not-constant predicate in a constant-initialization attempt warns and the
variable stays constant-initialized.  Its watch test passed at the branch
head and is now a regular test,
`clang/test/Contracts/constexpr-contract-observe-not-constant-init.cpp`.

## CLANG-613 (retired before landing)

Filed, like CLANG-612, from the stale-install probe, where a bound constant
apart from its predicate became a VLA with no contract diagnostic at all.
At the branch head the contract error is reported and the bound is constant
under observe (sizeof is usable); after an enforce error Clang recovers by
treating the bound as a VLA, which is error recovery, as GCC's is.  The watch
test `OpenBugs/constexpr-contract-array-bound.cpp` now watches CLANG-611's
array-bound case: the contract reported for a bound that really is a VLA.

## CLANG-614: an observe warning is repeated

      constexpr int f(const int &v) pre(false) { return 1; }
      static_assert(f(1) == 1);

"contract failed during execution of constexpr function" is warned twice.
The same happens for a constexpr variable whose evaluation then fails, when
Clang evaluates it again to explain why.

## Watch tests

`clang/test/Contracts/OpenBugs/constexpr-contract-{every-problem,
array-bound,observe-warning-once}.cpp`, each an XFAIL, mirrored in GCC's
`g++.dg/contracts/cpp26/`.
