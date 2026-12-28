#ifndef CPP_ADT_DATA_STRUCTURES_DOUBLY_LINKED_LIST_HPP
#define CPP_ADT_DATA_STRUCTURES_DOUBLY_LINKED_LIST_HPP

#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <stdexcept>
#include <utility>

namespace cppadt {

// Doubly linked list: each node points to both its neighbours, so push/pop at BOTH
// ends is O(1). This is the natural backing store for a deque.
template <typename T>
class DoublyLinkedList {
  struct Node {
    T value;
    Node* prev;
    Node* next;
    Node(const T& v, Node* p, Node* n) : value(v), prev(p), next(n) {}
    Node(T&& v, Node* p, Node* n) : value(std::move(v)), prev(p), next(n) {}
  };

 public:
  DoublyLinkedList() = default;

  DoublyLinkedList(std::initializer_list<T> init) {
    for (const T& v : init) push_back(v);
  }

  DoublyLinkedList(const DoublyLinkedList& other) {
    for (Node* cur = other.head_; cur != nullptr; cur = cur->next) push_back(cur->value);
  }

  DoublyLinkedList(DoublyLinkedList&& other) noexcept
      : head_(other.head_), tail_(other.tail_), size_(other.size_) {
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.size_ = 0;
  }

  DoublyLinkedList& operator=(const DoublyLinkedList& other) {
    if (this != &other) {
      DoublyLinkedList copy(other);
      swap(copy);
    }
    return *this;
  }

  DoublyLinkedList& operator=(DoublyLinkedList&& other) noexcept {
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

  ~DoublyLinkedList() { clear(); }

  bool empty() const noexcept { return size_ == 0; }
  std::size_t size() const noexcept { return size_; }

  T& front() { return head_->value; }
  const T& front() const { return head_->value; }
  T& back() { return tail_->value; }
  const T& back() const { return tail_->value; }

  void push_front(T value) {
    Node* node = new Node(std::move(value), nullptr, head_);
    if (head_ != nullptr) {
      head_->prev = node;
    } else {
      tail_ = node;
    }
    head_ = node;
    ++size_;
  }

  void push_back(T value) {
    Node* node = new Node(std::move(value), tail_, nullptr);
    if (tail_ != nullptr) {
      tail_->next = node;
    } else {
      head_ = node;
    }
    tail_ = node;
    ++size_;
  }

  void pop_front() {
    if (head_ == nullptr) throw std::out_of_range("DoublyLinkedList::pop_front: empty");
    Node* old = head_;
    head_ = head_->next;
    if (head_ != nullptr) {
      head_->prev = nullptr;
    } else {
      tail_ = nullptr;
    }
    delete old;
    --size_;
  }

  void pop_back() {
    if (tail_ == nullptr) throw std::out_of_range("DoublyLinkedList::pop_back: empty");
    Node* old = tail_;
    tail_ = tail_->prev;
    if (tail_ != nullptr) {
      tail_->next = nullptr;
    } else {
      head_ = nullptr;
    }
    delete old;
    --size_;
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

  void swap(DoublyLinkedList& other) noexcept {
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
    using iterator_category = std::bidirectional_iterator_tag;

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
    iterator& operator--() {
      node_ = node_->prev;
      return *this;
    }
    iterator operator--(int) {
      iterator tmp = *this;
      node_ = node_->prev;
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

#endif  // CPP_ADT_DATA_STRUCTURES_DOUBLY_LINKED_LIST_HPP
