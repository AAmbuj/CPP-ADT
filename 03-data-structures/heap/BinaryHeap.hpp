#ifndef CPP_ADT_DATA_STRUCTURES_BINARY_HEAP_HPP
#define CPP_ADT_DATA_STRUCTURES_BINARY_HEAP_HPP

#include <cstddef>
#include <functional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace cppadt {

// Binary heap backed by a contiguous array. With the default std::less comparator this
// is a max-heap (top() is the greatest element); pass std::greater for a min-heap.
template <typename T, typename Compare = std::less<T>>
class BinaryHeap {
 public:
  BinaryHeap() = default;
  explicit BinaryHeap(Compare cmp) : cmp_(std::move(cmp)) {}

  // Build a heap from existing items in O(n) via bottom-up sift-down.
  explicit BinaryHeap(std::vector<T> items, Compare cmp = Compare{})
      : data_(std::move(items)), cmp_(std::move(cmp)) {
    for (std::ptrdiff_t i = static_cast<std::ptrdiff_t>(data_.size()) / 2 - 1; i >= 0; --i) {
      sift_down(static_cast<std::size_t>(i));
    }
  }

  bool empty() const noexcept { return data_.empty(); }
  std::size_t size() const noexcept { return data_.size(); }
  const T& top() const { return data_.front(); }

  void push(T value) {
    data_.push_back(std::move(value));
    sift_up(data_.size() - 1);
  }

  void pop() {
    if (data_.empty()) throw std::out_of_range("BinaryHeap::pop: empty");
    data_.front() = std::move(data_.back());
    data_.pop_back();
    if (!data_.empty()) sift_down(0);
  }

 private:
  void sift_up(std::size_t i) {
    while (i > 0) {
      std::size_t parent = (i - 1) / 2;
      if (!cmp_(data_[parent], data_[i])) break;
      std::swap(data_[parent], data_[i]);
      i = parent;
    }
  }

  void sift_down(std::size_t i) {
    const std::size_t n = data_.size();
    while (true) {
      std::size_t best = i;
      std::size_t left = 2 * i + 1;
      std::size_t right = 2 * i + 2;
      if (left < n && cmp_(data_[best], data_[left])) best = left;
      if (right < n && cmp_(data_[best], data_[right])) best = right;
      if (best == i) break;
      std::swap(data_[i], data_[best]);
      i = best;
    }
  }

  std::vector<T> data_;
  Compare cmp_{};
};

}  // namespace cppadt

#endif  // CPP_ADT_DATA_STRUCTURES_BINARY_HEAP_HPP
