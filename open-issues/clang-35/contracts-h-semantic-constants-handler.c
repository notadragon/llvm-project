/* CLANG-35: <contracts.h> has no constants for the semantics 5-7 that
   stdc_contract_violation_semantic() can return.  A C handler shared with
   C++ code:
     clang -std=c23 -fcontracts-p4299 -c contracts-h-semantic-constants-handler.c
     clang++ -stdlib=libc++ -std=c++26 -fcontracts -fcontracts-p4298
         -fcontract-evaluation-semantic=noexcept_observe
         contracts-h-semantic-constants-main.cpp contracts-h-semantic-constants-handler.o
   prints "C handler semantic=6", a value the header does not name.  */
#include <contracts.h>
#include <stdio.h>

void handle_contract_violation (const contract_violation_t *cv)
{
  printf ("C handler semantic=%d\n", stdc_contract_violation_semantic (cv));
}
