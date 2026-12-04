# CLANG-967: a predicate naming an internal-linkage constant is a mismatch across header units

**Status:** open
**Kind:** defect
**Upstream:** `--` (contracts are not upstream in Clang; branch-only)
**Measured:** 2026-12-03, the install (`contracts-p3850-working`
`3c2641bbeaa3`)
**Watch test:** `clang/test/Contracts/OpenBugs/module-predicate-internal-constant.cpp`
**Found by:** M6b (porting EricWF's `Modules/contracts-tu-local-entities.cpp`)
**Band:** `1062-p2900-base-serialization` (the comparison of contracts of
declarations merged from module files, `Sema::CheckEquivalentContractSequence`)

## Symptom

```
// tl.h
namespace { constexpr int kAnon = 3; }
// a.h and b.h (two headers with the same text)
#include "tl.h"
int f(int x) pre(x > kAnon);
```

Importing both as header units (or including each in the global module
fragment of a different module unit) and using `f` reports "function
redeclaration differs in contract specifier sequence".

## Expected

Accepted.  [dcl.contract.func] compares the predicates as if in function
definitions under the one-definition rule, and [basic.def.odr] lets a name
in two definitions refer to different non-volatile const objects with
internal or no linkage that have the same literal type and constant
initializer and are not odr-used.  `x > kAnon` reads only the value.

## Cause

The comparison uses `ASTContext::hasSameExpr`, which compares the
`DeclRefExpr`s' declarations by identity; each translation unit has its own
`kAnon`.  `static const int` at namespace scope happens to merge and is
accepted.

## Related

Other TU-local entities a predicate can name (a function in an unnamed
namespace or a `static` function, an unnamed-namespace type in `sizeof`, an
enumerator of an unnamed enumeration in an unnamed namespace) are not covered
by [basic.def.odr]'s exemption, so such first declarations are ill-formed, no
diagnostic required; whether to accept them leniently (EricWF's branch
compares them by name) is a question for the user, not part of this defect.
