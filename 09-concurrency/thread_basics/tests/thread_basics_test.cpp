#include "thread_basics.hpp"

#include <algorithm>
#include <numeric>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::concurrency;

// ── std::thread + join ────────────────────────────────────────────────────────
TEST(ThreadBasics, JoinWaitsForCompletion) {
  bool ran = false;
  std::thread t([&ran] { ran = true; });
  t.join();
  // join() guarantees the thread has finished — reading 'ran' is safe.
  EXPECT_TRUE(ran);
}
TEST(ThreadBasics, MultipleThreadsAllRun) {
  std::atomic<int> count{0};
  std::vector<std::thread> threads;
  for (int i = 0; i < 8; ++i) threads.emplace_back([&count] { count.fetch_add(1); });
  for (auto& t : threads) t.join();
  EXPECT_EQ(count.load(), 8);
}

// ── ThreadSafeCounter: mutex prevents data race on ++count_ ─────────────────
TEST(ThreadBasics, MutexPreventsDataRace) {
  ThreadSafeCounter counter;
  // Without a mutex, concurrent ++ would miss increments; with it the result is exact.
  run_parallel(4, 500, [&counter] { counter.increment(); });
  EXPECT_EQ(counter.get(), 2000);
}
TEST(ThreadBasics, ResetVisibleAcrossThreads) {
  ThreadSafeCounter counter;
  run_parallel(2, 100, [&counter] { counter.increment(); });
  counter.reset();
  EXPECT_EQ(counter.get(), 0);
}

// ── ThreadSafeStack ───────────────────────────────────────────────────────────
TEST(ThreadBasics, StackPushPopConcurrent) {
  ThreadSafeStack<int> stack;
  // 4 threads push 25 items each.
  run_parallel(4, 25, [&stack] {
    static std::atomic<int> src{0};
    stack.push(src.fetch_add(1));
  });
  EXPECT_EQ(stack.size(), 100u);
}
TEST(ThreadBasics, StackPopEmptyReturnsNullopt) {
  ThreadSafeStack<int> stack;
  EXPECT_EQ(stack.pop(), std::nullopt);
  stack.push(42);
  EXPECT_EQ(*stack.pop(), 42);
  EXPECT_EQ(stack.pop(), std::nullopt);
}

// ── lock_guard is RAII: released even on exception ───────────────────────────
TEST(ThreadBasics, LockGuardReleasesOnException) {
  std::mutex m;
  try {
    std::lock_guard<std::mutex> lock(m);
    throw std::runtime_error("test");
  } catch (...) {}
  // If lock_guard didn't release, this try_lock would deadlock.
  EXPECT_TRUE(m.try_lock());
  m.unlock();
}

}  // namespace
