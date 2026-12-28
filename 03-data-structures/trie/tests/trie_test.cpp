#include "Trie.hpp"

#include <gtest/gtest.h>

namespace {

using cppadt::Trie;

TEST(Trie, DefaultIsEmpty) {
  Trie t;
  EXPECT_EQ(t.size(), 0u);
  EXPECT_FALSE(t.contains("anything"));
  EXPECT_FALSE(t.starts_with("a"));
}

TEST(Trie, InsertAndContains) {
  Trie t;
  t.insert("cat");
  t.insert("car");
  EXPECT_EQ(t.size(), 2u);
  EXPECT_TRUE(t.contains("cat"));
  EXPECT_TRUE(t.contains("car"));
  EXPECT_FALSE(t.contains("ca"));   // prefix, not a full word
  EXPECT_FALSE(t.contains("cart"));
}

TEST(Trie, PrefixSearch) {
  Trie t;
  t.insert("apple");
  EXPECT_TRUE(t.starts_with("app"));
  EXPECT_TRUE(t.starts_with("apple"));
  EXPECT_FALSE(t.starts_with("apx"));
  EXPECT_FALSE(t.contains("app"));
}

TEST(Trie, DuplicateInsertDoesNotDoubleCount) {
  Trie t;
  t.insert("hello");
  t.insert("hello");
  EXPECT_EQ(t.size(), 1u);
}

TEST(Trie, SharedPrefixes) {
  Trie t;
  for (const char* w : {"a", "ab", "abc", "abcd"}) t.insert(w);
  EXPECT_EQ(t.size(), 4u);
  EXPECT_TRUE(t.contains("a"));
  EXPECT_TRUE(t.contains("abc"));
  EXPECT_TRUE(t.starts_with("abcd"));
  EXPECT_FALSE(t.contains("abcde"));
}

}  // namespace
