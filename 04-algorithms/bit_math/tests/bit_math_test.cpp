#include "bit_math.hpp"

#include <algorithm>

#include <gtest/gtest.h>

namespace {

namespace bm = cppadt::bit_math;

TEST(BitTricks, IsPowerOfTwo) {
  EXPECT_TRUE(bm::is_power_of_two(1));
  EXPECT_TRUE(bm::is_power_of_two(64));
  EXPECT_FALSE(bm::is_power_of_two(0));
  EXPECT_FALSE(bm::is_power_of_two(6));
}

TEST(BitTricks, CountBits) {
  EXPECT_EQ(bm::count_bits(0b0), 0u);
  EXPECT_EQ(bm::count_bits(0b1011), 3u);
  EXPECT_EQ(bm::count_bits(0xFFFFFFFF), 32u);
}

TEST(BitTricks, SingleNumber) {
  EXPECT_EQ(bm::single_number({2, 2, 3, 4, 4}), 3);
  EXPECT_EQ(bm::single_number({1}), 1);
}

TEST(BitTricks, TwoSingleNumbers) {
  auto [x, y] = bm::two_single_numbers({1, 2, 1, 3, 2, 5});
  std::pair<int,int> res = {std::min(x,y), std::max(x,y)};
  EXPECT_EQ(res, std::make_pair(3, 5));
}

TEST(NumberTheory, GcdLcm) {
  EXPECT_EQ(bm::gcd(12, 8), 4LL);
  EXPECT_EQ(bm::gcd(7, 0), 7LL);
  EXPECT_EQ(bm::lcm(4, 6), 12LL);
  EXPECT_EQ(bm::lcm(3, 7), 21LL);
}

TEST(NumberTheory, PowMod) {
  EXPECT_EQ(bm::pow_mod(2, 10, 1000), 24LL);  // 1024 % 1000
  EXPECT_EQ(bm::pow_mod(2, 0, 7), 1LL);
  EXPECT_EQ(bm::pow_mod(3, 4, 5), 1LL);       // 81 % 5
}

TEST(NumberTheory, Sieve) {
  auto p = bm::sieve(30);
  EXPECT_EQ(p, (std::vector<int>{2,3,5,7,11,13,17,19,23,29}));
  EXPECT_TRUE(bm::sieve(1).empty());
}

}  // namespace
