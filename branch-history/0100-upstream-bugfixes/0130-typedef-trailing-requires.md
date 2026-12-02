---
id: 0130-typedef-trailing-requires
subject: '[clang][Parse] Reject a trailing requires-clause on a typedef of function type'
depends: []
regenerates: []
fixes: [clang-39]
---

## Rationale
`typedef int F(int) requires true;` was accepted and the clause ignored.
[dcl.decl.general] allows a trailing requires-clause only on a declarator
that declares a templated function.  `ParseTrailingRequiresClause`
diagnosed only a declarator without a function chunk, and a typedef of a
function type has one; it now tests the storage class too.  GCC rejects
it.

`requires-declarator.cpp` and `requires-declarator-effect.cpp` pin the
rule across declarator shapes: the clause is refused where no function is
declared (typedef, alias, pointer member, parameter) and accepted, evaluated
and attached to the declared function wherever one is, however its return
type is spelled (pointer or reference to function or array, classic or
trailing).  Only the typedef rows change with this fix; the rest pass on
upstream already and guard the shapes GCC gets wrong.

## Compile gap
None: builds on upstream alone.

## Contents
- clang/lib/Parse/ParseDeclCXX.cpp : #19
- clang/test/CXX/dcl.decl/dcl.decl.general/p4-20.cpp : *
- clang/test/CXX/dcl.decl/dcl.decl.general/requires-declarator.cpp : *
- clang/test/CXX/dcl.decl/dcl.decl.general/requires-declarator-effect.cpp : *
