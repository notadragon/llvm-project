# CLANG-628: an out-of-class member definition takes its parameters' top-level cv from the in-class declaration

**Kind:** defect (rejects-valid and accepts-invalid)
**Status:** Open -- found 2026-10-02 by the EDG fork (its EDG-51), confirmed
2026-10-06
**Component:** clang / Sema (template instantiation)
**Upstream Link:** [#29713](https://github.com/llvm/llvm-project/issues/29713)
("Class template member function out-of-line definition dependent parameter
uses declaration topmost cv-qualification", open since 2016; found
2026-10-06 by GitHub issue search for "out-of-line definition parameter
const qualifier template")
**Affects:** measured 2026-10-06 with `-std=c++20 -fsyntax-only` -- Clang
18.1.0, 22.1.6, trunk `33891afe2ebb` and this branch all reject line A and
accept line B
**Workaround:** spell the parameter's cv-qualifiers the same in both
declarations
**GCC:** right (rejects line B only; 16.2.0 and trunk)

## What is wrong

[`clang-628-param-cv-out-of-class-member.cpp`](clang-628-param-cv-out-of-class-member.cpp):

    template <class T> struct A { void m(const T x); void n(T x); };
    template <class T> void A<T>::m(T x) { x = 1; }        // rejected
    template <class T> void A<T>::n(const T x) { x = 1; }  // accepted
    template struct A<int>;

Top-level cv-qualifiers of a parameter are not part of the function type
([dcl.fct]/5), so in a definition they come from the definition only.  For
a parameter of dependent type in an out-of-class definition of a member of
a class template, Clang's instance uses the in-class declaration's
qualifiers.  The same happens for a member template of a class template
(`C<T>::m(U x)` declared `m(const U x)`), and for the primary definition of
a member some of whose instances are explicitly specialized.  A
non-dependent parameter type is right (Clang's own
`SemaTemplate/dependent-type-identity.cpp`, PR18275).  With `T = const int`
a diagnostic prints the parameter's type as "const const int".

## Why it matters here

It bears on contracts' rule that a parameter a postcondition odr-uses be
const in every declaration: the definition's own qualifiers are the ones
that count.  #29713 already describes it; nothing new to file, though the
member-template and "const const int" observations could be added as a
comment (the user's call).
