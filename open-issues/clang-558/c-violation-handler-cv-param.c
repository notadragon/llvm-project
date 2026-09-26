/* CLANG-558: the C handler check tests only that the pointee is const, so a
   "const volatile contract_violation_t *" handler is accepted and installed.
   (The C shape of CLANG-24.)

     clang -fcontracts-p4299 -fcontract-evaluation-semantic=observe \
       c-violation-handler-cv-param.c && ./a.out
     -> user handler      (expected: error: 'handle_contract_violation' must
                           have signature ...)
     GCC: the same.  */
#include <contracts.h>
#include <stdio.h>
void handle_contract_violation (const volatile contract_violation_t *v)
{ (void) v; puts ("user handler"); }
int f (int x) _Pre (x > 0) { return x; }
int main (void) { return f (-1) == -1 ? 0 : 1; }
