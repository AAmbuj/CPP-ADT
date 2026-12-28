#ifndef CPP_ADT_DATA_STRUCTURES_SINGLY_LINKED_LIST_HPP
#define CPP_ADT_DATA_STRUCTURES_SINGLY_LINKED_LIST_HPP

#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <stdexcept>
#include <utility>

namespace cppadt {

// Singly linked list with head and tail pointers, giving O(1) push_front,
// push_back, and pop_front. Nodes are heap-allocated and owned by the list.
template <typename T>
class SinglyLinkedList {
  struct Node {
    T value;
    Node* next;
    Node(const T& v, Node* n) : value(v), next(n) {}
    Node(T&& v, Node* n) : value(std::move(v)), next(n) {}
  };

 public:
  SinglyLinkedList() = default;

  SinglyLinkedList(std::initializer_list<T> init) {
    for (const T& v : init) push_back(v);
  }

  SinglyLinkedList(const SinglyLinkedList& other) {
    for (Node* cur = other.head_; cur != nullptr; cur = cur->next) push_back(cur->value);
  }

  SinglyLinkedList(SinglyLinkedList&& other) noexcept
      : head_(other.head_), tail_(other.tail_), size_(other.size_) {
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size_ = 0;
  }

  SinglyLinkedList& operator=(const SinglyLinkedList& other) {
    if (this != &other) {
      SinglyLinkedList copy(other);
      swap(copy);
    }
    return *this;
  }

  SinglyLinkedList& operator=(SinglyLinkedList&& other) noexcept {
    if (this != &other) {
      clear();
      head_ = other.head_;
      tail_ = other.tail_;
      size_ = other.size_;
      other.head_ = nullptr;
      other.tail_ = nullptr;
      other.size_ = 0;
    }
    return *this;
  }

  ~SinglyLinkedList() { clear(); }

  bool empty() const noexcept { return size_ == 0; }
  std::size_t size() const noexcept { return size_; }

  T& front() { return head_->value; }
  const T& front() const { return head_->value; }
  T& back() { return tail_->value; }
  const T& back() const { return tail_->value; }

  void push_front(T value) {
    head_ = new Node(std::move(value), head_);
    if (tail_ == nullptr) tail_ = head_;
    ++size_;
  }

  void push_back(T value) {
    Node* node = new Node(std::move(value), nullptr);
    if (tail_ != nullptr) {
      tail_->next = node;
    } else {
      head_ = node;
    }
    tail_ = node;
    ++size_;
  }

  void pop_front() {
    if (head_ == nullptr) throw std::out_of_range("SinglyLinkedList::pop_front: empty");
    Node* old = head_;
    head_ = head_->next;
    if (head_ == nullptr) tail_ = nullptr;
    delete old;
    --size_;
  }

  // Reverse the list in place in O(n) time, O(1) extra space.
  void reverse() noexcept {
    Node* prev = nullptr;
    Node* cur = head_;
    tail_ = head_;
    while (cur != nullptr) {
      Node* next = cur->next;
      cur->next = prev;
      prev = cur;
      cur = next;
    }
    head_ = prev;
  }

  bool contains(const T& value) const {
    for (Node* cur = head_; cur != nullptr; cur = cur->next) {
      if (cur->value == value) return true;
    }
    return false;
  }

  void clear() noexcept {
    while (head_ != nullptr) {
      Node* next = head_->next;
      delete head_;
      head_ = next;
    }
    tail_ = nullptr;
    size_ = 0;
  }

  void swap(SinglyLinkedList& other) noexcept {
    std::swap(head_, other.head_);
    std::swap(tail_, other.tail_);
    std::swap(size_, other.size_);
  }

  class iterator {
   public:
    using value_type = T;
    using reference = T&;
    using pointer = T*;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::forward_iterator_tag;

    explicit iterator(Node* node = nullptr) : node_(node) {}
    reference operator*() const { return node_->value; }
    pointer operator->() const { return &node_->value; }
    iterator& operator++() {
      node_ = node_->next;
      return *this;
    }
    iterator operator++(int) {
      iterator tmp = *this;
      node_ = node_->next;
      return tmp;
    }
    bool operator==(const iterator& other) const { return node_ == other.node_; }
    bool operator!=(const iterator& other) const { return node_ != other.node_; }

   private:
    Node* node_;
  };

  iterator begin() { return iterator(head_); }
  iterator end() { return iterator(nullptr); }

 private:
  Node* head_ = nullptr;
  Node* tail_ = nullptr;
  std::size_t size_ = 0;
};

}  // namespace cppadt

#endif  // CPP_ADT_DATA_STRUCTURES_SINGLY_LINKED_LIST_HPP
