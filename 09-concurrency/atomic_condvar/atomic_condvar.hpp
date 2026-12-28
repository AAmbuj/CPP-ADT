#ifndef CPP_ADT_CONCURRENCY_ATOMIC_CONDVAR_HPP
#define CPP_ADT_CONCURRENCY_ATOMIC_CONDVAR_HPP

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

// std::atomic<T>        — lock-free operations; safe without a mutex.
// std::atomic_flag      — the only guaranteed lock-free type; basis for spin locks.
// std::condition_variable — efficiently blocks a thread until a predicate holds.
//
// Memory order summary:
//   relaxed   — no synchronisation; only atomicity (counter increments).
//   acquire   — no subsequent loads/stores can move before this load.
//   release   — no preceding loads/stores can move after this store.
//   seq_cst   — total order across all seq_cst operations (default; safest).
namespace cppadt::concurrency {

// Demonstrate memory_order_relaxed: atomicity is all we need for a pure counter.
inline int atomic_parallel_sum(int n_threads, int n_per_thread) {
  std::atomic<int> counter{0};
  std::vector<std::thread> threads;
  for (int i = 0; i < n_threads; ++i) {
    threads.emplace_back([&counter, n_per_thread] {
      for (int j = 0; j < n_per_thread; ++j)
        counter.fetch_add(1, std::memory_order_relaxed);
    });
  }
  for (auto& t : threads) t.join();
  return counter.load(std::memory_order_seq_cst);
}

// SpinLock: busy-waits using atomic_flag (guaranteed lock-free, no OS call).
// Efficient for very short critical sections; wastes CPU for long ones.
class SpinLock {
 public:
  void lock() {
    while (flag_.test_and_set(std::memory_order_acquire)) {}
  }
  void unlock() { flag_.clear(std::memory_order_release); }

 private:
  std::atomic_flag flag_ = ATOMIC_FLAG_INIT;
};

// BoundedQueue: producer blocks when full; consumer blocks when empty.
// The condition_variable predicate re-checks on every wakeup, handling spurious ones.
template <typename T>
class BoundedQueue {
 public:
  explicit BoundedQueue(std::size_t max_size) : max_size_(max_size) {}

  void push(T value) {
    std::unique_lock<std::mutex> lock(mutex_);
    not_full_.wait(lock, [this] { return queue_.size() < max_size_; });
    queue_.push(std::move(value));
    not_empty_.notify_one();
  }

  T pop() {
    std::unique_lock<std::mutex> lock(mutex_);
    not_empty_.wait(lock, [this] { return !queue_.empty(); });
    T val = std::move(queue_.front());
    queue_.pop();
    not_full_.notify_one();
    return val;
  }

  std::size_t size() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return queue_.size();
  }
  bool empty() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return queue_.empty();
  }

 private:
  std::queue<T> queue_;
  std::size_t max_size_;
  mutable std::mutex mutex_;
  std::condition_variable not_empty_;
  std::condition_variable not_full_;
};

}  // namespace cppadt::concurrency
#endif  // CPP_ADT_CONCURRENCY_ATOMIC_CONDVAR_HPP
