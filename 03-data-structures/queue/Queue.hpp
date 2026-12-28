#ifndef CPP_ADT_DATA_STRUCTURES_QUEUE_HPP
#define CPP_ADT_DATA_STRUCTURES_QUEUE_HPP

#include <cstddef>
#include <utility>

#include "SinglyLinkedList.hpp"

namespace cppadt {

// FIFO queue implemented as an adapter over SinglyLinkedList: enqueue appends at the
// tail and dequeue removes from the head, both O(1) thanks to the list's tail pointer.
template <typename T>
class Queue {
 public:
  bool empty() const noexcept { return list_.empty(); }
  std::size_t size() const noexcept { return list_.size(); }

  void enqueue(const T& value) { list_.push_back(value); }
  void enqueue(T&& value) { list_.push_back(std::move(value)); }

  T& front() { return list_.front(); }
  const T& front() const { return list_.front(); }
  T& back() { return list_.back(); }
  const T& back() const { return list_.back(); }

  // Throws std::out_of_range (via SinglyLinkedList) if the queue is empty.
  void dequeue() { list_.pop_front(); }

 private:
  SinglyLinkedList<T> list_;
};

}  // namespace cppadt

#endif  // CPP_ADT_DATA_STRUCTURES_QUEUE_HPP
