#include "LFUCache.hpp"

#include <stdexcept>

#include <gtest/gtest.h>

namespace {

using cppadt::lld::LFUCache;

TEST(LFUCache, GetOnEmptyReturnsMinusOne) {
  LFUCache c(2);
  EXPECT_EQ(c.get(1), -1);
}

TEST(LFUCache, BasicPutGet) {
  LFUCache c(2);
  c.put(1, 1);
  c.put(2, 2);
  EXPECT_EQ(c.get(1), 1);
}

TEST(LFUCache, EvictsLFUThenLRU) {
  // key 1 and 2 both have freq=1; insert 3 → evict 2 (LRU among freq-1)
  LFUCache c(2);
  c.put(1, 1);
  c.put(2, 2);
  c.get(1);    // freq(1)=2, freq(2)=1
  c.put(3, 3); // evicts key 2 (min-freq=1, LRU is 2)
  EXPECT_EQ(c.get(2), -1);
  EXPECT_EQ(c.get(1), 1);
  EXPECT_EQ(c.get(3), 3);
}

TEST(LFUCache, LeetCode460Example) {
  // Direct from LeetCode 460.
  LFUCache c(2);
  c.put(1, 1);
  c.put(2, 2);
  EXPECT_EQ(c.get(1), 1);
  c.put(3, 3);            // evicts 2 (freq=1, LRU)
  EXPECT_EQ(c.get(2), -1);
  EXPECT_EQ(c.get(3), 3);
  c.put(4, 4);            // evicts 1 (freq=2 vs 3's freq=2, but 1 is LRU)
  EXPECT_EQ(c.get(1), -1);
  EXPECT_EQ(c.get(3), 3);
  EXPECT_EQ(c.get(4), 4);
}

TEST(LFUCache, UpdateExistingKey) {
  LFUCache c(2);
  c.put(1, 1);
  c.put(1, 2);  // update, freq(1) becomes 2
  EXPECT_EQ(c.get(1), 2);
}

TEST(LFUCache, InvalidCapacityThrows) {
  EXPECT_THROW(LFUCache(0), std::invalid_argument);
}

}  // namespace
