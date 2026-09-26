// Under -fsanitize-semantic=address:noexcept_observe, EVERY report that goes
// through ScopedInErrorReport is routed and then *continues* -- including the
// reports ASan constructs as fatal (deadly signal, double free, OOM, ...),
// whose callers cannot continue.  A SEGV is then re-executed forever (the
// handler is re-entered each time); a double free continues into the
// allocator.  The handler below stops the program after 3 calls.
// Clang: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3100 -fcontracts-p4298 \
//          -fsanitize=address -fsanitize-semantic=address:noexcept_observe -g \
//          asan_observe_fatal_reports.cpp && ./a.out segv ; ./a.out big ; ./a.out dfree
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3100 -fcontracts-p4298 \
//          -fsanitize=address -fsanitize-semantic=address:noexcept_observe -g \
//          asan_observe_fatal_reports.cpp -Wl,-rpath,$G/lib64 -lstdc++exp && ./a.out segv ; ./a.out dfree
// Expected: at most one handler call, then termination (a fatal report has no
// continuation), or stock ASan behaviour for non-address reports.
#include <contracts>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unistd.h>
static int calls = 0;
void handle_contract_violation(const std::contracts::contract_violation& v) {
  ++calls;
  std::fprintf(stderr, "handler %d: %s\n", calls, v.comment());
  if (calls == 3) { std::fprintf(stderr, "handler re-entered 3 times, giving up\n"); _exit(42); }
}
int main(int argc, char** argv) {
  if (argc > 1 && !std::strcmp(argv[1], "segv")) {
    volatile int* p = reinterpret_cast<int*>(0x10);
    *p = 1;
  } else if (argc > 1 && !std::strcmp(argv[1], "big")) {
    char* volatile b = static_cast<char*>(std::malloc(std::size_t(1) << 42));
    b[0] = 1;   // malloc "returned" after the OOM report
  } else {
    char* volatile q = static_cast<char*>(std::malloc(16));
    std::free(q);
    std::free(q);
  }
  std::fprintf(stderr, "main continued after fatal report\n");
  return 0;
}
