enum N { n1 = -1, n2 = 1 };      // values [-2, 1]
[[gnu::noinline]] int n(unsigned v) { return static_cast<N>(v); }
int main() {
  return n(4294967295u);         // undefined: 4294967295 is outside [-2, 1];
}                                // NOT caught (read as -1)
