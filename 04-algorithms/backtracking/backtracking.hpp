#ifndef CPP_ADT_ALGORITHMS_BACKTRACKING_HPP
#define CPP_ADT_ALGORITHMS_BACKTRACKING_HPP

#include <algorithm>
#include <cstddef>
#include <functional>
#include <string>
#include <vector>

// Backtracking template: build a partial candidate, prune invalid branches early,
// collect results when the candidate is complete, then undo the choice (backtrack).
// All functions produce every valid result; order matches DFS exploration order.
namespace cppadt::backtracking {

// ── Subsets ──────────────────────────────────────────────────────────────────

// All 2^n subsets of nums (each element appears at most once; no sort needed).
inline std::vector<std::vector<int>> subsets(std::vector<int> nums) {
  std::vector<std::vector<int>> result;
  std::vector<int> current;
  std::function<void(std::size_t)> bt = [&](std::size_t start) {
    result.push_back(current);
    for (std::size_t i = start; i < nums.size(); ++i) {
      current.push_back(nums[i]);
      bt(i + 1);
      current.pop_back();
    }
  };
  bt(0);
  return result;
}

// Subsets of nums that may contain duplicates — returns unique subsets only.
inline std::vector<std::vector<int>> subsets_with_dup(std::vector<int> nums) {
  std::sort(nums.begin(), nums.end());
  std::vector<std::vector<int>> result;
  std::vector<int> current;
  std::function<void(std::size_t)> bt = [&](std::size_t start) {
    result.push_back(current);
    for (std::size_t i = start; i < nums.size(); ++i) {
      if (i > start && nums[i] == nums[i - 1]) continue;  // skip duplicate branch
      current.push_back(nums[i]);
      bt(i + 1);
      current.pop_back();
    }
  };
  bt(0);
  return result;
}

// ── Permutations ─────────────────────────────────────────────────────────────

// All n! permutations of distinct nums.
inline std::vector<std::vector<int>> permutations(std::vector<int> nums) {
  std::sort(nums.begin(), nums.end());
  std::vector<std::vector<int>> result;
  std::vector<bool> used(nums.size(), false);
  std::vector<int> current;
  std::function<void()> bt = [&]() {
    if (current.size() == nums.size()) {
      result.push_back(current);
      return;
    }
    for (std::size_t i = 0; i < nums.size(); ++i) {
      if (used[i]) continue;
      used[i] = true;
      current.push_back(nums[i]);
      bt();
      current.pop_back();
      used[i] = false;
    }
  };
  bt();
  return result;
}

// ── Combination sum ──────────────────────────────────────────────────────────

// All combinations of candidates (reusable) that sum to target.
inline std::vector<std::vector<int>> combination_sum(std::vector<int> candidates,
                                                      int target) {
  std::sort(candidates.begin(), candidates.end());
  std::vector<std::vector<int>> result;
  std::vector<int> current;
  std::function<void(std::size_t, int)> bt = [&](std::size_t start, int remaining) {
    if (remaining == 0) {
      result.push_back(current);
      return;
    }
    for (std::size_t i = start; i < candidates.size(); ++i) {
      if (candidates[i] > remaining) break;  // sorted: all remaining are too large
      current.push_back(candidates[i]);
      bt(i, remaining - candidates[i]);  // same i: element can be reused
      current.pop_back();
    }
  };
  bt(0, target);
  return result;
}

// ── N-Queens ─────────────────────────────────────────────────────────────────

// All solutions to the n-queens problem as board strings (each string = one row).
inline std::vector<std::vector<std::string>> n_queens(int n) {
  std::vector<std::vector<std::string>> result;
  std::vector<std::string> board(n, std::string(n, '.'));
  std::vector<bool> col(n, false), diag1(2 * n - 1, false), diag2(2 * n - 1, false);

  std::function<void(int)> bt = [&](int row) {
    if (row == n) {
      result.push_back(board);
      return;
    }
    for (int c = 0; c < n; ++c) {
      if (col[c] || diag1[row - c + n - 1] || diag2[row + c]) continue;
      board[row][c] = 'Q';
      col[c] = diag1[row - c + n - 1] = diag2[row + c] = true;
      bt(row + 1);
      board[row][c] = '.';
      col[c] = diag1[row - c + n - 1] = diag2[row + c] = false;
    }
  };
  bt(0);
  return result;
}

}  // namespace cppadt::backtracking

#endif  // CPP_ADT_ALGORITHMS_BACKTRACKING_HPP
