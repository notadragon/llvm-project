// A routed sanitizer calls the contract-violation handler while still holding
// its report locks (ASan: asanThreadRegistry(), deliberately, so report() can
// render; TSan: thread registry + report/slot mutexes inside OutputReport).  A
// handler that starts a thread (a logging thread, std::async, ...) then
// deadlocks in pthread_create.  An ordinary contract_assert violation with
// the same handler completes.
// Clang ASan: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3100 -fcontracts-p4298 \
//               -fsanitize=address -fsanitize-semantic=address:noexcept_observe \
//               handler_creates_thread.cpp -o asan && timeout -s KILL 10 ./asan asan
// Clang TSan: $C/bin/clang++ -std=c++26 $L -fcontracts -fcontracts-p3100 -fcontracts-p4298 \
//               -fsanitize=thread -fsanitize-semantic=thread:noexcept_observe \
//               handler_creates_thread.cpp -ldl -o tsan && timeout -s KILL 10 ./tsan tsan
// GCC: the same with $G/bin/g++ ... -Wl,-rpath,$G/lib64 -lstdc++exp
// Control: ./asan assert (contract_assert violation; add
// -fcontract-evaluation-semantic=observe) -> completes.  Use SIGKILL: ASan
// blocks SIGTERM during a report.
#include <contracts>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <pthread.h>
#include <unistd.h>
static void* logger(void* p) { return p; }
void handle_contract_violation(const std::contracts::contract_violation& v) {
  std::fprintf(stderr, "handler: %s\n", v.comment());
  pthread_t t;
  pthread_create(&t, nullptr, logger, nullptr);
  pthread_join(t, nullptr);
  std::fprintf(stderr, "handler: helper thread joined\n");
}
static __typeof(pthread_barrier_wait)* invisible_barrier_wait;
static pthread_barrier_t barrier;
int Global;
static void* T1(void*) { invisible_barrier_wait(&barrier); usleep(1000); Global = 42; return nullptr; }
static void* T2(void*) { Global = 43; invisible_barrier_wait(&barrier); return nullptr; }
int main(int argc, char** argv) {
  const char* m = argc > 1 ? argv[1] : "assert";
  if (!std::strcmp(m, "asan")) {
    char* volatile p = static_cast<char*>(std::malloc(8));
    p[8] = 1;                                   // heap-buffer-overflow
    std::free(p);
  } else if (!std::strcmp(m, "tsan")) {
    void* h = dlopen("libpthread.so.0", RTLD_LAZY);
    invisible_barrier_wait = (__typeof(pthread_barrier_wait)*)dlsym(h, "pthread_barrier_wait");
    pthread_barrier_init(&barrier, nullptr, 2);
    pthread_t t[2];
    pthread_create(&t[0], nullptr, T1, nullptr);
    pthread_create(&t[1], nullptr, T2, nullptr);
    pthread_join(t[0], nullptr);
    pthread_join(t[1], nullptr);
  } else {
    contract_assert(argc > 5);
  }
  std::fprintf(stderr, "survived\n");
}
