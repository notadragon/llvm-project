// CLANG-28: a substitution failure in a contract's requires-clause is a hard
// error instead of "not satisfied".  Expected: compiles; both contracts are
// discarded for T = int.  Actual: "type 'int' cannot be used prior to '::'", twice each.
// clang++ -std=c++26 -fcontracts -fcontracts-p4283 -fsyntax-only
template <class T>
int f (T t) pre requires (T::value > 0) (t > 0) { return 1; }

template <class T> concept C = sizeof (T) > 100;
template <class T>   // C<int> is false, so the conjunction must short-circuit
int g (T t) pre requires (C<T> && T::value > 0) (t > 0) { return 1; }

int main () { return f (1) + g (1) - 2; }
