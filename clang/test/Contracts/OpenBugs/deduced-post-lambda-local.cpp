// RUN: %clang_cc1 -std=c++26 -fcontracts -fsyntax-only -verify %s
// XFAIL: *

// WATCH (CLANG-943 in this fork's open-issues/).  A postcondition of a
// function with a deduced return type is rebuilt after the return type is
// deduced; a lambda in it that declares and uses its own local is rebuilt
// as if the local were an enclosing entity, and rejected ("variable 'j'
// cannot be implicitly captured in a lambda with no capture-default").  The
// program is valid.  When it is accepted, this XFAIL becomes an XPASS, the
// signal to close the bug.

auto a() post(r : [] { int j = 0; return j == 0; }()) { return 1; }

// expected-no-diagnostics
