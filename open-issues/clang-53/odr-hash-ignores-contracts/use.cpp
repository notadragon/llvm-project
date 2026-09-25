// clang -cc1 -std=c++26 -fcontracts -fmodules -fimplicit-module-maps -fmodules-cache-path=mc -fsyntax-only use.cpp
//   -> only 'g' is diagnosed
#include "a.h"
#include "b.h"
int u() { return f(1) + g(1); }
