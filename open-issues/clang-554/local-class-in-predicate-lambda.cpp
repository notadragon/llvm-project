// clang++ -std=c++26 -fcontracts -fsyntax-only local-class-in-predicate-lambda.cpp
// clang++ -std=c++26 -fcontracts -c -DUSE local-class-in-predicate-lambda.cpp
// clang++ -std=c++26 -fcontracts -fsyntax-only -DASSERT local-class-in-predicate-lambda.cpp
//
// A member function of a local class inside a predicate lambda names the
// enclosing function's parameter: ill-formed, as anywhere else (a local
// class member cannot odr-use an automatic variable or parameter of an
// enclosing function).  GCC diagnoses all three ("use of parameter from
// containing function").  Clang:
//   default:  accepted
//   -DUSE:    accepted by Sema, then crashes in CodeGen (EmitDeclRefLValue)
//   -DASSERT: assertion failure in ScopeWalker::doIt (SemaContract.cpp)

#if !defined(USE) && !defined(ASSERT)
void f1(int x) pre([&] { struct Q { int m() { return x; } }; return true; }());
#elif defined(USE)
void f2(int x) pre([&] { struct Q { int m() { return x; } }; return Q{}.m() > 0; }()) {}
#else
void f3(int x) { contract_assert([&] { struct Q { int m() { return x; } }; return true; }()); }
#endif
