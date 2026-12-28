#ifndef CPP_ADT_CONCURRENCY_ASYNC_FUTURES_HPP
#define CPP_ADT_CONCURRENCY_ASYNC_FUTURES_HPP

#include <condition_variable>
#include <functional>
#include <future>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

// std::future / std::promise — pass a result between threads without polling.
// std::async                 — fire-and-forget thread returning a future.
// std::packaged_task         — wrap any callable for deferred execution via a future.
// ThreadPool                 — pre-spawned workers drain a task queue.
namespace cppadt::concurrency {

// Apply f to each element in a separate async thread; collect results in order.
template <typename T, typename F>
std::vector<T> parallel_transform(const std::vector<T>& input, F f) {
  std::vector<std::future<T>> futures;
  futures.reserve(input.size());
  for (const T& x : input)
    futures.push_back(std::async(std::launch::async, f, x));
  std::vector<T> result;
  result.reserve(futures.size());
  for (auto& fut : futures) result.push_back(fut.get());
  return result;
}

// ThreadPool: fixed number of pre-spawned workers; callers submit lambdas and
// get back a std::future for the return value.
class ThreadPool {
 public:
  explicit ThreadPool(std::size_t n_threads) {
    for (std::size_t i = 0; i < n_threads; ++i) {
      workers_.emplace_back([this] {
        while (true) {
          std::function<void()> task;
          {
            std::unique_lock<std::mutex> lock(mutex_);
            cv_.wait(lock, [this] { return stop_ || !tasks_.empty(); });
            if (stop_ && tasks_.empty()) return;
            task = std::move(tasks_.front());
            tasks_.pop();
          }
          task();
        }
      });
    }
  }

  ~ThreadPool() {
    {
      std::lock_guard<std::mutex> lock(mutex_);
      stop_ = true;
    }
    cv_.notify_all();
    for (auto& w : workers_) w.join();
  }

  // Submit a zero-argument callable; returns a future for its result.
  // Callers bind arguments themselves: pool.submit([x]{ return f(x); })
  template <typename F>
  auto submit(F f) -> std::future<std::invoke_result_t<F>> {
    using Ret = std::invoke_result_t<F>;
    auto task = std::make_shared<std::packaged_task<Ret()>>(std::move(f));
    std::future<Ret> future = task->get_future();
    {
      std::lock_guard<std::mutex> lock(mutex_);
      tasks_.emplace([task] { (*task)(); });
    }
    cv_.notify_one();
    return future;
  }

  std::size_t num_workers() const { return workers_.size(); }

 private:
  std::vector<std::thread> workers_;
  std::queue<std::function<void()>> tasks_;
  std::mutex mutex_;
  std::condition_variable cv_;
  bool stop_ = false;
};

}  // namespace cppadt::concurrency
#endif  // CPP_ADT_CONCURRENCY_ASYNC_FUTURES_HPP
