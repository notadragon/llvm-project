# CLANG-962: the bytecode interpreter folds a read of a modified internal-linkage variable

**Kind:** defect (wrong code under `-fexperimental-new-constant-interpreter`)
**Status:** Open
**Component:** clang / AST (`clang/lib/AST/ByteCode`)
**Upstream Link:** None found (searched 2026-12-01: GitHub issue search on
llvm/llvm-project for "experimental-new-constant-interpreter static variable
folded")
**Affects:** measured 2026-12-01 at -O0 with
`-fexperimental-new-constant-interpreter` -- Clang 22.1.6, trunk
`90d1fabfcc3f` and this branch; the default (tree) evaluator is right
**Found by:** M2d-Clang (CLANG-617 triage): every Runnable contracts test
that records the violation in a `static` variable and tests it in `main`
aborts under the interpreter

## What is wrong

[`clang-962-bytecode-folds-modified-static.cpp`](clang-962-bytecode-folds-modified-static.cpp):

    static const char* last_message = nullptr;
    void set(const char *p) { last_message = p; }
    int main() {
      set("x");
      if (!last_message)
        __builtin_abort();
    }

`clang++ -std=c++26 -fexperimental-new-constant-interpreter -S -emit-llvm`
emits `main` as a call of `set` followed by an unconditional `abort`: the
condition is folded with `last_message`'s initializer, although the
variable is not const and is modified.  The tree evaluator emits the load
and the test.

## Effect on this branch

The Runnable P3099/P3400/P3290/P3097 message tests (and `lambda-test.cpp`,
`contract-result-binding-mutation.cpp`) abort when the Contracts directory
is run under the interpreter (`bin/clang/test.sh --bytecode`); they are not
contracts divergences.

## An external-linkage variable, after a failed fold

Measured 2026-12-04 (M6d) with trunk clang (`../compilers/clang-trunk`) and
this branch at -O0: an external-linkage variable is folded the same way
once an earlier condition in the function failed to fold, and no contract
is involved:

    int Global = 7;
    const int *GlobalAddr = nullptr;
    int &ret_ref();
    void fail();
    void g() {
      if (!(&ret_ref() == &Global)) fail();
      if (!(GlobalAddr == &Global)) fail();  // folded: fail() called
    }

Without the first `if`, the second is emitted as a load and a compare.
`Runnable/function-contract-evaluation.cpp` fails this way under the
interpreter (its `GlobalAddr == &Global` after `&ret_ref() == &Global`).
