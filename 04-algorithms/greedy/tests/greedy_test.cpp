#include "greedy.hpp"

#include <gtest/gtest.h>

namespace {

using namespace cppadt::algorithms;

TEST(Greedy, CanJump) {
  EXPECT_TRUE(can_jump({2, 3, 1, 1, 4}));
  EXPECT_FALSE(can_jump({3, 2, 1, 0, 4}));
  EXPECT_TRUE(can_jump({0}));
  EXPECT_TRUE(can_jump({1, 0}));
}

TEST(Greedy, MinJumps) {
  EXPECT_EQ(min_jumps({2, 3, 1, 1, 4}), 2);
  EXPECT_EQ(min_jumps({2, 3, 0, 1, 4}), 2);
  EXPECT_EQ(min_jumps({1}), 0);
  EXPECT_EQ(min_jumps({1, 1, 1, 1}), 3);
}

TEST(Greedy, GasStation) {
  EXPECT_EQ(gas_station({1, 2, 3, 4, 5}, {3, 4, 5, 1, 2}), 3);
  EXPECT_EQ(gas_station({2, 3, 4}, {3, 4, 3}), -1);
  EXPECT_EQ(gas_station({5}, {4}), 0);
}

TEST(Greedy, MinRopeCost) {
  EXPECT_EQ(min_rope_cost({4, 3, 2, 6}), 29);  // combine 2+3=5, 4+5=9, 6+9=15 → 5+9+15=29
  EXPECT_EQ(min_rope_cost({1, 2, 3}), 9);       // (1+2)=3, 3+3=6 → 3+6=9
  EXPECT_EQ(min_rope_cost({5}), 0);             // single rope, no cost
}

TEST(Greedy, TaskScheduler) {
  EXPECT_EQ(task_scheduler({'A','A','A','B','B','B'}, 2), 8);
  EXPECT_EQ(task_scheduler({'A','A','A','B','B','B'}, 0), 6);
  EXPECT_EQ(task_scheduler({'A','A','A','A','A','A','B','C','D','E','F','G'}, 2), 16);
}

}  // namespace
