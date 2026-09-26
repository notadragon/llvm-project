// Second TU for bypass-weak-callee.cpp: the strong definition.
extern int logged;
[[noreturn]] void rethrow_helper() { ++logged; throw; }
