#ifndef CPP_ADT_PATTERNS_DP_PATTERNS_HPP
#define CPP_ADT_PATTERNS_DP_PATTERNS_HPP

#include <algorithm>
#include <string>
#include <unordered_set>
#include <vector>

namespace cppadt::patterns {

// House robber: max sum of non-adjacent elements. O(n).
inline int house_robber(const std::vector<int>& nums) {
  int prev2 = 0, prev1 = 0;
  for (int x : nums) {
    int cur = std::max(prev1, prev2 + x);
    prev2 = prev1;
    prev1 = cur;
  }
  return prev1;
}

// House robber II: houses in a circle — can't rob both first and last. O(n).
inline int house_robber_circular(const std::vector<int>& nums) {
  if (nums.size() == 1) return nums[0];
  // Run house_robber on [0..n-2] and [1..n-1], take the max.
  auto rob_range = [&](int lo, int hi) {
    int p2 = 0, p1 = 0;
    for (int i = lo; i <= hi; ++i) {
      int cur = std::max(p1, p2 + nums[i]);
      p2 = p1;
      p1 = cur;
    }
    return p1;
  };
  int n = static_cast<int>(nums.size());
  return std::max(rob_range(0, n - 2), rob_range(1, n - 1));
}

// Can s be segmented into words from the dictionary? O(n²).
inline bool word_break(const std::string& s,
                       const std::unordered_set<std::string>& dict) {
  int n = static_cast<int>(s.size());
  std::vector<bool> dp(n + 1, false);
  dp[0] = true;
  for (int i = 1; i <= n; ++i) {
    for (int j = 0; j < i; ++j) {
      if (dp[j] && dict.count(s.substr(j, i - j))) {
        dp[i] = true;
        break;
      }
    }
  }
  return dp[n];
}

// Count palindromic substrings using expand-around-center. O(n²).
inline int count_palindromic_substrings(const std::string& s) {
  int count = 0;
  int n = static_cast<int>(s.size());
  for (int center = 0; center < 2 * n - 1; ++center) {
    int lo = center / 2;
    int hi = lo + center % 2;
    while (lo >= 0 && hi < n && s[lo] == s[hi]) {
      ++count;
      --lo;
      ++hi;
    }
  }
  return count;
}

// Number of ways to decode a non-empty digit string. O(n).
inline int decode_ways(const std::string& s) {
  if (s.empty() || s[0] == '0') return 0;
  int n = static_cast<int>(s.size());
  std::vector<int> dp(n + 1, 0);
  dp[0] = 1;
  dp[1] = 1;
  for (int i = 2; i <= n; ++i) {
    if (s[i - 1] != '0') dp[i] += dp[i - 1];
    int two = (s[i - 2] - '0') * 10 + (s[i - 1] - '0');
    if (two >= 10 && two <= 26) dp[i] += dp[i - 2];
  }
  return dp[n];
}

}  // namespace cppadt::patterns
#endif  // CPP_ADT_PATTERNS_DP_PATTERNS_HPP
