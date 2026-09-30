# CLANG-611..614: contract problems during constant evaluation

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
nothing to file.  GCC has its own versions: GCC-618 (reports what an
incomplete evaluation recorded) and GCC-619 (reports only the first problem).

## CLANG-611: a contract problem ends the evaluation

Constant evaluation behaves as if a terminating violation, and any
not-constant predicate, were a failure of the whole evaluation rather than
something to record (inferred from the symptoms; not yet traced in
`ExprConstant.cpp`).  Three symptoms:

- A second problem after the first is never reported.
- A not-constant predicate is not reported as its own diagnostic, only as a
  note under the use site's error.
- In a context that requires a constant, a violation is reported even when
  the rest of the expression is not constant (and in a VLA bound that is not
  constant apart from its predicate).

      constexpr int f1(const int &v) pre(false) pre(false) { return 1; }
      int use1(int p) { const int k = f1(p); return k; }
      // one "contract failed" error, at the first pre; expected: one each

      int g = 1;
      constexpr int f3(const int &v) pre(false) { return v; }
      constexpr int k3 = f3(g);
      // reports the contract; expected: only that k3 is not constant

## CLANG-612: under observe, a not-constant predicate is an error

In the constant-initialization attempt (`SemaDecl.cpp`), a not-constant
predicate under observe gives "initialization of constant-initialized
variable failed" and the variable is not constant-initialized.  It should be
a warning, and the variable constant-initialized.  (M1 (a) already made the
`-Winvalid-constexpr` path behave this way.)

      constexpr int f(const int &v) pre(v > 0) { return 1; }
      int use(int p) { const int k = f(p); static_assert(k == 1); return k; }

## CLANG-613: a bound constant apart from its predicate becomes a VLA

      constexpr int f(const int &v) pre(false) { return 1; }
      int use(int p) { char a[f(p)]; return sizeof a; }

Clang reports only "variable length arrays in C++ are a Clang extension".
Expected: the contract error, and a constant bound (M9).

## CLANG-614: an observe warning is repeated

      constexpr int f(const int &v) pre(false) { return 1; }
      static_assert(f(1) == 1);

"contract failed during execution of constexpr function" is warned twice.
The same happens for a constexpr variable whose evaluation then fails, when
Clang evaluates it again to explain why.

## Watch tests

`clang/test/Contracts/OpenBugs/constexpr-contract-{every-problem,
observe-not-constant-init,array-bound,observe-warning-once}.cpp`, each an
XFAIL, mirrored in GCC's `g++.dg/contracts/cpp26/`.
