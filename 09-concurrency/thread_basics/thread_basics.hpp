#ifndef CPP_ADT_CONCURRENCY_THREAD_BASICS_HPP
#define CPP_ADT_CONCURRENCY_THREAD_BASICS_HPP

#include <mutex>
#include <optional>
#include <thread>
#include <vector>

// Fundamentals: creating threads, joining them, and protecting shared state
// with std::mutex + std::lock_guard (RAII lock — released even on exception).
// Key rule: every access to shared data must be guarded by the same mutex.
namespace cppadt::concurrency {

// Thread-safe counter: demonstrates the minimal mutex protection pattern.
class ThreadSafeCounter {
 public:
  void increment() {
    std::lock_guard<std::mutex> lock(mutex_);
    ++count_;
  }
  int get() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return count_;
  }
  void reset() {
    std::lock_guard<std::mutex> lock(mutex_);
    count_ = 0;
  }

 private:
  mutable std::mutex mutex_;
  int count_ = 0;
};

// Spin up n_threads, each calling f exactly n_calls times; join all before returning.
template <typename F>
void run_parallel(int n_threads, int n_calls, F f) {
  std::vector<std::thread> threads;
  threads.reserve(n_threads);
  for (int i = 0; i < n_threads; ++i) {
    threads.emplace_back([f, n_calls] {
      for (int j = 0; j < n_calls; ++j) f();
    });
  }
  for (auto& t : threads) t.join();
}

// Thread-safe stack: shows how a container can be wrapped safely.
// pop() returns std::nullopt on empty instead of throwing, avoiding a TOCTOU window.
template <typename T>
class ThreadSafeStack {
 public:
  void push(T value) {
    std::lock_guard<std::mutex> lock(mutex_);
    data_.push_back(std::move(value));
  }
  std::optional<T> pop() {
    std::lock_guard<std::mutex> lock(mutex_);
    if (data_.empty()) return std::nullopt;
    T val = std::move(data_.back());
    data_.pop_back();
    return val;
  }
  std::size_t size() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return data_.size();
  }
  bool empty() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return data_.empty();
  }

 private:
  mutable std::mutex mutex_;
  std::vector<T> data_;
};

}  // namespace cppadt::concurrency
#endif  // CPP_ADT_CONCURRENCY_THREAD_BASICS_HPP
