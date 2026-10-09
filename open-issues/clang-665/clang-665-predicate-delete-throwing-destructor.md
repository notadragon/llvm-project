# CLANG-665: a predicate's delete-expression with a throwing destructor is not guarded

**Kind:** defect (wrong code).  **Found:** 2026-10-09, M17-Clang, comparing
CodeGen's `StmtCanThrow` with `Sema::canThrow` for CLANG-587 (notadragon_wg21
`DECISIONS.md` E47 (a)).

A contract predicate is evaluated inside the evaluation_exception try/catch
only when CodeGen's `StmtCanThrow` (`CGContracts.cpp`) says it can throw.
The walk does not look at the destructor a delete-expression invokes, so a
predicate whose only potentially-throwing part is that destructor is
emitted unguarded and the exception escapes the check:

```c++
struct D { ~D() noexcept(false) { throw 1; } };
bool f(D *p) pre((delete p, true)) { return true; }
// f(new D) under observe: the exception leaves f; no evaluation_exception
// violation is reported
```

`Sema::canThrow` gets it right (`noexcept(delete p)` is false), and GCC
reports the violation.  The fix is E47 (a): the predicate's "can throw" is
`Sema::canThrow`'s, computed when the contract is built.

## Watch test

`clang/test/Contracts/OpenBugs/predicate-throw-delete.cpp`.
