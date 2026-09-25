template <class T> int h(T x) pre(++x > 0) { return x; }
inline int f(int x) pre([&] { return x > 0; }()) { return x; }
