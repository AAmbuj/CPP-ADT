#ifndef CPP_ADT_PATTERNS_GREEDY_INTERVALS_HPP
#define CPP_ADT_PATTERNS_GREEDY_INTERVALS_HPP

#include <algorithm>
#include <climits>
#include <queue>
#include <utility>
#include <vector>

// Interval scheduling problems. Intervals are [start, end] pairs (both inclusive).
// The greedy insight for non-overlapping: sort by END time and always take the
// earliest-ending interval that doesn't conflict with the last chosen one.
namespace cppadt::patterns {

// Maximum number of non-overlapping intervals (activity selection). O(n log n).
inline int max_non_overlapping(std::vector<std::pair<int, int>> intervals) {
  std::sort(intervals.begin(), intervals.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; });
  int count = 0, last_end = INT_MIN;
  for (const auto& [start, end] : intervals) {
    if (start >= last_end) {
      ++count;
      last_end = end;
    }
  }
  return count;
}

// Minimum number of meeting rooms required. O(n log n).
inline int min_meeting_rooms(std::vector<std::pair<int, int>> intervals) {
  std::sort(intervals.begin(), intervals.end());
  std::priority_queue<int, std::vector<int>, std::greater<int>> ends;  // min-heap of end times
  for (const auto& [start, end] : intervals) {
    if (!ends.empty() && ends.top() <= start) ends.pop();  // reuse the freed room
    ends.push(end);
  }
  return static_cast<int>(ends.size());
}

// Merge all overlapping intervals. O(n log n).
inline std::vector<std::pair<int, int>> merge_intervals(
    std::vector<std::pair<int, int>> intervals) {
  if (intervals.empty()) return {};
  std::sort(intervals.begin(), intervals.end());
  std::vector<std::pair<int, int>> result{intervals[0]};
  for (std::size_t i = 1; i < intervals.size(); ++i) {
    if (intervals[i].first <= result.back().second) {
      result.back().second = std::max(result.back().second, intervals[i].second);
    } else {
      result.push_back(intervals[i]);
    }
  }
  return result;
}

// Minimum number of arrows to burst all balloons (overlapping intervals on x-axis).
// Equivalent to the minimum number of points that pierce all intervals. O(n log n).
inline int min_arrows(std::vector<std::pair<int, int>> intervals) {
  std::sort(intervals.begin(), intervals.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; });
  int arrows = 0, arrow_pos = INT_MIN;
  for (const auto& [start, end] : intervals) {
    if (start > arrow_pos) {
      ++arrows;
      arrow_pos = end;
    }
  }
  return arrows;
}

}  // namespace cppadt::patterns
#endif  // CPP_ADT_PATTERNS_GREEDY_INTERVALS_HPP
