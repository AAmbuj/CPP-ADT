#ifndef CPP_ADT_DATA_STRUCTURES_STACK_HPP
#define CPP_ADT_DATA_STRUCTURES_STACK_HPP

#include <cstddef>
#include <utility>

#include "DynamicArray.hpp"

namespace cppadt {

// LIFO stack implemented as an adapter over DynamicArray (like std::stack over a
// container). All operations are amortized O(1) at the back of the array.
template <typename T>
class Stack {
 public:
  bool empty() const noexcept { return data_.empty(); }
  std::size_t size() const noexcept { return data_.size(); }

  void push(const T& value) { data_.push_back(value); }
  void push(T&& value) { data_.push_back(std::move(value)); }

  template <typename... Args>
  T& emplace(Args&&... args) {
    return data_.emplace_back(std::forward<Args>(args)...);
  }

  T& top() { return data_.back(); }
  const T& top() const { return data_.back(); }

  // Throws std::out_of_range (via DynamicArray) if the stack is empty.
  void pop() { data_.pop_back(); }

 private:
  DynamicArray<T> data_;
};

}  // namespace cppadt

#endif  // CPP_ADT_DATA_STRUCTURES_STACK_HPP
