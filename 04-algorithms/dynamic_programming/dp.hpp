#ifndef CPP_ADT_ALGORITHMS_DYNAMIC_PROGRAMMING_HPP
#define CPP_ADT_ALGORITHMS_DYNAMIC_PROGRAMMING_HPP

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

// Each function illustrates one DP pattern. Every bottom-up table is built
// so you can read the recurrence directly from the code.
namespace cppadt::dp {

// ── 1-D DP ──────────────────────────────────────────────────────────────────

// Max profit from at most one buy-sell transaction. O(n).
inline int max_profit(const std::vector<int>& prices) {
  int best = 0, min_price = prices.empty() ? 0 : prices[0];
  for (int p : prices) {
    best = std::max(best, p - min_price);
    min_price = std::min(min_price, p);
  }
  return best;
}

// Climbing stairs: number of ways to reach n steps taking 1 or 2 at a time. O(n).
inline long long climb_stairs(int n) {
  if (n <= 1) return 1;
  long long a = 1, b = 1;
  for (int i = 2; i <= n; ++i) {
    long long c = a + b;
    a = b;
    b = c;
  }
  return b;
}

// ── Knapsack (0/1) ──────────────────────────────────────────────────────────

// Maximum value with weight capacity W. Classic 0/1 knapsack. O(n * W).
inline int knapsack_01(const std::vector<int>& weights, const std::vector<int>& values,
                        int W) {
  const int n = static_cast<int>(weights.size());
  // Space-optimised 1-D table: iterate weights backward to avoid re-use.
  std::vector<int> dp(W + 1, 0);
  for (int i = 0; i < n; ++i) {
    for (int w = W; w >= weights[i]; --w) {
      dp[w] = std::max(dp[w], dp[w - weights[i]] + values[i]);
    }
  }
  return dp[W];
}

// ── LIS (Longest Increasing Subsequence) ─────────────────────────────────────

// Length of the LIS in O(n log n) using patience sorting (binary search on `tails`).
inline int lis_length(const std::vector<int>& a) {
  std::vector<int> tails;
  for (int x : a) {
    auto pos = std::lower_bound(tails.begin(), tails.end(), x);
    if (pos == tails.end()) tails.push_back(x);
    else *pos = x;
  }
  return static_cast<int>(tails.size());
}

// ── LCS (Longest Common Subsequence) ─────────────────────────────────────────

// Length of LCS of strings a and b. O(m * n) time and space.
inline int lcs_length(const std::string& a, const std::string& b) {
  const int m = static_cast<int>(a.size()), n = static_cast<int>(b.size());
  std::vector<std::vector<int>> dp(m + 1, std::vector<int>(n + 1, 0));
  for (int i = 1; i <= m; ++i) {
    for (int j = 1; j <= n; ++j) {
      if (a[i - 1] == b[j - 1]) {
        dp[i][j] = dp[i - 1][j - 1] + 1;
      } else {
        dp[i][j] = std::max(dp[i - 1][j], dp[i][j - 1]);
      }
    }
  }
  return dp[m][n];
}

// ── Edit Distance ────────────────────────────────────────────────────────────

// Minimum edit distance (Levenshtein) between strings a and b. O(m * n).
inline int edit_distance(const std::string& a, const std::string& b) {
  const int m = static_cast<int>(a.size()), n = static_cast<int>(b.size());
  std::vector<int> prev(n + 1), curr(n + 1);
  for (int j = 0; j <= n; ++j) prev[j] = j;
  for (int i = 1; i <= m; ++i) {
    curr[0] = i;
    for (int j = 1; j <= n; ++j) {
      if (a[i - 1] == b[j - 1]) {
        curr[j] = prev[j - 1];
      } else {
        curr[j] = 1 + std::min({prev[j - 1], prev[j], curr[j - 1]});
      }
    }
    std::swap(prev, curr);
  }
  return prev[n];
}

// ── Coin change ──────────────────────────────────────────────────────────────

// Fewest coins to make amount. Returns -1 if impossible. O(amount * n).
inline int coin_change(const std::vector<int>& coins, int amount) {
  const int INF = amount + 1;
  std::vector<int> dp(amount + 1, INF);
  dp[0] = 0;
  for (int c : coins) {
    for (int a = c; a <= amount; ++a) {
      if (dp[a - c] + 1 < dp[a]) dp[a] = dp[a - c] + 1;
    }
  }
  return dp[amount] >= INF ? -1 : dp[amount];
}

// ── 2-D DP: Unique Paths ──────────────────────────────────────────────────────

// Number of unique paths in an m×n grid moving only right or down.
inline long long unique_paths(int m, int n) {
  std::vector<long long> dp(n, 1LL);
  for (int i = 1; i < m; ++i) {
    for (int j = 1; j < n; ++j) dp[j] += dp[j - 1];
  }
  return dp[n - 1];
}

// ── Interval DP: Burst Balloons ───────────────────────────────────────────────

// Maximum coins from bursting all balloons (classic interval DP). O(n^3).
inline int max_coins(std::vector<int> nums) {
  nums.insert(nums.begin(), 1);
  nums.push_back(1);
  const int n = static_cast<int>(nums.size());
  std::vector<std::vector<int>> dp(n, std::vector<int>(n, 0));
  for (int len = 2; len < n; ++len) {
    for (int left = 0; left < n - len; ++left) {
      int right = left + len;
      for (int k = left + 1; k < right; ++k) {
        int val = nums[left] * nums[k] * nums[right] + dp[left][k] + dp[k][right];
        dp[left][right] = std::max(dp[left][right], val);
      }
    }
  }
  return dp[0][n - 1];
}

}  // namespace cppadt::dp

#endif  // CPP_ADT_ALGORITHMS_DYNAMIC_PROGRAMMING_HPP
