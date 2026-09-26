# CLANG-543: A postcondition's odr-used parameter is not required to be const on non-first declarations

**Kind:** defect (accepts-invalid)
**Status:** Open -- found 2026-09-25 (review round #12 fan-out, g-a-10,
found while mirroring a GCC finding)
**Affects:** a later declaration, without the postcondition, whose
corresponding parameter is not const: a non-template redeclaration, or an
out-of-line member definition of a class template taking `T x`
**Workaround:** none needed for valid code
**GCC:** correct -- "value parameter 'x' used in a postcondition must be
const" for both

## Symptom

[`redecl-post-param-const.cpp`](redecl-post-param-const.cpp):
[dcl.contract.func] requires the corresponding parameter "on all declarations
of f" to have const type, and its note says this applies even to
declarations that do not specify the postcondition.  Clang accepts both
cases with no diagnostic:

- `-DTC=1`: `void f (const int x) post (x > 0); void f (int x);` (a
  non-defining redeclaration; a non-const definition is diagnosed).
- `-DTC=2`: `template <class T> struct S { void m (const T x) post (x > 0);
  };` defined out of line as `S<T>::m (T x)`.

## Cause

`diagnoseParamTypes` / `diagnoseRedeclParamConst`
(`clang/lib/Sema/SemaContract.cpp`) check the declaration that carries the
postcondition (or the definition it is merged into), and consult other
declarations only for a function-template specialization
(`FD->getPrimaryTemplate()`).  Its comment assumes every declaration of a
non-template function "is checked as written, when it is written", but a
redeclaration without contracts is never checked, and a member of a class
template has no primary template of its own.  On merge, carry the "odr-used
in a postcondition" property to the new declaration's parameters and check
const, as GCC's `check_postconditions_in_redecl` does; for a class-template
member, consult the member's pattern redeclarations too.

## Watch test

`clang/test/Contracts/OpenBugs/redecl-post-param-const.cpp` (XFAIL, TC=1)
and `redecl-post-param-const-class-template.cpp` (XFAIL, TC=2).  GCC mirror
(expected pass):
`gcc/testsuite/g++.dg/contracts/cpp26/open-bug-redecl-post-param-const.C`.
