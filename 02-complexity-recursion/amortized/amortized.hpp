#ifndef CPP_ADT_COMPLEXITY_AMORTIZED_HPP
#define CPP_ADT_COMPLEXITY_AMORTIZED_HPP

#include <cstddef>

// Amortized analysis: a sequence of operations may have O(1) average cost
// even when individual operations are occasionally expensive.
//
// Two concrete demonstrations:
//
// 1. Geometric-growth array (like std::vector).
//    Aggregate argument: n push_backs total ≤ 2n copies (sum of 1 + 2 + 4 + …)
//    → O(1) amortized copies per push_back.
//
// 2. Binary counter increment.
//    Each bit at position k is flipped once every 2^k increments.
//    Total flips for n increments = n*(1 + 1/2 + 1/4 + …) < 2n → O(1) amortized.
namespace cppadt::complexity {

// Tracks total element copies incurred by n push_backs into a doubling array.
class GrowthCounter {
 public:
  void push_back() {
    ++pushes_;
    if (pushes_ > capacity_) {
      // Reallocation: copy all current elements into the new buffer.
      total_copies_ += pushes_ - 1;
      capacity_ = capacity_ == 0 ? 1 : capacity_ * 2;
    }
    // (The new element itself is never counted as a "copy" — it's constructed once.)
  }

  std::size_t pushes() const { return pushes_; }
  std::size_t total_copies() const { return total_copies_; }
  // Amortized copies per push ≤ 2 for geometric growth.
  double amortized_copies_per_push() const {
    return pushes_ > 0 ? static_cast<double>(total_copies_) / pushes_ : 0.0;
  }

 private:
  std::size_t pushes_ = 0;
  std::size_t capacity_ = 0;
  std::size_t total_copies_ = 0;
};

// Tracks total bit-flips for n increments of a binary counter.
class BitCounter {
 public:
  void increment() {
    ++increments_;
    unsigned x = value_;
    // Flip trailing 1-bits to 0, then the first 0-bit to 1.
    while (x & 1u) { ++total_flips_; x >>= 1u; }
    ++total_flips_;  // the 0→1 flip
    ++value_;
  }

  unsigned value() const { return value_; }
  std::size_t total_flips() const { return total_flips_; }
  // Amortized flips per increment ≤ 2 (geometric series argument).
  double amortized_flips_per_increment() const {
    return increments_ > 0 ? static_cast<double>(total_flips_) / increments_ : 0.0;
  }

 private:
  unsigned value_ = 0;
  std::size_t increments_ = 0;
  std::size_t total_flips_ = 0;
};

}  // namespace cppadt::complexity
#endif  // CPP_ADT_COMPLEXITY_AMORTIZED_HPP
