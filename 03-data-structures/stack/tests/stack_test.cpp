#include "Stack.hpp"

#include <string>

#include <gtest/gtest.h>

namespace {

using cppadt::Stack;

TEST(Stack, DefaultIsEmpty) {
  Stack<int> s;
  EXPECT_TRUE(s.empty());
  EXPECT_EQ(s.size(), 0u);
}

TEST(Stack, PushTopPopIsLifo) {
  Stack<int> s;
  s.push(1);
  s.push(2);
  s.push(3);
  EXPECT_EQ(s.size(), 3u);
  EXPECT_EQ(s.top(), 3);
  s.pop();
  EXPECT_EQ(s.top(), 2);
  s.pop();
  EXPECT_EQ(s.top(), 1);
}

TEST(Stack, PopOnEmptyThrows) {
  Stack<int> s;
  EXPECT_THROW(s.pop(), std::out_of_range);
}

TEST(Stack, Emplace) {
  Stack<std::string> s;
  s.emplace(3, 'a');
  EXPECT_EQ(s.top(), "aaa");
}

TEST(Stack, TopReflectsMutations) {
  Stack<int> s;
  s.push(10);
  s.top() = 42;
  EXPECT_EQ(s.top(), 42);
}

}  // namespace
