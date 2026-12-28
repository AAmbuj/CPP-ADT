#ifndef CPP_ADT_DATA_STRUCTURES_DYNAMIC_ARRAY_HPP
#define CPP_ADT_DATA_STRUCTURES_DYNAMIC_ARRAY_HPP

#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <utility>

namespace cppadt {

// Contiguous, automatically-resizing array: a teaching reimplementation of
// std::vector. Storage is allocated raw and elements are constructed in place,
// so capacity (allocated slots) is tracked separately from size (live elements).
template <typename T>
class DynamicArray {
 public:
  using value_type = T;
  using size_type = std::size_t;
  using iterator = T*;
  using const_iterator = const T*;

  DynamicArray() = default;

  DynamicArray(std::initializer_list<T> init) {
    reserve(init.size());
    for (const T& value : init) push_back(value);
  }

  DynamicArray(const DynamicArray& other) {
    reserve(other.size_);
    for (size_type i = 0; i < other.size_; ++i) {
      new (data_ + i) T(other.data_[i]);
    }
    size_ = other.size_;
  }

  DynamicArray(DynamicArray&& other) noexcept
      : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
    other.data_ = nullptr;
    other.size_ = 0;
    other.capacity_ = 0;
  }

  DynamicArray& operator=(const DynamicArray& other) {
    if (this != &other) {
      DynamicArray copy(other);
      swap(copy);
    }
    return *this;
  }

  DynamicArray& operator=(DynamicArray&& other) noexcept {
    if (this != &other) {
      destroy_and_free();
      data_ = other.data_;
      size_ = other.size_;
      capacity_ = other.capacity_;
      other.data_ = nullptr;
      other.size_ = 0;
      other.capacity_ = 0;
    }
    return *this;
  }

  ~DynamicArray() { destroy_and_free(); }

  // --- capacity ---------------------------------------------------------
  size_type size() const noexcept { return size_; }
  size_type capacity() const noexcept { return capacity_; }
  bool empty() const noexcept { return size_ == 0; }

  void reserve(size_type new_capacity) {
    if (new_capacity <= capacity_) return;
    T* new_data = static_cast<T*>(::operator new(new_capacity * sizeof(T)));
    for (size_type i = 0; i < size_; ++i) {
      new (new_data + i) T(std::move_if_noexcept(data_[i]));
    }
    for (size_type i = 0; i < size_; ++i) data_[i].~T();
    ::operator delete(data_);
    data_ = new_data;
    capacity_ = new_capacity;
  }

  // --- element access ---------------------------------------------------
  T& operator[](size_type index) noexcept { return data_[index]; }
  const T& operator[](size_type index) const noexcept { return data_[index]; }

  T& at(size_type index) {
    if (index >= size_) throw std::out_of_range("DynamicArray::at: index out of range");
    return data_[index];
  }
  const T& at(size_type index) const {
    if (index >= size_) throw std::out_of_range("DynamicArray::at: index out of range");
    return data_[index];
  }

  T& front() noexcept { return data_[0]; }
  const T& front() const noexcept { return data_[0]; }
  T& back() noexcept { return data_[size_ - 1]; }
  const T& back() const noexcept { return data_[size_ - 1]; }

  // --- modifiers --------------------------------------------------------
  void push_back(const T& value) { emplace_back(value); }
  void push_back(T&& value) { emplace_back(std::move(value)); }

  template <typename... Args>
  T& emplace_back(Args&&... args) {
    if (size_ == capacity_) reserve(capacity_ == 0 ? 1 : capacity_ * 2);
    T* slot = data_ + size_;
    new (slot) T(std::forward<Args>(args)...);
    ++size_;
    return *slot;
  }

  void pop_back() {
    if (size_ == 0) throw std::out_of_range("DynamicArray::pop_back: empty");
    --size_;
    data_[size_].~T();
  }

  void clear() noexcept {
    for (size_type i = 0; i < size_; ++i) data_[i].~T();
    size_ = 0;
  }

  void swap(DynamicArray& other) noexcept {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
  }

  // --- iterators --------------------------------------------------------
  iterator begin() noexcept { return data_; }
  iterator end() noexcept { return data_ + size_; }
  const_iterator begin() const noexcept { return data_; }
  const_iterator end() const noexcept { return data_ + size_; }

 private:
  void destroy_and_free() noexcept {
    clear();
    ::operator delete(data_);
    data_ = nullptr;
    capacity_ = 0;
  }

  T* data_ = nullptr;
  size_type size_ = 0;
  size_type capacity_ = 0;
};

}  // namespace cppadt

#endif  // CPP_ADT_DATA_STRUCTURES_DYNAMIC_ARRAY_HPP
