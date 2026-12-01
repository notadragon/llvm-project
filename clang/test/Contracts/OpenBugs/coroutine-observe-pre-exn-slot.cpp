// RUN: %clangxx -std=c++26 -fcontracts -fcontract-evaluation-semantic=observe -O0 %s %libcxx_flags -o %t && %t
// REQUIRES: contracts-libcxx, native
// XFAIL: *

// WATCH (CLANG-934 in this fork's open-issues/).  Under observe at -O0, a
// coroutine whose precondition can throw (so the ramp has a landing pad
// before the coroutine state is allocated) and whose initial await_resume
// can throw spills the function's exception slot into the coroutine frame
// at llvm.coro.begin.  If the promise constructor then throws, the landing
// pad stores the exception into the frame's copy, but the final resume
// reloads the ramp's own, stale slot: _Unwind_Resume receives garbage and
// the program crashes.  enforce, quick_enforce, ignore and -O1 do not crash.
// scribble_stack makes the stale value deterministic.  When the exception
// reaches the caller's handler, this XFAIL becomes an XPASS, the signal to
// close the bug.

#include <coroutine>

bool throw_in_promise = false;
bool throw_in_check = false;

void may_throw() {
  if (throw_in_check)
    throw 2;
}

bool check() {
  if (throw_in_check)
    throw 1;
  return true;
}

struct Param {
  Param() {}
  Param(Param &&) {}
  ~Param() {}
};

struct Task {
  struct promise_type {
    promise_type() {
      if (throw_in_promise)
        throw 42;
    }
    Task get_return_object() {
      return Task(std::coroutine_handle<promise_type>::from_promise(*this));
    }
    struct InitialAwaiter {
      bool await_ready() { return false; }
      void await_suspend(std::coroutine_handle<>) {}
      void await_resume() { may_throw(); }
    };
    InitialAwaiter initial_suspend() { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() {}
  };
  std::coroutine_handle<promise_type> h;
  explicit Task(std::coroutine_handle<promise_type> h) : h(h) {}
  ~Task() {
    if (h)
      h.destroy();
  }
};

Task lazy(Param p) pre(check()) { co_await std::suspend_always{}; }

__attribute__((noinline)) void scribble_stack() {
  volatile char buf[4096];
  for (int i = 0; i < 4096; ++i)
    buf[i] = (char)0xA5;
}

__attribute__((noinline)) int run() {
  try {
    Task t = lazy(Param());
  } catch (int) {
    return 0;
  }
  return 1;
}

int main() {
  throw_in_promise = true;
  scribble_stack();
  return run();
}
