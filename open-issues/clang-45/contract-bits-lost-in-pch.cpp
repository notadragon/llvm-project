// clang -cc1 -std=c++26 -fcontracts -x c++-header contract-bits-lost-in-pch.h -emit-pch -o h.pch
// clang -cc1 -std=c++26 -fcontracts -include-pch h.pch -fsyntax-only contract-bits-lost-in-pch.cpp
//   -> "read-only variable is not assignable"
// clang -cc1 -std=c++26 -fcontracts -include contract-bits-lost-in-pch.h -fsyntax-only contract-bits-lost-in-pch.cpp
//   -> "cannot assign to variable 'x' because it is considered 'const' inside of a contract"
int use() { return h(1) + f(1); }
