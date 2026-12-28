#include "fast_slow_pointers.hpp"

#include <vector>

#include <gtest/gtest.h>

namespace {

using cppadt::patterns::ListNode;
using cppadt::patterns::has_cycle;
using cppadt::patterns::cycle_start;
using cppadt::patterns::middle_node;
using cppadt::patterns::is_palindrome;

// RAII helper: stores all nodes for clean deletion even with cycles.
// Deletion walks the vector, not the next-pointers, so cycles are safe.
struct TestList {
  std::vector<ListNode*> nodes;
  ListNode* build(const std::vector<int>& vals) {
    std::size_t base = nodes.size();
    for (int v : vals) nodes.push_back(new ListNode(v));
    for (std::size_t i = base; i + 1 < nodes.size(); ++i) nodes[i]->next = nodes[i + 1];
    return base < nodes.size() ? nodes[base] : nullptr;
  }
  ~TestList() { for (auto* n : nodes) delete n; }
};

TEST(HasCycle, NoLoop) {
  TestList t;
  EXPECT_FALSE(has_cycle(t.build({1, 2, 3, 4})));
  EXPECT_FALSE(has_cycle(nullptr));
}
TEST(HasCycle, WithLoop) {
  TestList t;
  t.build({1, 2, 3, 4, 5});
  t.nodes[4]->next = t.nodes[1];  // 5 → 2
  EXPECT_TRUE(has_cycle(t.nodes[0]));
}

TEST(CycleStart, NoLoop) {
  TestList t;
  EXPECT_EQ(cycle_start(t.build({1, 2, 3})), nullptr);
}
TEST(CycleStart, LoopAtHead) {
  TestList t;
  t.build({1, 2, 3});
  t.nodes[2]->next = t.nodes[0];
  EXPECT_EQ(cycle_start(t.nodes[0]), t.nodes[0]);
}
TEST(CycleStart, LoopMid) {
  TestList t;
  t.build({3, 1, 2, 0});
  t.nodes[3]->next = t.nodes[1];  // 0 → 1
  EXPECT_EQ(cycle_start(t.nodes[0]), t.nodes[1]);
}

TEST(MiddleNode, OddLength) {
  TestList t;
  auto* h = t.build({1, 2, 3, 4, 5});
  EXPECT_EQ(middle_node(h)->val, 3);
}
TEST(MiddleNode, EvenLength) {
  TestList t;
  auto* h = t.build({1, 2, 3, 4});
  EXPECT_EQ(middle_node(h)->val, 3);  // second middle
}
TEST(MiddleNode, SingleNode) {
  TestList t;
  auto* h = t.build({42});
  EXPECT_EQ(middle_node(h)->val, 42);
}

TEST(IsPalindrome, Palindromes) {
  TestList t;
  EXPECT_TRUE(is_palindrome(t.build({1})));
  EXPECT_TRUE(is_palindrome(t.build({1, 2, 2, 1})));
  EXPECT_TRUE(is_palindrome(t.build({1, 2, 3, 2, 1})));
  EXPECT_FALSE(is_palindrome(t.build({1, 2, 3})));
}
TEST(IsPalindrome, ListUnchangedAfterCheck) {
  TestList t;
  auto* h = t.build({1, 2, 3, 2, 1});
  is_palindrome(h);
  int expected[] = {1, 2, 3, 2, 1};
  int i = 0;
  for (ListNode* cur = h; cur; cur = cur->next) EXPECT_EQ(cur->val, expected[i++]);
}

}  // namespace
