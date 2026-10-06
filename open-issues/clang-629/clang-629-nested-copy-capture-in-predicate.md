# CLANG-629: a by-copy capture of a mutable lambda nested in a predicate lambda is constified

**Status:** Open, this branch (contracts are not in upstream Clang).
**Kind:** defect.
**Affects:** measured 2026-10-06 on the branch install (`e7fb317a03cb`).
**Watch test:** `clang/test/Contracts/OpenBugs/nested-copy-capture-in-predicate.cpp`.

## What is wrong

    int f(int p) pre([&] { return [=]() mutable { return ++p; }(); }() > 0) {
      int q = 1;
      contract_assert([&] { return [=]() mutable { return ++q; }(); }() > 0);
      return 0;
    }

    error: cannot assign to a variable captured by reference which was
    captured as const because it is inside a contract        (both)

[expr.prim.id.unqual] applies the by-copy capture rule before
constification: `p` in the inner body names the inner closure's member,
of type `int`, and that closure is created inside the predicate.  Decided
in notadragon_wg21 `DECISIONS.md` E32 (2026-10-05): valid.  A
namespace-scope variable is not captured and stays an error (and is).

`clang/test/Contracts/lambda-capture-scope-diagnostics.cpp`, namespace
`ConstificationContext`, third `contract_assert`, enshrines the error: the
fix changes it to `// ok`.

## Elsewhere

GCC rejects too (GCC-636 in the GCC fork); EDG accepts.
