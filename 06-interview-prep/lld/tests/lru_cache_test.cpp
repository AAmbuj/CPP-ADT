#include "LRUCache.hpp"

#include <stdexcept>

#include <gtest/gtest.h>

namespace {

using cppadt::lld::LRUCache;

TEST(LRUCache, GetOnEmptyReturnsMinusOne) {
  LRUCache c(2);
  EXPECT_EQ(c.get(1), -1);
}

TEST(LRUCache, PutAndGet) {
  LRUCache c(2);
  c.put(1, 1);
  c.put(2, 2);
  EXPECT_EQ(c.get(1), 1);
  EXPECT_EQ(c.get(2), 2);
}

TEST(LRUCache, EvictsLRUEntry) {
  LRUCache c(2);
  c.put(1, 1);
  c.put(2, 2);
  c.get(1);    // 1 is now MRU; 2 is LRU
  c.put(3, 3); // evicts 2
  EXPECT_EQ(c.get(2), -1);
  EXPECT_EQ(c.get(1), 1);
  EXPECT_EQ(c.get(3), 3);
}

TEST(LRUCache, UpdateExistingKeyNoEviction) {
  LRUCache c(2);
  c.put(1, 1);
  c.put(2, 2);
  c.put(1, 10);  // update, not insert
  EXPECT_EQ(c.size(), 2);
  EXPECT_EQ(c.get(1), 10);
}

TEST(LRUCache, LeetCode146Example) {
  // Example directly from LeetCode problem 146.
  LRUCache c(2);
  c.put(1, 1);
  c.put(2, 2);
  EXPECT_EQ(c.get(1), 1);
  c.put(3, 3);   // evicts key 2
  EXPECT_EQ(c.get(2), -1);
  c.put(4, 4);   // evicts key 1
  EXPECT_EQ(c.get(1), -1);
  EXPECT_EQ(c.get(3), 3);
  EXPECT_EQ(c.get(4), 4);
}

TEST(LRUCache, InvalidCapacityThrows) {
  EXPECT_THROW(LRUCache(0), std::invalid_argument);
  EXPECT_THROW(LRUCache(-1), std::invalid_argument);
}

}  // namespace
