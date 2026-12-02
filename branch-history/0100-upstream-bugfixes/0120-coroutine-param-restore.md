---
id: 0120-coroutine-param-restore
subject: '[clang][CodeGen] Restore coroutine parameters after the body is emitted'
depends: []
regenerates: []
fixes: []
---

## Rationale
`ParamReferenceReplacerRAII` redirects each coroutine parameter to its
coroutine-frame copy while the body is emitted and is meant to restore the
original mapping afterwards.  It did not: its destructor used
`DenseMap::insert`, which does nothing when the key is already present, and
the key always is -- `addCopy` redirected the parameter by overwriting its
`LocalDeclMap` entry in place.  So every parameter stayed pointing at its
frame copy for the rest of the function, the opposite of what the RAII
exists to undo.  The destructor now uses `insert_or_assign`.

Nothing upstream emits a use of a parameter after the coroutine body, so
the stale mapping is not observable there today; any future emission from
the epilogue that names a parameter would get the frame copy while code
emitted before `addCopy` gets the parameter.  It was found that way, by a
postcondition naming a parameter.

## Compile gap
None: builds on upstream alone.  There is no test: upstream emits nothing
after the body that reads a parameter, so no upstream-only input can
observe the difference.  The code comment mentions postconditions as the
case that observes it; for posting on its own it should say only that a
later use from the epilogue would.

## Contents
- clang/lib/CodeGen/CGCoroutine.cpp : #0
