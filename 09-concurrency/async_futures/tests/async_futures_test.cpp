#include "async_futures.hpp"

#include <chrono>
#include <stdexcept>
#include <thread>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::concurrency;

// ── std::async ────────────────────────────────────────────────────────────────
TEST(AsyncFutures, AsyncComputesInBackground) {
  auto f = std::async(std::launch::async, [] { return 6 * 7; });
  EXPECT_EQ(f.get(), 42);
}
TEST(AsyncFutures, AsyncExceptionPropagatesViaFuture) {
  auto f = std::async(std::launch::async, [] -> int {
    throw std::runtime_error("from thread");
  });
  EXPECT_THROW(f.get(), std::runtime_error);
}

// ── std::promise / std::future ────────────────────────────────────────────────
TEST(AsyncFutures, PromiseFutureCommunication) {
  std::promise<int> p;
  std::future<int> f = p.get_future();
  std::thread t([&p] { p.set_value(42); });
  EXPECT_EQ(f.get(), 42);
  t.join();
}
TEST(AsyncFutures, PromiseExceptionPropagates) {
  std::promise<int> p;
  std::future<int> f = p.get_future();
  std::thread t([&p] {
    p.set_exception(std::make_exception_ptr(std::logic_error("oops")));
  });
  EXPECT_THROW(f.get(), std::logic_error);
  t.join();
}

// ── parallel_transform ────────────────────────────────────────────────────────
TEST(AsyncFutures, ParallelTransformPreservesOrder) {
  auto result = parallel_transform<int>({1, 2, 3, 4, 5}, [](int x) { return x * x; });
  EXPECT_EQ(result, (std::vector<int>{1, 4, 9, 16, 25}));
}
TEST(AsyncFutures, ParallelTransformEmpty) {
  auto result = parallel_transform<int>({}, [](int x) { return x; });
  EXPECT_TRUE(result.empty());
}

// ── ThreadPool ────────────────────────────────────────────────────────────────
TEST(AsyncFutures, ThreadPoolBasic) {
  ThreadPool pool(2);
  auto f1 = pool.submit([] { return 6 * 7; });
  auto f2 = pool.submit([] { return 100 - 58; });
  EXPECT_EQ(f1.get(), 42);
  EXPECT_EQ(f2.get(), 42);
}
TEST(AsyncFutures, ThreadPoolMany) {
  ThreadPool pool(3);
  std::vector<std::future<int>> futures;
  for (int i = 0; i < 20; ++i) futures.push_back(pool.submit([i] { return i * i; }));
  for (int i = 0; i < 20; ++i) EXPECT_EQ(futures[i].get(), i * i);
}
TEST(AsyncFutures, ThreadPoolNumWorkers) {
  ThreadPool pool(4);
  EXPECT_EQ(pool.num_workers(), 4u);
}
TEST(AsyncFutures, ThreadPoolExceptionInTask) {
  ThreadPool pool(1);
  auto f = pool.submit([] -> int { throw std::runtime_error("bad task"); });
  EXPECT_THROW(f.get(), std::runtime_error);
}

}  // namespace
