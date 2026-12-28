#ifndef CPP_ADT_FUNDAMENTALS_EXCEPTION_SAFETY_HPP
#define CPP_ADT_FUNDAMENTALS_EXCEPTION_SAFETY_HPP

#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

// The three exception-safety guarantees:
//   nothrow (noexcept) — the function never throws.
//   strong            — if it throws, the object's state is unchanged (commit-or-rollback).
//   basic             — if it throws, no resources leak and the object is usable.
//
// The copy-and-swap idiom achieves the strong guarantee for operator=:
//   1. Copy the new state (may throw — original is untouched).
//   2. Swap with *this (noexcept — commit, never fails).
namespace cppadt::fundamentals {

// ── nothrow: marked noexcept, never allowed to propagate ─────────────────────
// swap() MUST be noexcept for the strong guarantee to hold in containers.
template <typename T>
void safe_swap(T& a, T& b) noexcept {
  using std::swap;
  swap(a, b);
}

// ── Helper for testing: throws on copy after 'limit' copies ──────────────────
// Lets us simulate a T whose copy constructor can fail mid-operation.
class BombingCopy {
 public:
  explicit BombingCopy(int id) : id_(id) {}
  BombingCopy(const BombingCopy& o) : id_(o.id_) {
    if (o.id_ == trigger_) throw std::runtime_error("copy bomb");
  }
  BombingCopy(BombingCopy&&) noexcept = default;
  BombingCopy& operator=(const BombingCopy&) = default;
  BombingCopy& operator=(BombingCopy&&) noexcept = default;
  int id() const { return id_; }
  static inline int trigger_ = -1;  // set to an id to make its copy throw

 private:
  int id_;
};

// ── StrongVector<T>: strong guarantee for push_back via copy-and-swap ─────────
// std::vector::push_back has the strong guarantee only if T is nothrow-moveable.
// This wrapper makes the strong guarantee unconditional by always working on a copy.
template <typename T>
class StrongVector {
 public:
  void push_back(const T& value) {
    // Work on a copy of the current data; if the copy throws, *this is unchanged.
    std::vector<T> copy = data_;
    copy.push_back(value);     // may throw — original `data_` unaffected
    data_.swap(copy);          // noexcept commit
  }

  const T& operator[](std::size_t i) const { return data_[i]; }
  std::size_t size() const { return data_.size(); }

 private:
  std::vector<T> data_;
};

// ── Class demonstrating the copy-and-swap idiom for operator= ────────────────
class Buffer {
 public:
  explicit Buffer(std::size_t n) : data_(new int[n]()), size_(n) {}
  ~Buffer() { delete[] data_; }

  Buffer(const Buffer& o) : data_(new int[o.size_]()), size_(o.size_) {
    std::copy(o.data_, o.data_ + o.size_, data_);
  }
  Buffer(Buffer&& o) noexcept : data_(o.data_), size_(o.size_) {
    o.data_ = nullptr;
    o.size_ = 0;
  }
  // Copy-and-swap: takes argument by value (copy already done by the caller).
  // If the copy throws, we never reach the swap — so *this is unchanged.
  Buffer& operator=(Buffer other) noexcept {
    swap(other);  // noexcept commit
    return *this;
  }
  void swap(Buffer& o) noexcept {
    std::swap(data_, o.data_);
    std::swap(size_, o.size_);
  }
  std::size_t size() const { return size_; }
  int& operator[](std::size_t i) { return data_[i]; }

 private:
  int* data_;
  std::size_t size_;
};

}  // namespace cppadt::fundamentals
#endif  // CPP_ADT_FUNDAMENTALS_EXCEPTION_SAFETY_HPP
