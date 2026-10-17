# CLANG-785: an indirection through `this` that accesses nothing is checked at -O0

**Status:** Open here (branch-only: the checks are a P3850 extension); the
expected behaviour is DECISIONS.md E106 (a)
**Kind:** defect
**Upstream:** `--` (the checks are ours)
**Measured:** this branch's install of 2026-10-16 (`8aa01a99ba27`) and
gnu_gcc's install of `3b7d20e68cb`, at -O0 and -O2, under `.indirection`
**Watch test:** `clang/test/Contracts/OpenBugs/p3100-null-this-indirection.cpp`

## Symptom

A member function called through a null pointer is reported once, under
`.indirection`, where it is called.  Inside it, an indirection through
`this` that reads or writes nothing is checked again at -O0 (at -O2 `this`
is known not to be null and the check folds away), so the call is reported
twice at -O0 and once at -O2.  Clang checks: a reference bound to `*this`
(`T &r = *this`, `const T &`, of a base `B0 &r = *this`), `*this` passed by
reference (`take(*this)`, also the parameter of a non-trivial copy
constructor copying `*this`, `[*this]` included), in a lambda capturing
`this`, `&(*this).a`, `int &r = (*this).a`, `&(this->*pm)`,
`&((*this).*pm)` and `&this[0].a`.  It does not check `int &r =
this->a`, `&this->a`, `&*this`, a discarded `*this`, `(*this).g()`, a
member call in a lambda capturing `this` or `&a` in one.  gnu_gcc checks
all of these at -O0 but `&*this` and a discarded `*this` (GCC-836).

## Expected

DECISIONS.md E106: under (a) none is checked, under (b) the bindings stay
checked and the two compilers are brought to parity.  A read or write
through `this` is never checked (E100 (a), CLANG-784).
