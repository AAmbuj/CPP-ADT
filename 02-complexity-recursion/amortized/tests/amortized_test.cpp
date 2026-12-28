#include "amortized.hpp"

#include <cmath>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::complexity;

// ── GrowthCounter: amortized O(1) push_back ───────────────────────────────────

// After n push_backs, total copies ≤ 2n (geometric sum: n/2 + n/4 + … < n).
TEST(Amortized, GrowthCounterTotalCopiesBoundedBy2n) {
  GrowthCounter gc;
  for (int n = 1; n <= 1024; ++n) {
    gc.push_back();
    EXPECT_LE(gc.total_copies(), 2 * gc.pushes())
        << "after " << n << " push_backs";
  }
}
TEST(Amortized, GrowthCounterAmortizedCostBelow2) {
  GrowthCounter gc;
  for (int i = 0; i < 10000; ++i) gc.push_back();
  EXPECT_LT(gc.amortized_copies_per_push(), 2.0);
}
TEST(Amortized, GrowthCounterExactCopiesAtPowerOf2) {
  // After exactly 2^k push_backs, total copies = 2^k - 1 (sum of geometric series).
  GrowthCounter gc;
  for (int i = 0; i < 8; ++i) gc.push_back();
  EXPECT_EQ(gc.total_copies(), 7u);   // 1+2+4 = 7 = 2^3 - 1 for k=3 doublings
  EXPECT_EQ(gc.pushes(), 8u);
}

// ── BitCounter: amortized O(1) increment ─────────────────────────────────────

// After n increments, total bit-flips = sum over positions of n/2^k < 2n.
TEST(Amortized, BitCounterTotalFlipsBoundedBy2n) {
  BitCounter bc;
  for (int n = 1; n <= 1024; ++n) {
    bc.increment();
    EXPECT_LE(bc.total_flips(), 2 * static_cast<std::size_t>(n))
        << "after " << n << " increments";
  }
}
TEST(Amortized, BitCounterAmortizedFlipsBelow2) {
  BitCounter bc;
  for (int i = 0; i < 10000; ++i) bc.increment();
  EXPECT_LT(bc.amortized_flips_per_increment(), 2.0);
}
TEST(Amortized, BitCounterValueCorrect) {
  BitCounter bc;
  for (int i = 0; i < 255; ++i) bc.increment();
  EXPECT_EQ(bc.value(), 255u);
}
TEST(Amortized, BitCounterSingleIncrementFlips) {
  // Incrementing from 0b0111 (7) to 0b1000 (8) flips 4 bits: 4 flips.
  BitCounter bc;
  for (int i = 0; i < 7; ++i) bc.increment();
  std::size_t flips_before = bc.total_flips();
  bc.increment();  // 0111 → 1000
  EXPECT_EQ(bc.total_flips() - flips_before, 4u);
}

}  // namespace
