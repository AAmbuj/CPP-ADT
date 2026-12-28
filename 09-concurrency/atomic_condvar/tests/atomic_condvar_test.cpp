#include "atomic_condvar.hpp"

#include <thread>
#include <vector>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::concurrency;

// ── std::atomic: lock-free exact counting ─────────────────────────────────────
TEST(AtomicCondvar, AtomicSumIsExact) {
  // Without atomics, concurrent ++ would be a data race with undefined result.
  EXPECT_EQ(atomic_parallel_sum(4, 500), 2000);
}
TEST(AtomicCondvar, AtomicLoadStoreRoundTrip) {
  std::atomic<int> x{0};
  x.store(42, std::memory_order_release);
  EXPECT_EQ(x.load(std::memory_order_acquire), 42);
}
TEST(AtomicCondvar, CompareExchangeWeakLoopPattern) {
  // CAS loop: the canonical lock-free increment when fetch_add isn't available.
  std::atomic<int> val{0};
  std::vector<std::thread> threads;
  for (int i = 0; i < 4; ++i) {
    threads.emplace_back([&val] {
      for (int j = 0; j < 250; ++j) {
        int expected = val.load(std::memory_order_relaxed);
        while (!val.compare_exchange_weak(expected, expected + 1,
                                           std::memory_order_release,
                                           std::memory_order_relaxed)) {}
      }
    });
  }
  for (auto& t : threads) t.join();
  EXPECT_EQ(val.load(), 1000);
}

// ── SpinLock ───────────────────────────────────────────────────────────────────
TEST(AtomicCondvar, SpinLockProtectsCounter) {
  SpinLock lock;
  int counter = 0;
  std::vector<std::thread> threads;
  for (int i = 0; i < 4; ++i) {
    threads.emplace_back([&lock, &counter] {
      for (int j = 0; j < 250; ++j) {
        lock.lock();
        ++counter;
        lock.unlock();
      }
    });
  }
  for (auto& t : threads) t.join();
  EXPECT_EQ(counter, 1000);
}

// ── BoundedQueue: condition_variable producer/consumer ───────────────────────
TEST(AtomicCondvar, BoundedQueueDeliverAllItems) {
  BoundedQueue<int> queue(3);  // capacity = 3 forces blocking when full
  // Producer pushes 0..9; consumer pops all and sums them.
  std::thread producer([&queue] {
    for (int i = 0; i < 10; ++i) queue.push(i);
  });
  int sum = 0;
  std::thread consumer([&queue, &sum] {
    for (int i = 0; i < 10; ++i) sum += queue.pop();
  });
  producer.join();
  consumer.join();
  // join() provides happens-before: reading sum here is safe.
  EXPECT_EQ(sum, 45);  // 0+1+…+9
}
TEST(AtomicCondvar, BoundedQueueRespectsBound) {
  BoundedQueue<int> queue(2);
  queue.push(1);
  queue.push(2);
  // The queue is full. A third push would block — test that pop makes room.
  std::thread t([&queue] { queue.push(3); });
  EXPECT_EQ(queue.pop(), 1);  // frees a slot
  t.join();
  EXPECT_EQ(queue.size(), 2u);
}

}  // namespace
