#include "HashMap.hpp"

#include <cstddef>
#include <string>

#include <gtest/gtest.h>

namespace {

using cppadt::HashMap;

// Forces every key into the same bucket to exercise collision handling.
struct ConstantHash {
  std::size_t operator()(int) const { return 0; }
};

TEST(HashMap, DefaultIsEmpty) {
  HashMap<int, int> m;
  EXPECT_TRUE(m.empty());
  EXPECT_EQ(m.size(), 0u);
  EXPECT_FALSE(m.contains(1));
}

TEST(HashMap, InsertFindOverwrite) {
  HashMap<std::string, int> m;
  m.insert("a", 1);
  m.insert("b", 2);
  EXPECT_EQ(m.size(), 2u);
  ASSERT_NE(m.find("a"), nullptr);
  EXPECT_EQ(*m.find("a"), 1);
  m.insert("a", 42);  // overwrite, not a new entry
  EXPECT_EQ(m.size(), 2u);
  EXPECT_EQ(*m.find("a"), 42);
}

TEST(HashMap, SubscriptDefaultConstructs) {
  HashMap<std::string, int> m;
  EXPECT_EQ(m["missing"], 0);
  EXPECT_EQ(m.size(), 1u);
  m["missing"] += 5;
  EXPECT_EQ(m["missing"], 5);
}

TEST(HashMap, Erase) {
  HashMap<int, int> m;
  m.insert(1, 10);
  m.insert(2, 20);
  EXPECT_TRUE(m.erase(1));
  EXPECT_FALSE(m.contains(1));
  EXPECT_EQ(m.size(), 1u);
  EXPECT_FALSE(m.erase(1));  // already gone
}

TEST(HashMap, HandlesCollisions) {
  HashMap<int, int, ConstantHash> m;  // all keys collide in bucket 0
  for (int i = 0; i < 50; ++i) m.insert(i, i * i);
  EXPECT_EQ(m.size(), 50u);
  for (int i = 0; i < 50; ++i) {
    ASSERT_NE(m.find(i), nullptr);
    EXPECT_EQ(*m.find(i), i * i);
  }
  EXPECT_TRUE(m.erase(25));
  EXPECT_FALSE(m.contains(25));
}

TEST(HashMap, RehashGrowsAndPreservesEntries) {
  HashMap<int, int> m;
  const std::size_t start_buckets = m.bucket_count();
  for (int i = 0; i < 1000; ++i) m.insert(i, i);
  EXPECT_GT(m.bucket_count(), start_buckets);
  EXPECT_LE(m.load_factor(), 0.75);
  for (int i = 0; i < 1000; ++i) {
    ASSERT_NE(m.find(i), nullptr);
    EXPECT_EQ(*m.find(i), i);
  }
}

}  // namespace
