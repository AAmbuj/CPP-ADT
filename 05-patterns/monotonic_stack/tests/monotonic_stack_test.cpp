#include "monotonic_stack.hpp"

#include <gtest/gtest.h>

namespace {

using namespace cppadt::patterns;

TEST(MonotonicStack, NextGreaterElement) {
  EXPECT_EQ(next_greater_element({2, 1, 2, 4, 3}),
            (std::vector<int>{4, 2, 4, -1, -1}));
  EXPECT_EQ(next_greater_element({1, 2, 3}), (std::vector<int>{2, 3, -1}));
  EXPECT_EQ(next_greater_element({3, 2, 1}), (std::vector<int>{-1, -1, -1}));
}

TEST(MonotonicStack, DailyTemperatures) {
  EXPECT_EQ(daily_temperatures({73, 74, 75, 71, 69, 72, 76, 73}),
            (std::vector<int>{1, 1, 4, 2, 1, 1, 0, 0}));
  EXPECT_EQ(daily_temperatures({30, 40, 50, 60}), (std::vector<int>{1, 1, 1, 0}));
  EXPECT_EQ(daily_temperatures({30}), (std::vector<int>{0}));
}

TEST(MonotonicStack, LargestRectangleHistogram) {
  EXPECT_EQ(largest_rectangle_histogram({2, 1, 5, 6, 2, 3}), 10);
  EXPECT_EQ(largest_rectangle_histogram({2, 4}), 4);
  EXPECT_EQ(largest_rectangle_histogram({1}), 1);
  EXPECT_EQ(largest_rectangle_histogram({1, 1}), 2);
}

TEST(MonotonicStack, SlidingWindowMaximum) {
  EXPECT_EQ(sliding_window_maximum({1, 3, -1, -3, 5, 3, 6, 7}, 3),
            (std::vector<int>{3, 3, 5, 5, 6, 7}));
  EXPECT_EQ(sliding_window_maximum({1}, 1), (std::vector<int>{1}));
  EXPECT_EQ(sliding_window_maximum({9, 8, 7, 6}, 2), (std::vector<int>{9, 8, 7}));
}

}  // namespace
