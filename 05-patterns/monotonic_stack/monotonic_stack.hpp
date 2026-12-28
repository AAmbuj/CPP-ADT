#ifndef CPP_ADT_PATTERNS_MONOTONIC_STACK_HPP
#define CPP_ADT_PATTERNS_MONOTONIC_STACK_HPP

#include <algorithm>
#include <stack>
#include <vector>

// Monotonic stack: maintain a stack whose elements are in a strict order
// (increasing or decreasing). Whenever an element violates the order, pop and
// process — that element is the "answer" for the popped elements.
namespace cppadt::patterns {

// Next greater element to the right for each position. Returns -1 if none. O(n).
inline std::vector<int> next_greater_element(const std::vector<int>& nums) {
  std::vector<int> result(nums.size(), -1);
  std::stack<int> st;  // indices whose NGE has not been found yet
  for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
    while (!st.empty() && nums[i] > nums[st.top()]) {
      result[st.top()] = nums[i];
      st.pop();
    }
    st.push(i);
  }
  return result;
}

// How many days to wait for a warmer temperature. O(n).
inline std::vector<int> daily_temperatures(const std::vector<int>& temps) {
  std::vector<int> result(temps.size(), 0);
  std::stack<int> st;
  for (int i = 0; i < static_cast<int>(temps.size()); ++i) {
    while (!st.empty() && temps[i] > temps[st.top()]) {
      result[st.top()] = i - st.top();
      st.pop();
    }
    st.push(i);
  }
  return result;
}

// Largest rectangle area in a histogram. O(n).
inline int largest_rectangle_histogram(const std::vector<int>& heights) {
  std::stack<int> st;
  int max_area = 0;
  // Sentinel 0 at the right flushes the stack cleanly.
  for (int i = 0; i <= static_cast<int>(heights.size()); ++i) {
    int h = (i == static_cast<int>(heights.size())) ? 0 : heights[i];
    while (!st.empty() && h < heights[st.top()]) {
      int height = heights[st.top()];
      st.pop();
      int width = st.empty() ? i : i - st.top() - 1;
      max_area = std::max(max_area, height * width);
    }
    st.push(i);
  }
  return max_area;
}

// Sliding-window maximum using a monotonic deque. O(n).
inline std::vector<int> sliding_window_maximum(const std::vector<int>& nums, int k) {
  std::vector<int> result;
  std::deque<int> dq;  // stores indices; front is the current window's maximum
  for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
    while (!dq.empty() && dq.front() < i - k + 1) dq.pop_front();  // out of window
    while (!dq.empty() && nums[dq.back()] < nums[i]) dq.pop_back();  // smaller, useless
    dq.push_back(i);
    if (i >= k - 1) result.push_back(nums[dq.front()]);
  }
  return result;
}

}  // namespace cppadt::patterns
#endif  // CPP_ADT_PATTERNS_MONOTONIC_STACK_HPP
