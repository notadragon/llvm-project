# CLANG-43: `INT_MIN % -1` under P3100 is reported as "signed division overflow"

**Kind:** defect (wrong diagnostic text)
**Status:** Open -- found 2026-09-25 (review round #12, F1-clang10ae#c9)
**Affects:** `-fcontracts-p3100`; the `comment()` of the implicit contract on
a signed `%` whose operands are the minimum value and -1
**Workaround:** none needed; only the text is wrong
**GCC:** consistent the other way -- it calls both remainder checks
"division" ("signed division overflow", "integer division by zero")

## Symptom

[`p3100-remainder-overflow-comment.cpp`](p3100-remainder-overflow-comment.cpp)
prints

```
signed division overflow
integer remainder by zero
```

Clang's own remainder-by-zero check names the operation, the overflow check
next to it does not.

## Cause

`ScalarExprEmitter::EmitRem` (`clang/lib/CodeGen/CGExprScalar.cpp`): the
`withOverflow` lambda passes the string `"signed division overflow"` to
`EmitImplicitIntOpGuard`, copied from `EmitDiv`.  It should read "signed
remainder overflow" (the group, `ub:expr.mul.representable.type.result`, is
right).  No test pins the remainder string;
`clang/test/Contracts/p3100-div-overflow-enforce.cpp` covers division only.

## Watch test

`clang/test/Contracts/OpenBugs/p3100-remainder-overflow-comment.cpp` (XFAIL,
run test).  It asks only that the two remainder comments agree on whether
they say "remainder", so the GCC mirror (an expected pass) holds GCC to its
own consistent choice without forcing either spelling.
