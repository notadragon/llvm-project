// Rethrow bypass treats a volatile read (observable behaviour,
// [intro.abstract]) as pure, so the handler -- and the read -- are skipped.
// The read cannot be seen from inside the program, so the probe looks at f:
// with the handler kept, boom() is called through an EH region (`invoke' in
// Clang IR, a catch in GCC); with the bypass it is a plain call.
// Clang: $C/bin/clang++ -std=c++26 -stdlib=libc++ -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe -O0 -S -emit-llvm bypass-volatile-read.cpp -o - | grep -E '(call|invoke) .*@_Z4boomv'
// GCC:   $G/bin/g++ -std=c++26 -fcontracts -fcontracts-p3400 -fcontract-evaluation-semantic=observe -O0 -S bypass-volatile-read.cpp -o - | grep -c __cxa_begin_catch
// Control: -fno-contract-bypass-rethrowing-local-handler
#include <contracts>
using std::contracts::contract_violation;
using std::contracts::detection_mode;
volatile int touched = 0;
struct rethrowing_t {
  using assertion_control_object = rethrowing_t;
  void handle_contract_violation(const contract_violation &v) const {
    if (v.detection_mode() == detection_mode::evaluation_exception) {
      touched;   // volatile read: observable
      throw;
    }
  }
};
constexpr rethrowing_t rethrowing{};
bool boom() { throw 42; }
int f(int i) pre<rethrowing>(boom()) { return i; }
