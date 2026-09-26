/* CLANG-503: in C, `contract_assert` is an ordinary identifier (D4299 spells
   the keyword _ContractAssert; <stdcontracts.h> maps the lowercase name to it
   with a macro).  Clang makes it a keyword whenever -fcontracts-p4299 is on.

   clang -std=c23 -fcontracts-p4299 -fsyntax-only contract-assert-keyword-in-c.c
     -> error: expected identifier or '('            (line 15)
        then Assertion `isAnyContractKeyword(Tok) && "Not a contract
        keyword?"' failed in Parser::ParseFunctionContractSpecifierImpl,
        from ParseContractAssertStatement              (line 17)
     Same with -std=c99/c11/c17.  The same assertion fires for the
     statement in C++98/03:
       clang++ -std=c++98 -fcontracts -xc++ -fsyntax-only contract-assert-keyword-in-c.c
   GCC: gcc -std=c23 -fcontracts-p4299 and g++ -std=c++98 -fcontracts both
     compile it cleanly (an ordinary function named contract_assert).  */
int contract_assert(int);

void f(int x) { contract_assert(x > 0); }
