#include "greedy_intervals.hpp"

#include <gtest/gtest.h>

namespace {

using namespace cppadt::patterns;
using P = std::pair<int, int>;

TEST(GreedyIntervals, MaxNonOverlapping) {
  EXPECT_EQ(max_non_overlapping({{1,2},{2,3},{3,4},{1,3}}), 3);
  EXPECT_EQ(max_non_overlapping({{1,2},{1,2},{1,2}}), 1);
  EXPECT_EQ(max_non_overlapping({{1,2},{2,3}}), 2);
}

TEST(GreedyIntervals, MinMeetingRooms) {
  EXPECT_EQ(min_meeting_rooms({{0,30},{5,10},{15,20}}), 2);
  EXPECT_EQ(min_meeting_rooms({{7,10},{2,4}}), 1);
  EXPECT_EQ(min_meeting_rooms({{1,5},{1,5},{1,5}}), 3);
}

TEST(GreedyIntervals, MergeIntervals) {
  EXPECT_EQ(merge_intervals({{1,3},{2,6},{8,10},{15,18}}),
            (std::vector<P>{{1,6},{8,10},{15,18}}));
  EXPECT_EQ(merge_intervals({{1,4},{4,5}}), (std::vector<P>{{1,5}}));
  EXPECT_EQ(merge_intervals({{1,4},{2,3}}), (std::vector<P>{{1,4}}));
  EXPECT_TRUE(merge_intervals({}).empty());
}

TEST(GreedyIntervals, MinArrows) {
  EXPECT_EQ(min_arrows({{10,16},{2,8},{1,6},{7,12}}), 2);
  EXPECT_EQ(min_arrows({{1,2},{3,4},{5,6},{7,8}}), 4);
  EXPECT_EQ(min_arrows({{1,2},{2,3},{3,4},{4,5}}), 2);
}

}  // namespace
